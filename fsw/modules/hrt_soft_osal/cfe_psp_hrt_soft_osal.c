/************************************************************************
 * Software High-Resolution Timer (HRT) & Multi-Node Delayed Work Queue
 * PSP Backend Module (OSAL-isolated, 100% PX4 functional parity)
 *
 * Replicates:
 * 1. PX4 hrt_queue.c / hrt_thread.c / hrt_work_cancel.c:
 *    - Multi-node doubly-linked microsecond delayed work queue (g_hrt_work)
 *    - High-priority worker thread (wkr_hrt) unlocking before worker(arg)
 *      and restarting list scan from head after re-locking
 *    - Same-thread enqueue optimization (no self-wakeup signal)
 * 2. PX4 POSIX drv_hrt.cpp:
 *    - Software timer ISR simulated via a dedicated CFE_PSP_HRT_Work_t node
 *    - Portable cross-RTOS recursive lock (preserving priority inheritance)
 *    - HRT_INTERVAL_MIN = 50 us, HRT_INTERVAL_MAX = 50000000 us (50 s)
 *    - Zero-lost-wakeup 1 us waiting via CLOCK_MONOTONIC condvar on UNIX,
 *      with OSAL CondVar / BinSem fallback on non-UNIX RTOS targets.
 ************************************************************************/

#include "cfe_psp.h"
#include "cfe_psp_module.h"
#include "cfe_psp_hrt_backend.h"

#include <string.h>

#ifdef PSP_HRT_SOFT_USE_POSIX_COND
#include <pthread.h>
#include <time.h>
#endif

#ifndef PSP_HRT_SOFT_TASK_STACK_SIZE
#define PSP_HRT_SOFT_TASK_STACK_SIZE 8192U
#endif

#ifndef PSP_HRT_SOFT_TASK_PRIORITY
/* OSAL priority 0..255 (lower value = higher priority) */
#define PSP_HRT_SOFT_TASK_PRIORITY 1U
#endif

#ifndef PSP_HRT_SOFT_DEFAULT_SLEEP_US
/* Matches PX4 hrt_thread.c default next = 1000000 (1 second) */
#define PSP_HRT_SOFT_DEFAULT_SLEEP_US 1000000U
#endif

#define PSP_HRT_SOFT_INTERVAL_MIN_US 50U
#define PSP_HRT_SOFT_INTERVAL_MAX_US 50000000U

CFE_PSP_MODULE_DECLARE_SIMPLE(hrt_soft_osal);

/* ==========================================================================
 * Cross-RTOS Portable Recursive Mutex over NASA OSAL MutSem
 * Preserves priority inheritance on heavy_mtx while guaranteeing safe
 * same-thread recursion regardless of underlying RTOS mutex defaults.
 * ========================================================================== */
typedef struct
{
    osal_id_t guard_mtx;
    osal_id_t heavy_mtx;
    osal_id_t owner_task;
    uint32    depth;
    bool      created;
#ifdef PSP_HRT_SOFT_USE_POSIX_COND
    pthread_t owner_pthread;
    bool      has_pthread_owner;
#endif
} hrt_recursive_lock_t;

typedef struct
{
    CFE_PSP_HRT_Work_t *head;
    CFE_PSP_HRT_Work_t *tail;
} hrt_dq_queue_t;

static struct
{
    /* HRT core recursive lock */
    hrt_recursive_lock_t hrt_lock;
    bool                 hrt_initialized;

    /* Dedicated work item simulating the HRT timer compare interrupt */
    CFE_PSP_HRT_Work_t hrt_timer_work;

    /* Multi-node delayed work queue (g_hrt_work + wkr_hrt) */
    hrt_dq_queue_t wqueue;
    osal_id_t      work_lock_id;
    osal_id_t      wkr_task_id;
    osal_id_t      wkr_exit_sem_id;
    uint32         wakeup_seq;
    bool           wkr_running;
    bool           wq_initialized;

#ifdef PSP_HRT_SOFT_USE_POSIX_COND
    pthread_mutex_t wait_mutex;
    pthread_cond_t  wait_cond;
#else
    osal_id_t wait_condvar_id;
    osal_id_t wakeup_sem_id;
    bool      use_osal_condvar;
#endif
} g_hrt_soft;

