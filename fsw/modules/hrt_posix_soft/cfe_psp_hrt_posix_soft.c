/************************************************************************
 * Software High-Resolution Timer (HRT) & Multi-Node Delayed Work Queue
 * PSP Module (OSAL-isolated, direct CFE_PSP_HRT_* implementation)
 *
 * Directly implements cfe_psp_hrt_api.h without an intermediate backend
 * registration table or core forwarding layer:
 * - Single high-priority worker thread (wkr_hrt) driving both:
 *   1. Intrusive doubly-linked delayed work queue (CFE_PSP_HRT_Work_t)
 *   2. Deadline-ordered callout entries (CFE_PSP_HRT_Call_t)
 * - Dual private CFE_PSP_LatencyHist_t instances:
 *   1. CFE_PSP_HRT_LATENCY_TICK: wakeup jitter (actual_us - planned_us)
 *      when wkr_hrt wakes from a scheduled wait
 *   2. CFE_PSP_HRT_LATENCY_CALLOUT: dispatch latency (now - deadline)
 *      recorded as each expired entry is dequeued
 * - Zero-lost-wakeup 1 us waiting via CLOCK_MONOTONIC condvar on UNIX,
 *   with OSAL CondVar / BinSem fallback on non-UNIX RTOS targets.
 ************************************************************************/

#include "cfe_psp.h"
#include "cfe_psp_module.h"
#include "cfe_psp_hrt_api.h"
#include "cfe_psp_timertick_api.h"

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

CFE_PSP_MODULE_DECLARE_SIMPLE(hrt_posix_soft);

static struct
{
    /* Deadline-ordered callout list */
    CFE_PSP_HRT_Call_t *callout_head;

    /* Synchronization & worker thread */
    osal_id_t lock_id;
    osal_id_t wkr_task_id;
    osal_id_t wkr_exit_sem_id;
    uint32    wakeup_seq;
    bool      wkr_running;
    bool      initialized;

