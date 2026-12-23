/************************************************************************
 * Software High-Resolution Timer (HRT) PSP Backend Module (OSAL-based)
 *
 * Consolidates the software timer simulation responsibilities previously
 * split across PX4 POSIX drv_hrt.cpp, hrt_queue.c, hrt_thread.c, and
 * hrt_work_cancel.c, replacing SIGCONT/dq_queue_s with OSAL primitives
 * (and optional POSIX CLOCK_MONOTONIC condition wait for us precision).
 ************************************************************************/

#include "cfe_psp.h"
#include "cfe_psp_module.h"
#include "cfe_psp_hrt_backend.h"

#include <string.h>

#ifdef PSP_HRT_SOFT_USE_POSIX_COND
#include <errno.h>
#include <pthread.h>
#include <time.h>
#endif

#ifndef PSP_HRT_SOFT_TASK_STACK_SIZE
#define PSP_HRT_SOFT_TASK_STACK_SIZE 8192U
#endif

#ifndef PSP_HRT_SOFT_TASK_PRIORITY
#define PSP_HRT_SOFT_TASK_PRIORITY 5U
#endif

#ifndef PSP_HRT_SOFT_IDLE_TIMEOUT_MS
#define PSP_HRT_SOFT_IDLE_TIMEOUT_MS 1000U
#endif

CFE_PSP_MODULE_DECLARE_SIMPLE(hrt_soft_osal);

static struct
{
    osal_id_t          task_id;
    osal_id_t          lock_id;
    osal_id_t          wakeup_sem_id;
    CFE_PSP_HRT_Time_t next_deadline_us;
    bool               has_deadline;
    bool               running;
    bool               initialized;
#ifdef PSP_HRT_SOFT_USE_POSIX_COND
    pthread_mutex_t wait_mutex;
    pthread_cond_t  wait_cond;
#endif
} g_hrt_soft;

static CFE_PSP_HRT_Time_t hrt_soft_get_time_us(void)
{
#ifdef PSP_HRT_SOFT_USE_POSIX_COND
    struct timespec now;
    if (clock_gettime(CLOCK_MONOTONIC, &now) == 0)
    {
        return ((CFE_PSP_HRT_Time_t)now.tv_sec * 1000000ULL) + (CFE_PSP_HRT_Time_t)(now.tv_nsec / 1000L);
    }
    return 0;
#else
    OS_time_t now = {0};
    CFE_PSP_GetTime(&now);
    return ((CFE_PSP_HRT_Time_t)OS_TimeGetTotalSeconds(now) * 1000000ULL) +
           (CFE_PSP_HRT_Time_t)OS_TimeGetMicrosecondsPart(now);
#endif
}

static uintptr_t hrt_soft_lock(void)
{
    (void)OS_MutSemTake(g_hrt_soft.lock_id);
    return 0;
}

static void hrt_soft_unlock(uintptr_t state)
{
    (void)state;
    (void)OS_MutSemGive(g_hrt_soft.lock_id);
}

static void hrt_soft_schedule_next(CFE_PSP_HRT_Time_t deadline_us)
{
    /* Called while g_hrt_soft.lock_id is held by cfe_psp_hrt_core. */
    if (deadline_us == 0)
    {
        g_hrt_soft.has_deadline     = false;
        g_hrt_soft.next_deadline_us = 0;
    }
    else
    {
        g_hrt_soft.has_deadline     = true;
        g_hrt_soft.next_deadline_us = deadline_us;
    }

#ifdef PSP_HRT_SOFT_USE_POSIX_COND
    (void)pthread_mutex_lock(&g_hrt_soft.wait_mutex);
    (void)pthread_cond_signal(&g_hrt_soft.wait_cond);
    (void)pthread_mutex_unlock(&g_hrt_soft.wait_mutex);
#else
    (void)OS_BinSemGive(g_hrt_soft.wakeup_sem_id);
#endif
}

static void hrt_soft_wait(bool has_deadline, CFE_PSP_HRT_Time_t deadline_us)
{
    CFE_PSP_HRT_Time_t now = hrt_soft_get_time_us();

    if (has_deadline && deadline_us <= now)
    {
        return;
    }

#ifdef PSP_HRT_SOFT_USE_POSIX_COND
    struct timespec ts;
    CFE_PSP_HRT_Time_t target_us = has_deadline ? deadline_us : (now + ((CFE_PSP_HRT_Time_t)PSP_HRT_SOFT_IDLE_TIMEOUT_MS * 1000ULL));

    ts.tv_sec  = (time_t)(target_us / 1000000ULL);
    ts.tv_nsec = (long)((target_us % 1000000ULL) * 1000ULL);

    (void)pthread_mutex_lock(&g_hrt_soft.wait_mutex);
    (void)pthread_cond_timedwait(&g_hrt_soft.wait_cond, &g_hrt_soft.wait_mutex, &ts);
    (void)pthread_mutex_unlock(&g_hrt_soft.wait_mutex);
#else
    uint32 timeout_ms = PSP_HRT_SOFT_IDLE_TIMEOUT_MS;

    if (has_deadline)
    {
        CFE_PSP_HRT_Time_t delta_us = deadline_us - now;
        /* Round up to at least 1 ms so OS_BinSemTimedWait does not spin. */
        timeout_ms = (uint32)((delta_us + 999ULL) / 1000ULL);
        if (timeout_ms == 0)
        {
            timeout_ms = 1;
        }
    }

    (void)OS_BinSemTimedWait(g_hrt_soft.wakeup_sem_id, timeout_ms);
#endif
}