/* ==========================================================================
 * Portable Recursive Lock Implementation
 * ========================================================================== */

static int32 hrt_reclock_init(hrt_recursive_lock_t *rlock)
{
    int32 status;

    if (rlock->created)
    {
        return CFE_PSP_SUCCESS;
    }

    status = OS_MutSemCreate(&rlock->guard_mtx, "hrt_rec_grd", 0);
    if (status != OS_SUCCESS)
    {
        return CFE_PSP_ERROR;
    }

    status = OS_MutSemCreate(&rlock->heavy_mtx, "hrt_rec_hvy", 0);
    if (status != OS_SUCCESS)
    {
        (void)OS_MutSemDelete(rlock->guard_mtx);
        return CFE_PSP_ERROR;
    }

    rlock->owner_task = OS_OBJECT_ID_UNDEFINED;
    rlock->depth      = 0;
#ifdef PSP_HRT_SOFT_USE_POSIX_COND
    rlock->has_pthread_owner = false;
#endif
    rlock->created = true;
    return CFE_PSP_SUCCESS;
}

static void hrt_reclock_destroy(hrt_recursive_lock_t *rlock)
{
    if (!rlock->created)
    {
        return;
    }

    (void)OS_MutSemDelete(rlock->heavy_mtx);
    (void)OS_MutSemDelete(rlock->guard_mtx);
    memset(rlock, 0, sizeof(*rlock));
    rlock->owner_task = OS_OBJECT_ID_UNDEFINED;
}

static bool hrt_reclock_is_same_owner(const hrt_recursive_lock_t *rlock, osal_id_t self_task)
{
    if (OS_ObjectIdDefined(self_task) && OS_ObjectIdDefined(rlock->owner_task))
    {
        return OS_ObjectIdEqual(self_task, rlock->owner_task);
    }

#ifdef PSP_HRT_SOFT_USE_POSIX_COND
    if (rlock->has_pthread_owner)
    {
        return (pthread_equal(pthread_self(), rlock->owner_pthread) != 0);
    }
#endif

    return false;
}

static void hrt_reclock_take(hrt_recursive_lock_t *rlock)
{
    osal_id_t self_task = OS_TaskGetId();

    (void)OS_MutSemTake(rlock->guard_mtx);
    if (rlock->depth > 0 && hrt_reclock_is_same_owner(rlock, self_task))
    {
        rlock->depth++;
        (void)OS_MutSemGive(rlock->guard_mtx);
        return;
    }
    (void)OS_MutSemGive(rlock->guard_mtx);

    (void)OS_MutSemTake(rlock->heavy_mtx);

    (void)OS_MutSemTake(rlock->guard_mtx);
    rlock->owner_task = self_task;
    rlock->depth      = 1;
#ifdef PSP_HRT_SOFT_USE_POSIX_COND
    rlock->owner_pthread     = pthread_self();
    rlock->has_pthread_owner = true;
#endif
    (void)OS_MutSemGive(rlock->guard_mtx);
}

static void hrt_reclock_give(hrt_recursive_lock_t *rlock)
{
    (void)OS_MutSemTake(rlock->guard_mtx);
    if (rlock->depth > 1)
    {
        rlock->depth--;
        (void)OS_MutSemGive(rlock->guard_mtx);
        return;
    }

    rlock->depth      = 0;
    rlock->owner_task = OS_OBJECT_ID_UNDEFINED;
#ifdef PSP_HRT_SOFT_USE_POSIX_COND
    rlock->has_pthread_owner = false;
#endif
    (void)OS_MutSemGive(rlock->guard_mtx);

    (void)OS_MutSemGive(rlock->heavy_mtx);
}

static uintptr_t hrt_soft_lock(void)
{
    hrt_reclock_take(&g_hrt_soft.hrt_lock);
    return 0;
}

