/** @file Deterministic white-box coverage tests for hrt_posix_soft direct CFE_PSP_HRT_* implementation */
#include "cfe_psp_hrt_api.h"
#include "cfe_psp_timertick_api.h"
#include <stdio.h>
#include <string.h>

#define CHECK(expr)                                                           \
    do                                                                        \
    {                                                                         \
        if (!(expr))                                                          \
        {                                                                     \
            fprintf(stderr, "%s:%d: %s failed\n", __FILE__, __LINE__, #expr); \
            return 1;                                                         \
        }                                                                     \
    } while (0)

static uint64 g_fake_now_us    = 0ULL;
static uint32 g_lock_depth     = 0U;
static uint32 g_last_wait_ms   = 0U;
static uint32 g_callout_hits   = 0U;
static uint32 g_work_hits      = 0U;
static uint32 g_signal_count   = 0U;
static osal_id_t g_fake_task   = {1U};
static osal_id_t g_fake_other  = {2U};
static osal_id_t g_curr_task   = {2U};

void CFE_PSP_GetTime(OS_time_t *now)
{
    *now = OS_TimeFromTotalMicroseconds((int64)g_fake_now_us);
}

int32 OS_MutSemCreate(osal_id_t *sem_id, const char *sem_name, uint32 options)
{
    (void)sem_name;
    (void)options;
    *sem_id = (osal_id_t){10U};
    return OS_SUCCESS;
}

int32 OS_MutSemDelete(osal_id_t sem_id)
{
    (void)sem_id;
    return OS_SUCCESS;
}

int32 OS_MutSemTake(osal_id_t sem_id)
{
    (void)sem_id;
    g_lock_depth++;
    return OS_SUCCESS;
}

int32 OS_MutSemGive(osal_id_t sem_id)
{
    (void)sem_id;
    if (g_lock_depth > 0U)
    {
        g_lock_depth--;
    }
    return OS_SUCCESS;
}

int32 OS_BinSemCreate(osal_id_t *sem_id, const char *sem_name, uint32 sem_initial_value, uint32 options)
{
    (void)sem_name;
    (void)sem_initial_value;
    (void)options;
    *sem_id = (osal_id_t){20U};
    return OS_SUCCESS;
}

int32 OS_BinSemDelete(osal_id_t sem_id)
{
    (void)sem_id;
    return OS_SUCCESS;
}

int32 OS_BinSemGive(osal_id_t sem_id)
{
    (void)sem_id;
    g_signal_count++;
    return OS_SUCCESS;
}

int32 OS_BinSemTake(osal_id_t sem_id)
{
    (void)sem_id;
    return OS_SUCCESS;
}

int32 OS_BinSemTimedWait(osal_id_t sem_id, uint32 msecs)
{
    (void)sem_id;
    g_last_wait_ms = msecs;
    return OS_SEM_TIMEOUT;
}

int32 OS_CondVarCreate(osal_id_t *condvar_id, const char *condvar_name, uint32 options)
{
    (void)condvar_id;
    (void)condvar_name;
    (void)options;
    return OS_ERROR; /* Force portable OS_BinSem fallback for deterministic mock */
}

int32 OS_CondVarDelete(osal_id_t condvar_id)
{
    (void)condvar_id;
    return OS_SUCCESS;
}

int32 OS_CondVarLock(osal_id_t condvar_id)
{
    (void)condvar_id;
    return OS_SUCCESS;
}

int32 OS_CondVarUnlock(osal_id_t condvar_id)
{
    (void)condvar_id;
    return OS_SUCCESS;
}

int32 OS_CondVarSignal(osal_id_t condvar_id)
{
    (void)condvar_id;
    return OS_SUCCESS;
}

int32 OS_CondVarTimedWait(osal_id_t condvar_id, const OS_time_t *abs_wakeup_time)
{
    (void)condvar_id;
    (void)abs_wakeup_time;
    return OS_SEM_TIMEOUT;
}

int32 OS_GetLocalTime(OS_time_t *time_struct)
{
    *time_struct = OS_TimeFromTotalMicroseconds((int64)g_fake_now_us);
    return OS_SUCCESS;
}

int32 OS_TaskCreate(osal_id_t      *task_id,
                    const char     *task_name,
                    osal_task_entry function_pointer,
                    osal_stackptr_t stack_pointer,
                    size_t          stack_size,
                    osal_priority_t priority,
                    uint32          flags)
{
    (void)task_name;
    (void)function_pointer;
    (void)stack_pointer;
    (void)stack_size;
    (void)priority;
    (void)flags;
    *task_id = g_fake_task;
    return OS_SUCCESS;
}

osal_id_t OS_TaskGetId(void)
{
    return g_curr_task;
}

#undef PSP_HRT_SOFT_USE_POSIX_COND
#include "cfe_psp_hrt_posix_soft.c"

static void cb_advance_clock(void *arg)
{
    uint64 *burn_us = (uint64 *)arg;
    g_callout_hits++;
    if (burn_us != NULL)
    {
        g_fake_now_us += *burn_us;
    }
}

static void work_cb(void *arg)
{
    uint64 *burn_us = (uint64 *)arg;
    g_work_hits++;
    if (burn_us != NULL)
    {
        g_fake_now_us += *burn_us;
    }
}

int main(void)
{
    CFE_PSP_LatencySnapshot_t tick_snap;
    CFE_PSP_LatencySnapshot_t call_snap;
    CFE_PSP_HRT_Call_t        c1;
    CFE_PSP_HRT_Call_t        c2;
    CFE_PSP_HRT_Call_t        c3_null;
    CFE_PSP_HRT_Work_t        w1;
    uint64                    burn1_us = 35ULL;
    uint64                    burn2_us = 0ULL;

    hrt_posix_soft_Init(0U);

    /* 1. Pre-init validation */
    CHECK(CFE_PSP_HRT_GetLatencySnapshot(CFE_PSP_HRT_LATENCY_TICK, NULL) == CFE_PSP_INVALID_POINTER);
    CHECK(CFE_PSP_HRT_GetLatencySnapshot((CFE_PSP_HRT_LatencySource_t)99, &tick_snap) == CFE_PSP_ERROR);
    CHECK(CFE_PSP_HRT_GetLatencySnapshot(CFE_PSP_HRT_LATENCY_TICK, &tick_snap) == CFE_PSP_ERROR);
    CHECK(CFE_PSP_HRT_ResetLatency((CFE_PSP_HRT_LatencySource_t)99) == CFE_PSP_ERROR);
    CHECK(CFE_PSP_HRT_ResetLatency(CFE_PSP_HRT_LATENCY_TICK) == CFE_PSP_ERROR);
    CHECK(CFE_PSP_HRT_ResetAllLatency() == CFE_PSP_ERROR);

    g_fake_now_us = 1000ULL;
    g_curr_task   = g_fake_other;
    CHECK(CFE_PSP_HRT_Init() == CFE_PSP_SUCCESS);
    CHECK(CFE_PSP_HRT_WorkQueueInit() == CFE_PSP_SUCCESS); /* Idempotent */

    /* 2. Empty queue process must not record TICK or CALLOUT samples */
    hrt_work_process();
    CHECK(CFE_PSP_HRT_GetLatencySnapshot(CFE_PSP_HRT_LATENCY_TICK, &tick_snap) == CFE_PSP_SUCCESS);
    CHECK(CFE_PSP_HRT_GetLatencySnapshot(CFE_PSP_HRT_LATENCY_CALLOUT, &call_snap) == CFE_PSP_SUCCESS);
    CHECK(tick_snap.total_samples == 0ULL);
    CHECK(call_snap.total_samples == 0ULL);

    /* 3. Schedule 3 callouts at 200000 us and verify deadline baseline is set on wkr_hrt */
    g_fake_now_us = 199000ULL;
    g_curr_task   = g_fake_task; /* Avoid bumping wakeup_seq during enqueue */
    CFE_PSP_HRT_CallInit(&c1);
    CFE_PSP_HRT_CallInit(&c2);
    CFE_PSP_HRT_CallInit(&c3_null);
    CFE_PSP_HRT_CallAt(&c1, 200000ULL, cb_advance_clock, &burn1_us);
    CFE_PSP_HRT_CallAt(&c2, 200000ULL, cb_advance_clock, &burn2_us);
    CFE_PSP_HRT_CallAt(&c3_null, 200000ULL, NULL, NULL);

    hrt_work_process();
    CHECK(g_hrt_soft.latency_baseline == 200000ULL);
    CHECK(g_last_wait_ms == 1U);

    /* Wake up 4 us late: TICK = 4 us; c1 = 4 us (+35 burn); c2 = 39 us; c3_null = 39 us */
    g_fake_now_us = 200004ULL;
    hrt_work_process();

    CHECK(g_callout_hits == 2U);
    CHECK(CFE_PSP_HRT_Called(&c3_null) == true);

    CHECK(CFE_PSP_HRT_GetLatencySnapshot(CFE_PSP_HRT_LATENCY_TICK, &tick_snap) == CFE_PSP_SUCCESS);
    CHECK(tick_snap.total_samples == 1ULL);
    CHECK(tick_snap.counters[2] == 1U); /* 4 us <= 5 us */
    CHECK(tick_snap.max_latency_us == 4ULL);

    CHECK(CFE_PSP_HRT_GetLatencySnapshot(CFE_PSP_HRT_LATENCY_CALLOUT, &call_snap) == CFE_PSP_SUCCESS);
    CHECK(call_snap.total_samples == 3ULL);
    CHECK(call_snap.counters[2] == 1U); /* c1: 4 us <= 5 us */
    CHECK(call_snap.counters[5] == 2U); /* c2 & c3_null: 39 us <= 50 us */
    CHECK(call_snap.max_latency_us == 39ULL);

    /* 4. Delayed WorkQueue scheduling & execution */
    g_fake_now_us = 300000ULL;
    CHECK(CFE_PSP_HRT_WorkQueue(&w1, work_cb, &burn2_us, 5000U) == CFE_PSP_SUCCESS);
    hrt_work_process();
    CHECK(g_hrt_soft.latency_baseline == 305000ULL);

    /* Wake up 2 us early -> TICK clamps to 0 us, work not yet due */
    g_fake_now_us = 304998ULL;
    hrt_work_process();
    CHECK(g_work_hits == 0U);
    CHECK(CFE_PSP_HRT_GetLatencySnapshot(CFE_PSP_HRT_LATENCY_TICK, &tick_snap) == CFE_PSP_SUCCESS);
    CHECK(tick_snap.total_samples == 2ULL);
    CHECK(tick_snap.counters[0] == 1U); /* 0 us <= 1 us */

    /* Wake up > 65535 us late -> overflow bucket [8] */
    g_fake_now_us = 370537ULL;
    hrt_work_process();
    CHECK(g_work_hits == 1U);

    CHECK(CFE_PSP_HRT_GetLatencySnapshot(CFE_PSP_HRT_LATENCY_TICK, &tick_snap) == CFE_PSP_SUCCESS);
    CHECK(tick_snap.total_samples == 3ULL);
    CHECK(tick_snap.counters[8] == 1U);

    CHECK(CFE_PSP_HRT_GetLatencySnapshot(CFE_PSP_HRT_LATENCY_CALLOUT, &call_snap) == CFE_PSP_SUCCESS);
    CHECK(call_snap.total_samples == 4ULL);
    CHECK(call_snap.counters[8] == 1U);

    /* 5. Cancel & Reset */
    g_fake_now_us = 400000ULL;
    CFE_PSP_HRT_CallAt(&c1, 410000ULL, cb_advance_clock, &burn2_us);
    CHECK(CFE_PSP_HRT_Called(&c1) == false);
    CFE_PSP_HRT_Cancel(&c1);
    CHECK(CFE_PSP_HRT_Called(&c1) == true);

    CHECK(CFE_PSP_HRT_ResetLatency(CFE_PSP_HRT_LATENCY_TICK) == CFE_PSP_SUCCESS);
    CHECK(CFE_PSP_HRT_GetLatencySnapshot(CFE_PSP_HRT_LATENCY_TICK, &tick_snap) == CFE_PSP_SUCCESS);
    CHECK(CFE_PSP_HRT_GetLatencySnapshot(CFE_PSP_HRT_LATENCY_CALLOUT, &call_snap) == CFE_PSP_SUCCESS);
    CHECK(tick_snap.total_samples == 0ULL);
    CHECK(call_snap.total_samples == 4ULL);

    CHECK(CFE_PSP_HRT_ResetAllLatency() == CFE_PSP_SUCCESS);
    CHECK(CFE_PSP_HRT_GetLatencySnapshot(CFE_PSP_HRT_LATENCY_CALLOUT, &call_snap) == CFE_PSP_SUCCESS);
    CHECK(call_snap.total_samples == 0ULL);
    CHECK(call_snap.max_latency_us == 0ULL);
    CHECK(g_lock_depth == 0U);

    CHECK(CFE_PSP_HRT_Deinit() == CFE_PSP_SUCCESS);
    return 0;
}