static void hrt_soft_worker_task(void)
{
    while (g_hrt_soft.running)
    {
        bool               has_deadline;
        CFE_PSP_HRT_Time_t deadline_us;

        (void)OS_MutSemTake(g_hrt_soft.lock_id);
        has_deadline = g_hrt_soft.has_deadline;
        deadline_us  = g_hrt_soft.next_deadline_us;
        (void)OS_MutSemGive(g_hrt_soft.lock_id);

        hrt_soft_wait(has_deadline, deadline_us);

        if (!g_hrt_soft.running)
        {
            break;
        }

        CFE_PSP_HRT_TimerCallback();
    }
}

static int32 hrt_soft_init(void)
{
    int32 status;

    if (g_hrt_soft.initialized)
    {
        return CFE_PSP_SUCCESS;
    }

    status = OS_MutSemCreate(&g_hrt_soft.lock_id, "hrt_soft_mtx", 0);
    if (status != OS_SUCCESS)
    {
        return CFE_PSP_ERROR;
    }

#ifdef PSP_HRT_SOFT_USE_POSIX_COND
    pthread_condattr_t cattr;
    if (pthread_mutex_init(&g_hrt_soft.wait_mutex, NULL) != 0)
    {
        (void)OS_MutSemDelete(g_hrt_soft.lock_id);
        return CFE_PSP_ERROR;
    }
    if (pthread_condattr_init(&cattr) != 0 ||
        pthread_condattr_setclock(&cattr, CLOCK_MONOTONIC) != 0 ||
        pthread_cond_init(&g_hrt_soft.wait_cond, &cattr) != 0)
    {
        (void)pthread_condattr_destroy(&cattr);
        (void)pthread_mutex_destroy(&g_hrt_soft.wait_mutex);
        (void)OS_MutSemDelete(g_hrt_soft.lock_id);
        return CFE_PSP_ERROR;
    }
    (void)pthread_condattr_destroy(&cattr);
#else
    status = OS_BinSemCreate(&g_hrt_soft.wakeup_sem_id, "hrt_soft_sem", OS_SEM_EMPTY, 0);
    if (status != OS_SUCCESS)
    {
        (void)OS_MutSemDelete(g_hrt_soft.lock_id);
        return CFE_PSP_ERROR;
    }
#endif

    g_hrt_soft.running = true;

    status = OS_TaskCreate(&g_hrt_soft.task_id,
                           "hrt_soft",
                           hrt_soft_worker_task,
                           OSAL_TASK_STACK_ALLOCATE,
                           PSP_HRT_SOFT_TASK_STACK_SIZE,
                           PSP_HRT_SOFT_TASK_PRIORITY,
                           0);
    if (status != OS_SUCCESS)
    {
        g_hrt_soft.running = false;
#ifdef PSP_HRT_SOFT_USE_POSIX_COND
        (void)pthread_cond_destroy(&g_hrt_soft.wait_cond);
        (void)pthread_mutex_destroy(&g_hrt_soft.wait_mutex);
#else
        (void)OS_BinSemDelete(g_hrt_soft.wakeup_sem_id);
#endif
        (void)OS_MutSemDelete(g_hrt_soft.lock_id);
        return CFE_PSP_ERROR;
    }

    g_hrt_soft.initialized = true;
    return CFE_PSP_SUCCESS;
}

static const CFE_PSP_HRT_Backend_t g_hrt_soft_backend = {
    .Init         = hrt_soft_init,
    .GetTimeUs    = hrt_soft_get_time_us,
    .ScheduleNext = hrt_soft_schedule_next,
    .Lock         = hrt_soft_lock,
    .Unlock       = hrt_soft_unlock,
    .IsIsrContext = false,
};

void hrt_soft_osal_Init(uint32 PspModuleId)
{
    (void)PspModuleId;
    memset(&g_hrt_soft, 0, sizeof(g_hrt_soft));
    (void)CFE_PSP_HRT_RegisterBackend(&g_hrt_soft_backend);
}