static void hrt_soft_unlock(uintptr_t state)
{
    (void)state;
    hrt_reclock_give(&g_hrt_soft.hrt_lock);
}

/* ==========================================================================
 * Doubly-Linked Work Queue Primitives (matching NuttX/PX4 dq_addlast / dq_rem)
 * ========================================================================== */

static bool hrt_dq_contains_locked(const hrt_dq_queue_t *q, const CFE_PSP_HRT_Work_t *node)
{
    const CFE_PSP_HRT_Work_t *curr = q->head;
    while (curr != NULL)
    {
        if (curr == node)
        {
            return true;
        }
        curr = curr->flink;
    }
    return false;
}

static void hrt_dq_rem_locked(hrt_dq_queue_t *q, CFE_PSP_HRT_Work_t *node)
{
    CFE_PSP_HRT_Work_t *prev;
    CFE_PSP_HRT_Work_t *next;

    if (!hrt_dq_contains_locked(q, node))
    {
        return;
    }

    prev = node->blink;
    next = node->flink;

    if (prev == NULL)
    {
        q->head = next;
    }
    else
    {
        prev->flink = next;
    }

    if (next == NULL)
    {
        q->tail = prev;
    }
    else
    {
        next->blink = prev;
    }

    node->flink = NULL;
    node->blink = NULL;
}

static void hrt_dq_addlast_locked(hrt_dq_queue_t *q, CFE_PSP_HRT_Work_t *node)
{
    /* Defensive removal if caller re-queues an already-queued work_s without cancelling first. */
    if (hrt_dq_contains_locked(q, node))
    {
        hrt_dq_rem_locked(q, node);
    }

    node->flink = NULL;
    node->blink = q->tail;

    if (q->head == NULL)
    {
        q->head = node;
        q->tail = node;
    }
    else
    {
        q->tail->flink = node;
        q->tail        = node;
    }
}

/* ==========================================================================
 * Zero-Lost-Wakeup Wait & Signal Primitives
 * ========================================================================== */

static void hrt_soft_signal_worker(void)
{
#ifdef PSP_HRT_SOFT_USE_POSIX_COND
    (void)pthread_mutex_lock(&g_hrt_soft.wait_mutex);
    g_hrt_soft.wakeup_seq++;
    (void)pthread_cond_signal(&g_hrt_soft.wait_cond);
    (void)pthread_mutex_unlock(&g_hrt_soft.wait_mutex);
#else
    if (g_hrt_soft.use_osal_condvar)
    {
        (void)OS_CondVarLock(g_hrt_soft.wait_condvar_id);
        g_hrt_soft.wakeup_seq++;
        (void)OS_CondVarSignal(g_hrt_soft.wait_condvar_id);
        (void)OS_CondVarUnlock(g_hrt_soft.wait_condvar_id);
    }
    else
    {
        g_hrt_soft.wakeup_seq++;
        (void)OS_BinSemGive(g_hrt_soft.wakeup_sem_id);
    }
#endif
}

static void hrt_soft_wait_us(uint32 delay_us, uint32 observed_seq)
{
    if (delay_us == 0U)
    {
        return;
    }

#ifdef PSP_HRT_SOFT_USE_POSIX_COND
    struct timespec ts;

    /* The condition variable's epoch can differ from the platform timebase. */
    if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0)
    {
        return;
    }

    ts.tv_sec  += delay_us / 1000000U;
    ts.tv_nsec += (long)(delay_us % 1000000U) * 1000L;
    if (ts.tv_nsec >= 1000000000L)
    {
        ++ts.tv_sec;
        ts.tv_nsec -= 1000000000L;
    }

    (void)pthread_mutex_lock(&g_hrt_soft.wait_mutex);
    if (g_hrt_soft.wkr_running && g_hrt_soft.wakeup_seq == observed_seq)
    {
        (void)pthread_cond_timedwait(&g_hrt_soft.wait_cond, &g_hrt_soft.wait_mutex, &ts);
    }
    (void)pthread_mutex_unlock(&g_hrt_soft.wait_mutex);