    /* Dual latency histograms */
    CFE_PSP_LatencyHist_t tick_latency;
    CFE_PSP_LatencyHist_t callout_latency;
    CFE_PSP_HRT_Time_t    latency_baseline;
    uint32                last_wait_seq;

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
 * Internal Helpers
 * ========================================================================== */

static CFE_PSP_LatencyHist_t *hrt_select_latency_hist(CFE_PSP_HRT_LatencySource_t source)
{
    switch (source)
    {
        case CFE_PSP_HRT_LATENCY_TICK:
            return &g_hrt_soft.tick_latency;
        case CFE_PSP_HRT_LATENCY_CALLOUT:
            return &g_hrt_soft.callout_latency;
        default:
            return NULL;
    }
}

static bool hrt_is_wkr_thread(void)
{
    osal_id_t self_task = OS_TaskGetId();
    return (OS_ObjectIdDefined(self_task) && OS_ObjectIdEqual(self_task, g_hrt_soft.wkr_task_id));
}

/* ==========================================================================
 * Callout Singly-Linked List Primitives (caller holds g_hrt_soft.lock_id)
 * ========================================================================== */

static bool hrt_callout_remove_locked(CFE_PSP_HRT_Call_t *entry)
{
    CFE_PSP_HRT_Call_t *prev = NULL;
    CFE_PSP_HRT_Call_t *curr = g_hrt_soft.callout_head;

    while (curr != NULL)
    {
        if (curr == entry)
        {
            if (prev == NULL)
            {
                g_hrt_soft.callout_head = curr->next;
            }
            else
            {
                prev->next = curr->next;
            }
            curr->next = NULL;
            return true;
        }
        prev = curr;
        curr = curr->next;
    }

    return false;
}

static bool hrt_callout_enter_locked(CFE_PSP_HRT_Call_t *entry)
{
    if (g_hrt_soft.callout_head == NULL || entry->deadline < g_hrt_soft.callout_head->deadline)
    {
        entry->next             = g_hrt_soft.callout_head;
        g_hrt_soft.callout_head = entry;
        return true; /* new head -> may need earlier wakeup */
    }

    CFE_PSP_HRT_Call_t *curr = g_hrt_soft.callout_head;
    while (curr->next != NULL && entry->deadline >= curr->next->deadline)
    {
        curr = curr->next;
    }

    entry->next = curr->next;
    curr->next  = entry;
    return false;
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

static uint32 hrt_soft_read_wakeup_seq(void)
{
    uint32 seq;

#ifdef PSP_HRT_SOFT_USE_POSIX_COND
    (void)pthread_mutex_lock(&g_hrt_soft.wait_mutex);
    seq = g_hrt_soft.wakeup_seq;
    (void)pthread_mutex_unlock(&g_hrt_soft.wait_mutex);
#else
    if (g_hrt_soft.use_osal_condvar)
    {
        (void)OS_CondVarLock(g_hrt_soft.wait_condvar_id);
        seq = g_hrt_soft.wakeup_seq;
        (void)OS_CondVarUnlock(g_hrt_soft.wait_condvar_id);
    }
    else
    {
        seq = g_hrt_soft.wakeup_seq;
    }
#endif

    return seq;
}

static void hrt_soft_wait_us(uint32 delay_us, uint32 observed_seq)
{
    if (delay_us == 0U)
    {
        return;
    }

#ifdef PSP_HRT_SOFT_USE_POSIX_COND
    struct timespec ts;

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
 * Worker Thread Loop (drives both Callouts and Delayed Work Queue)
 * ========================================================================== */

static void hrt_work_process(void)
{
    CFE_PSP_HRT_Time_t actual_us = CFE_PSP_GetAbsoluteTime();
    uint32             next_us   = PSP_HRT_SOFT_DEFAULT_SLEEP_US;
    bool               has_next  = false;
    uint32             observed_seq;

    (void)OS_MutSemTake(g_hrt_soft.lock_id);

    /* Record Per-Tick wakeup jitter when waking from a scheduled deadline (not an external enqueue signal). */
    if (g_hrt_soft.latency_baseline != 0ULL)
    {
        uint32 cur_seq = hrt_soft_read_wakeup_seq();
        if (cur_seq == g_hrt_soft.last_wait_seq)
        {
            uint64 tick_delta = (actual_us > g_hrt_soft.latency_baseline)
                                    ? (actual_us - g_hrt_soft.latency_baseline)
                                    : 0ULL;
            CFE_PSP_Latency_Record(&g_hrt_soft.tick_latency, tick_delta);
        }
        g_hrt_soft.latency_baseline = 0ULL;
    }

    /* 1. Dispatch all expired callouts (deadline-ordered). */
    while (g_hrt_soft.callout_head != NULL && g_hrt_soft.wkr_running)
    {
        CFE_PSP_HRT_Call_t   *call = g_hrt_soft.callout_head;
        CFE_PSP_HRT_Time_t    now  = CFE_PSP_GetAbsoluteTime();
        CFE_PSP_HRT_Time_t    deadline;
        CFE_PSP_HRT_Callout_t callout;
        void                 *arg;

        if (call->deadline > now)
        {
            break;
        }

        g_hrt_soft.callout_head = call->next;
        call->next              = NULL;

        deadline       = call->deadline;
        call->deadline = 0;

        CFE_PSP_Latency_Record(&g_hrt_soft.callout_latency, now - deadline);

        callout = call->callout;
        arg     = call->arg;

        (void)OS_MutSemGive(g_hrt_soft.lock_id);

        if (callout != NULL)
        {
            callout(arg);
        }

        (void)OS_MutSemTake(g_hrt_soft.lock_id);

        /* Re-enter periodic callouts unless cancelled (period == 0) inside the callback. */
        if (call->period != 0ULL)
        {
            if (call->deadline <= now)
            {
                call->deadline = deadline + call->period;
            }
            (void)hrt_callout_remove_locked(call);
            (void)hrt_callout_enter_locked(call);
        }
    }

    /* 2. Compute next wakeup timeout across pending callouts. */
    {
        CFE_PSP_HRT_Time_t now = CFE_PSP_GetAbsoluteTime();

        if (g_hrt_soft.callout_head != NULL)
        {
            CFE_PSP_HRT_Time_t rem64 = (g_hrt_soft.callout_head->deadline > now)
                                           ? (g_hrt_soft.callout_head->deadline - now)
                                           : 0ULL;
            uint32 rem               = (rem64 > (uint64)next_us) ? next_us : (uint32)rem64;
            next_us                  = rem;
            has_next                 = true;
        }

        observed_seq = hrt_soft_read_wakeup_seq();

        if (has_next && next_us > 0U)
        {
            g_hrt_soft.latency_baseline = now + (CFE_PSP_HRT_Time_t)next_us;
            g_hrt_soft.last_wait_seq    = observed_seq;
        }
        else
        {
            g_hrt_soft.latency_baseline = 0ULL;
        }
    }

    (void)OS_MutSemGive(g_hrt_soft.lock_id);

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

static void hrt_call_internal(CFE_PSP_HRT_Call_t   *entry,
                              CFE_PSP_HRT_Time_t    deadline,
                              CFE_PSP_HRT_Time_t    interval,
                              CFE_PSP_HRT_Callout_t callout,
                              void                 *arg)
{
    bool is_head;

    if (entry == NULL)
    {
        return;
    }

    if (!g_hrt_soft.initialized)
    {
        if (CFE_PSP_HRT_Init() != CFE_PSP_SUCCESS)
        {
            return;
        }
    }

    (void)OS_MutSemTake(g_hrt_soft.lock_id);

    if (entry->deadline != 0ULL)
    {
        (void)hrt_callout_remove_locked(entry);
    }

    entry->deadline = deadline;
    entry->period   = interval;
    entry->callout  = callout;
    entry->arg      = arg;

    is_head = hrt_callout_enter_locked(entry);

    if (is_head && !hrt_is_wkr_thread())
    {
        hrt_soft_signal_worker();
    }

    (void)OS_MutSemGive(g_hrt_soft.lock_id);
}

/* ==========================================================================
 * Public CFE_PSP_HRT_* API Implementation
 * ========================================================================== */

int32 CFE_PSP_HRT_Init(void)
{
    int32 status;

    if (g_hrt_soft.initialized)
    {
        return CFE_PSP_SUCCESS;
    }

    g_hrt_soft.callout_head     = NULL;
    g_hrt_soft.wakeup_seq       = 0U;
    g_hrt_soft.latency_baseline = 0ULL;
    g_hrt_soft.last_wait_seq    = 0U;

    status = CFE_PSP_Latency_InitDefault(&g_hrt_soft.tick_latency);
    if (status != CFE_PSP_SUCCESS)
    {
        return status;
    }

    status = CFE_PSP_Latency_InitDefault(&g_hrt_soft.callout_latency);
    if (status != CFE_PSP_SUCCESS)
    {
        return status;
    }

    status = OS_MutSemCreate(&g_hrt_soft.lock_id, "hrt_mtx", 0);
    if (status != OS_SUCCESS)
    {
        return CFE_PSP_ERROR;
    }

    status = OS_BinSemCreate(&g_hrt_soft.wkr_exit_sem_id, "hrt_exit", OS_SEM_EMPTY, 0);
    if (status != OS_SUCCESS)
    {
        (void)OS_MutSemDelete(g_hrt_soft.lock_id);
        g_hrt_soft.lock_id = OS_OBJECT_ID_UNDEFINED;
        return CFE_PSP_ERROR;
    }

#ifdef PSP_HRT_SOFT_USE_POSIX_COND
    {
        pthread_condattr_t cattr;
        if (pthread_mutex_init(&g_hrt_soft.wait_mutex, NULL) != 0)
        {
            (void)OS_BinSemDelete(g_hrt_soft.wkr_exit_sem_id);
            (void)OS_MutSemDelete(g_hrt_soft.lock_id);
            return CFE_PSP_ERROR;
        }
        if (pthread_condattr_init(&cattr) != 0)
        {
            (void)pthread_mutex_destroy(&g_hrt_soft.wait_mutex);
            (void)OS_BinSemDelete(g_hrt_soft.wkr_exit_sem_id);
            (void)OS_MutSemDelete(g_hrt_soft.lock_id);
            return CFE_PSP_ERROR;
        }
        if (pthread_condattr_setclock(&cattr, CLOCK_MONOTONIC) != 0 ||
            pthread_cond_init(&g_hrt_soft.wait_cond, &cattr) != 0)
        {
            (void)pthread_condattr_destroy(&cattr);
            (void)pthread_mutex_destroy(&g_hrt_soft.wait_mutex);
            (void)OS_BinSemDelete(g_hrt_soft.wkr_exit_sem_id);
            (void)OS_MutSemDelete(g_hrt_soft.lock_id);
            return CFE_PSP_ERROR;
        }
        (void)pthread_condattr_destroy(&cattr);
    }
#else
    if (OS_CondVarCreate(&g_hrt_soft.wait_condvar_id, "hrt_cv", 0) == OS_SUCCESS)
    {
        g_hrt_soft.use_osal_condvar = true;
    }
    else
    {
        g_hrt_soft.use_osal_condvar = false;
        status = OS_BinSemCreate(&g_hrt_soft.wakeup_sem_id, "hrt_sem", OS_SEM_EMPTY, 0);
        if (status != OS_SUCCESS)
        {
            (void)OS_BinSemDelete(g_hrt_soft.wkr_exit_sem_id);
            (void)OS_MutSemDelete(g_hrt_soft.lock_id);
            return CFE_PSP_ERROR;
        }
    }
#endif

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
        (void)OS_MutSemDelete(g_hrt_soft.lock_id);
        g_hrt_soft.wkr_exit_sem_id = OS_OBJECT_ID_UNDEFINED;
        g_hrt_soft.lock_id         = OS_OBJECT_ID_UNDEFINED;
        return CFE_PSP_ERROR;
    }

    g_hrt_soft.initialized = true;
    return CFE_PSP_SUCCESS;
}

int32 CFE_PSP_HRT_Deinit(void)
{
    if (!g_hrt_soft.initialized)
    {
        return CFE_PSP_SUCCESS;
    }

    (void)OS_MutSemTake(g_hrt_soft.lock_id);
    g_hrt_soft.wkr_running      = false;
    g_hrt_soft.callout_head     = NULL;
    g_hrt_soft.latency_baseline = 0ULL;
    hrt_soft_signal_worker();
    (void)OS_MutSemGive(g_hrt_soft.lock_id);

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
    (void)OS_MutSemDelete(g_hrt_soft.lock_id);

    g_hrt_soft.wkr_task_id     = OS_OBJECT_ID_UNDEFINED;
    g_hrt_soft.wkr_exit_sem_id = OS_OBJECT_ID_UNDEFINED;
    g_hrt_soft.lock_id         = OS_OBJECT_ID_UNDEFINED;
    g_hrt_soft.initialized     = false;

    return CFE_PSP_SUCCESS;
}

void CFE_PSP_HRT_StoreAbsoluteTime(volatile CFE_PSP_HRT_Time_t *time)
{
    if (time != NULL)
    {
        *time = CFE_PSP_GetAbsoluteTime();
    }
}

void CFE_PSP_HRT_CallInit(CFE_PSP_HRT_Call_t *entry)
{
    if (entry != NULL)
    {
        memset(entry, 0, sizeof(*entry));
    }
}

void CFE_PSP_HRT_CallAfter(CFE_PSP_HRT_Call_t   *entry,
                           CFE_PSP_HRT_Time_t    delay_us,
                           CFE_PSP_HRT_Callout_t callout,
                           void                 *arg)
{
    hrt_call_internal(entry, CFE_PSP_GetAbsoluteTime() + delay_us, 0ULL, callout, arg);
}

void CFE_PSP_HRT_CallEvery(CFE_PSP_HRT_Call_t   *entry,
                           CFE_PSP_HRT_Time_t    delay_us,
                           CFE_PSP_HRT_Time_t    interval_us,
                           CFE_PSP_HRT_Callout_t callout,
                           void                 *arg)
{
    hrt_call_internal(entry, CFE_PSP_GetAbsoluteTime() + delay_us, interval_us, callout, arg);
}

void CFE_PSP_HRT_CallAt(CFE_PSP_HRT_Call_t   *entry,
                        CFE_PSP_HRT_Time_t    calltime_us,
                        CFE_PSP_HRT_Callout_t callout,
                        void                 *arg)
{
    hrt_call_internal(entry, calltime_us, 0ULL, callout, arg);
}

void CFE_PSP_HRT_CallDelay(CFE_PSP_HRT_Call_t *entry, CFE_PSP_HRT_Time_t delay_us)
{
    if (entry == NULL || !g_hrt_soft.initialized)
    {
        return;
    }

    (void)OS_MutSemTake(g_hrt_soft.lock_id);
    entry->deadline = CFE_PSP_GetAbsoluteTime() + delay_us;
    (void)OS_MutSemGive(g_hrt_soft.lock_id);
}

void CFE_PSP_HRT_Cancel(CFE_PSP_HRT_Call_t *entry)
{
    bool was_head;

    if (entry == NULL || !g_hrt_soft.initialized)
    {
        return;
    }

    (void)OS_MutSemTake(g_hrt_soft.lock_id);
    was_head = (g_hrt_soft.callout_head == entry);

    (void)hrt_callout_remove_locked(entry);
    entry->deadline = 0ULL;
    entry->period   = 0ULL;

    if (was_head && !hrt_is_wkr_thread())
    {
        hrt_soft_signal_worker();
    }

    (void)OS_MutSemGive(g_hrt_soft.lock_id);
}

bool CFE_PSP_HRT_Called(CFE_PSP_HRT_Call_t *entry)
{
    bool called;

    if (entry == NULL || !g_hrt_soft.initialized)
    {
        return true;
    }

    (void)OS_MutSemTake(g_hrt_soft.lock_id);
    called = (entry->deadline == 0ULL);
    (void)OS_MutSemGive(g_hrt_soft.lock_id);

    return called;
}

int32 CFE_PSP_HRT_GetLatencySnapshot(CFE_PSP_HRT_LatencySource_t source,
                                     CFE_PSP_LatencySnapshot_t  *snapshot)
{
    CFE_PSP_LatencyHist_t *hist;
    int32                  status;

    if (snapshot == NULL)
    {
        return CFE_PSP_INVALID_POINTER;
    }

    hist = hrt_select_latency_hist(source);
    if (hist == NULL)
    {
        return CFE_PSP_ERROR;
    }

    if (!g_hrt_soft.initialized)
    {
        return CFE_PSP_ERROR;
    }

    (void)OS_MutSemTake(g_hrt_soft.lock_id);
    status = CFE_PSP_Latency_GetSnapshot(hist, snapshot);
    (void)OS_MutSemGive(g_hrt_soft.lock_id);

    return status;
}

int32 CFE_PSP_HRT_ResetLatency(CFE_PSP_HRT_LatencySource_t source)
{
    CFE_PSP_LatencyHist_t *hist;
    int32                  status;

    hist = hrt_select_latency_hist(source);
    if (hist == NULL)
    {
        return CFE_PSP_ERROR;
    }

    if (!g_hrt_soft.initialized)
    {
        return CFE_PSP_ERROR;
    }

    (void)OS_MutSemTake(g_hrt_soft.lock_id);
    status = CFE_PSP_Latency_Reset(hist);
    (void)OS_MutSemGive(g_hrt_soft.lock_id);

    return status;
}

int32 CFE_PSP_HRT_ResetAllLatency(void)
{
    int32 s1;
    int32 s2;

    if (!g_hrt_soft.initialized)
    {
        return CFE_PSP_ERROR;
    }

    (void)OS_MutSemTake(g_hrt_soft.lock_id);
    s1 = CFE_PSP_Latency_Reset(&g_hrt_soft.tick_latency);
    s2 = CFE_PSP_Latency_Reset(&g_hrt_soft.callout_latency);
    (void)OS_MutSemGive(g_hrt_soft.lock_id);

    return (s1 == CFE_PSP_SUCCESS) ? s2 : s1;
}

void hrt_posix_soft_Init(uint32 PspModuleId)
{
    (void)PspModuleId;
    memset(&g_hrt_soft, 0, sizeof(g_hrt_soft));
    g_hrt_soft.wkr_task_id     = OS_OBJECT_ID_UNDEFINED;
    g_hrt_soft.wkr_exit_sem_id = OS_OBJECT_ID_UNDEFINED;
    g_hrt_soft.lock_id         = OS_OBJECT_ID_UNDEFINED;
}