#else
    if (g_hrt_soft.use_osal_condvar)
    {
        OS_time_t now_local = {0};
        OS_time_t wakeup_time;

        (void)OS_GetLocalTime(&now_local);
        wakeup_time = OS_TimeAdd(now_local, OS_TimeFromTotalMicroseconds((int64)delay_us));

        (void)OS_CondVarLock(g_hrt_soft.wait_condvar_id);
        if (g_hrt_soft.wkr_running && g_hrt_soft.wakeup_seq == observed_seq)
        {
            (void)OS_CondVarTimedWait(g_hrt_soft.wait_condvar_id, &wakeup_time);
        }
        (void)OS_CondVarUnlock(g_hrt_soft.wait_condvar_id);
    }
    else
    {
        uint32 timeout_ms = (delay_us + 999U) / 1000U;
        if (timeout_ms == 0U)
        {
            timeout_ms = 1U;
        }
        if (g_hrt_soft.wkr_running && g_hrt_soft.wakeup_seq == observed_seq)
        {
            (void)OS_BinSemTimedWait(g_hrt_soft.wakeup_sem_id, timeout_ms);
        }
    }
#endif
}

/* ==========================================================================
 * Multi-Node Delayed Work Queue (100% parity with hrt_queue / hrt_thread / hrt_work_cancel)
 * ========================================================================== */

static void hrt_work_process(void)
{
    CFE_PSP_HRT_Work_t  *work;
    CFE_PSP_HRT_Worker_t worker;
    void                *arg;
    uint64               elapsed;
    uint32               remaining;
    uint32               next_us = PSP_HRT_SOFT_DEFAULT_SLEEP_US;
    uint32               observed_seq;

    (void)OS_MutSemTake(g_hrt_soft.work_lock_id);

    work = g_hrt_soft.wqueue.head;

    while (work != NULL && g_hrt_soft.wkr_running)
    {
        CFE_PSP_HRT_Time_t now = CFE_PSP_GetAbsoluteTime();
        elapsed                = (now >= work->qtime) ? (now - work->qtime) : 0ULL;

        if (elapsed >= (uint64)work->delay)
        {
            /* Remove ready-to-execute work from list */
            hrt_dq_rem_locked(&g_hrt_soft.wqueue, work);

            worker       = work->worker;
            arg          = work->arg;
            work->worker = NULL;

            /* Unlock _hrt_work_lock while executing worker (matches PX4 hrt_thread.c
             * and preserves strict _hrt_lock -> _hrt_work_lock lock ordering). */
            (void)OS_MutSemGive(g_hrt_soft.work_lock_id);

            if (worker != NULL)
            {
                worker(arg);
            }

            /* State of work list may have changed while unlocked; restart at head. */
            (void)OS_MutSemTake(g_hrt_soft.work_lock_id);
            next_us = PSP_HRT_SOFT_DEFAULT_SLEEP_US;
            work    = g_hrt_soft.wqueue.head;
        }
        else
        {
            remaining = work->delay - (uint32)elapsed;
            if (remaining < next_us)
            {
                next_us = remaining;
            }

            work = work->flink;
        }
    }

#ifdef PSP_HRT_SOFT_USE_POSIX_COND
    (void)pthread_mutex_lock(&g_hrt_soft.wait_mutex);
    observed_seq = g_hrt_soft.wakeup_seq;
    (void)pthread_mutex_unlock(&g_hrt_soft.wait_mutex);
#else
    if (g_hrt_soft.use_osal_condvar)
    {
        (void)OS_CondVarLock(g_hrt_soft.wait_condvar_id);
        observed_seq = g_hrt_soft.wakeup_seq;
        (void)OS_CondVarUnlock(g_hrt_soft.wait_condvar_id);
    }
    else
    {
        observed_seq = g_hrt_soft.wakeup_seq;
    }
#endif

    (void)OS_MutSemGive(g_hrt_soft.work_lock_id);

    if (g_hrt_soft.wkr_running)
    {
        hrt_soft_wait_us(next_us, observed_seq);
    }
}

static void hrt_soft_wkr_task(void)
{
    while (g_hrt_soft.wkr_running)
    {
        hrt_work_process();
    }

    (void)OS_BinSemGive(g_hrt_soft.wkr_exit_sem_id);
}

static int32 hrt_soft_work_queue_init(void)
{
    int32 status;

    if (g_hrt_soft.wq_initialized)
    {
        return CFE_PSP_SUCCESS;
    }

    status = OS_MutSemCreate(&g_hrt_soft.work_lock_id, "hrt_wq_mtx", 0);
    if (status != OS_SUCCESS)
    {
        return CFE_PSP_ERROR;
    }

    status = OS_BinSemCreate(&g_hrt_soft.wkr_exit_sem_id, "hrt_wq_exit", OS_SEM_EMPTY, 0);
    if (status != OS_SUCCESS)
    {
        (void)OS_MutSemDelete(g_hrt_soft.work_lock_id);
        return CFE_PSP_ERROR;
    }

#ifdef PSP_HRT_SOFT_USE_POSIX_COND
    {
        pthread_condattr_t cattr;
        if (pthread_mutex_init(&g_hrt_soft.wait_mutex, NULL) != 0)
        {
            (void)OS_BinSemDelete(g_hrt_soft.wkr_exit_sem_id);
            (void)OS_MutSemDelete(g_hrt_soft.work_lock_id);
            return CFE_PSP_ERROR;
        }
        if (pthread_condattr_init(&cattr) != 0)
        {
            (void)pthread_mutex_destroy(&g_hrt_soft.wait_mutex);
            (void)OS_BinSemDelete(g_hrt_soft.wkr_exit_sem_id);
            (void)OS_MutSemDelete(g_hrt_soft.work_lock_id);
            return CFE_PSP_ERROR;
        }
        if (pthread_condattr_setclock(&cattr, CLOCK_MONOTONIC) != 0 ||
            pthread_cond_init(&g_hrt_soft.wait_cond, &cattr) != 0)
        {
            (void)pthread_condattr_destroy(&cattr);
            (void)pthread_mutex_destroy(&g_hrt_soft.wait_mutex);
            (void)OS_BinSemDelete(g_hrt_soft.wkr_exit_sem_id);
            (void)OS_MutSemDelete(g_hrt_soft.work_lock_id);
            return CFE_PSP_ERROR;
        }
        (void)pthread_condattr_destroy(&cattr);
    }
#else
    if (OS_CondVarCreate(&g_hrt_soft.wait_condvar_id, "hrt_wq_cv", 0) == OS_SUCCESS)
    {
        g_hrt_soft.use_osal_condvar = true;
    }
    else
    {
        g_hrt_soft.use_osal_condvar = false;
        status = OS_BinSemCreate(&g_hrt_soft.wakeup_sem_id, "hrt_wq_sem", OS_SEM_EMPTY, 0);
        if (status != OS_SUCCESS)
        {
            (void)OS_BinSemDelete(g_hrt_soft.wkr_exit_sem_id);
            (void)OS_MutSemDelete(g_hrt_soft.work_lock_id);
            return CFE_PSP_ERROR;
        }
    }
#endif

    g_hrt_soft.wqueue.head = NULL;
    g_hrt_soft.wqueue.tail = NULL;
    g_hrt_soft.wakeup_seq  = 0;
    g_hrt_soft.wkr_running = true;

    status = OS_TaskCreate(&g_hrt_soft.wkr_task_id,
                           "wkr_hrt",
                           hrt_soft_wkr_task,
                           OSAL_TASK_STACK_ALLOCATE,
                           PSP_HRT_SOFT_TASK_STACK_SIZE,
                           PSP_HRT_SOFT_TASK_PRIORITY,
                           0);
    if (status != OS_SUCCESS)
    {
        g_hrt_soft.wkr_running = false;
#ifdef PSP_HRT_SOFT_USE_POSIX_COND
        (void)pthread_cond_destroy(&g_hrt_soft.wait_cond);
        (void)pthread_mutex_destroy(&g_hrt_soft.wait_mutex);
#else
        if (g_hrt_soft.use_osal_condvar)
        {
            (void)OS_CondVarDelete(g_hrt_soft.wait_condvar_id);
        }
        else
        {
            (void)OS_BinSemDelete(g_hrt_soft.wakeup_sem_id);
        }
#endif
        (void)OS_BinSemDelete(g_hrt_soft.wkr_exit_sem_id);
        (void)OS_MutSemDelete(g_hrt_soft.work_lock_id);
        return CFE_PSP_ERROR;
    }

    g_hrt_soft.wq_initialized = true;
    return CFE_PSP_SUCCESS;
}

static int32 hrt_soft_work_queue(CFE_PSP_HRT_Work_t  *work,
                                 CFE_PSP_HRT_Worker_t worker,
                                 void                *arg,
                                 uint32               delay_us)
{
    osal_id_t self_task;
    bool      need_wakeup;

    if (work == NULL)
    {
        return CFE_PSP_INVALID_POINTER;
    }

    if (!g_hrt_soft.wq_initialized)
    {
        int32 status = hrt_soft_work_queue_init();
        if (status != CFE_PSP_SUCCESS)
        {
            return status;
        }
    }

    (void)OS_MutSemTake(g_hrt_soft.work_lock_id);

    work->worker = worker;
    work->arg    = arg;
    work->delay  = delay_us;
    work->qtime  = CFE_PSP_GetAbsoluteTime();

    hrt_dq_addlast_locked(&g_hrt_soft.wqueue, work);

    /* Only signal worker thread when called from a different task (matches PX4 hrt_queue.c). */
    self_task   = OS_TaskGetId();
    need_wakeup = (!OS_ObjectIdDefined(self_task) || !OS_ObjectIdEqual(self_task, g_hrt_soft.wkr_task_id));

    if (need_wakeup)
    {
        hrt_soft_signal_worker();
    }

    (void)OS_MutSemGive(g_hrt_soft.work_lock_id);
    return CFE_PSP_SUCCESS;
}

static void hrt_soft_work_cancel(CFE_PSP_HRT_Work_t *work)
{
    if (work == NULL || !g_hrt_soft.wq_initialized)
    {
        return;
    }

    (void)OS_MutSemTake(g_hrt_soft.work_lock_id);

    if (work->worker != NULL)
    {
        hrt_dq_rem_locked(&g_hrt_soft.wqueue, work);
        work->worker = NULL;
    }

    (void)OS_MutSemGive(g_hrt_soft.work_lock_id);
}

/* ==========================================================================
 * Software HRT Timer ISR Simulation (matches PX4 POSIX drv_hrt.cpp)
 * ========================================================================== */

static void hrt_soft_tim_isr(void *p)
{
    CFE_PSP_HRT_Time_t actual_us = CFE_PSP_GetAbsoluteTime();
    (void)p;
    CFE_PSP_HRT_TimerCallbackAt(actual_us);
}

static void hrt_soft_schedule_next(CFE_PSP_HRT_Time_t deadline_us)
{
    /* Invoked while g_hrt_soft.hrt_lock is held. Lock order: hrt_lock -> work_lock_id. */
    hrt_soft_work_cancel(&g_hrt_soft.hrt_timer_work);

    if (deadline_us > 0ULL)
    {
        CFE_PSP_HRT_Time_t now      = CFE_PSP_GetAbsoluteTime();
        CFE_PSP_HRT_Time_t delta    = (deadline_us > now) ? (deadline_us - now) : 0ULL;
        uint32             delay_us = (delta > 0xFFFFFFFFULL) ? 0xFFFFFFFFU : (uint32)delta;

        (void)hrt_soft_work_queue(&g_hrt_soft.hrt_timer_work, hrt_soft_tim_isr, NULL, delay_us);
    }
}

static int32 hrt_soft_init(void)
{
    int32 status;

    if (g_hrt_soft.hrt_initialized)
    {
        return CFE_PSP_SUCCESS;
    }

    status = hrt_soft_work_queue_init();
    if (status != CFE_PSP_SUCCESS)
    {
        return status;
    }

    status = hrt_reclock_init(&g_hrt_soft.hrt_lock);
    if (status != CFE_PSP_SUCCESS)
    {
        return status;
    }

    memset(&g_hrt_soft.hrt_timer_work, 0, sizeof(g_hrt_soft.hrt_timer_work));
    g_hrt_soft.hrt_initialized = true;
    return CFE_PSP_SUCCESS;
}

static void hrt_soft_deinit(void)
{
    if (g_hrt_soft.wq_initialized)
    {
        hrt_soft_work_cancel(&g_hrt_soft.hrt_timer_work);

        (void)OS_MutSemTake(g_hrt_soft.work_lock_id);
        g_hrt_soft.wkr_running = false;
        g_hrt_soft.wqueue.head = NULL;
        g_hrt_soft.wqueue.tail = NULL;
        hrt_soft_signal_worker();
        (void)OS_MutSemGive(g_hrt_soft.work_lock_id);

        (void)OS_BinSemTake(g_hrt_soft.wkr_exit_sem_id);

#ifdef PSP_HRT_SOFT_USE_POSIX_COND
        (void)pthread_cond_destroy(&g_hrt_soft.wait_cond);
        (void)pthread_mutex_destroy(&g_hrt_soft.wait_mutex);
#else
        if (g_hrt_soft.use_osal_condvar)
        {
            (void)OS_CondVarDelete(g_hrt_soft.wait_condvar_id);
        }
        else
        {
            (void)OS_BinSemDelete(g_hrt_soft.wakeup_sem_id);
        }
#endif

        (void)OS_BinSemDelete(g_hrt_soft.wkr_exit_sem_id);
        (void)OS_MutSemDelete(g_hrt_soft.work_lock_id);

        g_hrt_soft.wkr_task_id     = OS_OBJECT_ID_UNDEFINED;
        g_hrt_soft.wkr_exit_sem_id = OS_OBJECT_ID_UNDEFINED;
        g_hrt_soft.work_lock_id    = OS_OBJECT_ID_UNDEFINED;
        g_hrt_soft.wq_initialized  = false;
    }

    if (g_hrt_soft.hrt_initialized)
    {
        hrt_reclock_destroy(&g_hrt_soft.hrt_lock);
        memset(&g_hrt_soft.hrt_timer_work, 0, sizeof(g_hrt_soft.hrt_timer_work));
        g_hrt_soft.hrt_initialized = false;
    }
}

static const CFE_PSP_HRT_Backend_t g_hrt_soft_backend = {
    .Init          = hrt_soft_init,
    .Deinit        = hrt_soft_deinit,
    .ScheduleNext  = hrt_soft_schedule_next,
    .Lock          = hrt_soft_lock,
    .Unlock        = hrt_soft_unlock,
    .WorkQueueInit = hrt_soft_work_queue_init,
    .WorkQueue     = hrt_soft_work_queue,
    .WorkCancel    = hrt_soft_work_cancel,
    .IntervalMinUs = PSP_HRT_SOFT_INTERVAL_MIN_US,
    .IntervalMaxUs = PSP_HRT_SOFT_INTERVAL_MAX_US,
    .IsIsrContext  = false,
};

void hrt_soft_osal_Init(uint32 PspModuleId)
{
    (void)PspModuleId;
    memset(&g_hrt_soft, 0, sizeof(g_hrt_soft));
    g_hrt_soft.hrt_lock.owner_task = OS_OBJECT_ID_UNDEFINED;
    g_hrt_soft.wkr_task_id         = OS_OBJECT_ID_UNDEFINED;
    g_hrt_soft.wkr_exit_sem_id     = OS_OBJECT_ID_UNDEFINED;
    g_hrt_soft.work_lock_id        = OS_OBJECT_ID_UNDEFINED;
    (void)CFE_PSP_HRT_RegisterBackend(&g_hrt_soft_backend);
}
