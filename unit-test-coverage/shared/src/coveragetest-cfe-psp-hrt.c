/** @file Deterministic white-box coverage tests for cfe_psp_hrt_core.c dual latency histograms */
#include "cfe_psp_hrt_backend.h"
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

static uint64 g_fake_now_us        = 0ULL;
static uint64 g_scheduled_deadline = 0ULL;
static uint32 g_schedule_calls     = 0U;
static uint32 g_lock_depth         = 0U;
static uint32 g_lock_acquires      = 0U;

void CFE_PSP_GetTime(OS_time_t *now)
{
    *now = OS_TimeFromTotalMicroseconds((int64)g_fake_now_us);
}

static int32 mock_init(void)
{
    return CFE_PSP_SUCCESS;
}

static void mock_deinit(void)
{
}

static void mock_schedule_next(CFE_PSP_HRT_Time_t deadline_us)
{
    /* Must always be called under backend Lock */
    if (g_lock_depth > 0U)
    {
        g_scheduled_deadline = deadline_us;
        g_schedule_calls++;
    }
}

static uintptr_t mock_lock(void)
{
    g_lock_depth++;
    g_lock_acquires++;
    return 0x5AU;
}

static void mock_unlock(uintptr_t state)
{
    if (state == 0x5AU && g_lock_depth > 0U)
    {
        g_lock_depth--;
    }
}

static void cb_advance_clock(void *arg)
{
    uint64 *burn_us = (uint64 *)arg;
    if (burn_us != NULL)
    {
        g_fake_now_us += *burn_us;
    }
}

int main(void)
{
    CFE_PSP_HRT_Backend_t     backend;
    CFE_PSP_LatencySnapshot_t tick_snap;
    CFE_PSP_LatencySnapshot_t call_snap;
    CFE_PSP_HRT_Call_t        c1;
    CFE_PSP_HRT_Call_t        c2;
    CFE_PSP_HRT_Call_t        c3_null;
    uint64                    burn1_us = 35ULL;
    uint64                    burn2_us = 0ULL;

    memset(&backend, 0, sizeof(backend));
    backend.Init          = mock_init;
    backend.Deinit        = mock_deinit;
    backend.ScheduleNext  = mock_schedule_next;
    backend.Lock          = mock_lock;
    backend.Unlock        = mock_unlock;
    backend.IntervalMinUs = 50U;
    backend.IntervalMaxUs = 50000U;
    backend.IsIsrContext  = true;

    /* 1. Pre-registration / pre-init validation */
    CHECK(CFE_PSP_HRT_GetLatencySnapshot(CFE_PSP_HRT_LATENCY_TICK, NULL) == CFE_PSP_INVALID_POINTER);
    CHECK(CFE_PSP_HRT_GetLatencySnapshot((CFE_PSP_HRT_LatencySource_t)99, &tick_snap) == CFE_PSP_ERROR);
    CHECK(CFE_PSP_HRT_GetLatencySnapshot(CFE_PSP_HRT_LATENCY_TICK, &tick_snap) == CFE_PSP_ERROR_NOT_IMPLEMENTED);
    CHECK(CFE_PSP_HRT_ResetLatency((CFE_PSP_HRT_LatencySource_t)99) == CFE_PSP_ERROR);
    CHECK(CFE_PSP_HRT_ResetLatency(CFE_PSP_HRT_LATENCY_TICK) == CFE_PSP_ERROR_NOT_IMPLEMENTED);
    CHECK(CFE_PSP_HRT_ResetAllLatency() == CFE_PSP_ERROR_NOT_IMPLEMENTED);

    CHECK(CFE_PSP_HRT_RegisterBackend(&backend) == CFE_PSP_SUCCESS);
    CHECK(CFE_PSP_HRT_GetLatencySnapshot(CFE_PSP_HRT_LATENCY_TICK, &tick_snap) == CFE_PSP_ERROR);
    CHECK(CFE_PSP_HRT_ResetLatency(CFE_PSP_HRT_LATENCY_TICK) == CFE_PSP_ERROR);
    CHECK(CFE_PSP_HRT_ResetAllLatency() == CFE_PSP_ERROR);

    g_fake_now_us = 1000ULL;
    CHECK(CFE_PSP_HRT_Init() == CFE_PSP_SUCCESS);

    /* 2. Unscheduled boot ISR (baseline == 0) & subsequent empty-queue IntervalMaxUs keepalive tick
     * must NOT pollute either Tick or Callout histogram! */
    CFE_PSP_HRT_TimerCallbackAt(1000ULL);
    CHECK(g_scheduled_deadline == 51000ULL); /* IntervalMaxUs rollover scheduled */

    g_fake_now_us = 51025ULL;
    CFE_PSP_HRT_TimerCallbackAt(51025ULL); /* Empty-queue keepalive fires 25 us late */

    CHECK(CFE_PSP_HRT_GetLatencySnapshot(CFE_PSP_HRT_LATENCY_TICK, &tick_snap) == CFE_PSP_SUCCESS);
    CHECK(CFE_PSP_HRT_GetLatencySnapshot(CFE_PSP_HRT_LATENCY_CALLOUT, &call_snap) == CFE_PSP_SUCCESS);
    CHECK(tick_snap.total_samples == 0ULL);
    CHECK(call_snap.total_samples == 0ULL);

    /* 3. Cancel head entry returning queue to empty must clear baseline so idle tick is skipped */
    g_fake_now_us = 60000ULL;
    CFE_PSP_HRT_CallInit(&c1);
    CFE_PSP_HRT_CallAt(&c1, 61000ULL, cb_advance_clock, &burn2_us);
    CHECK(g_scheduled_deadline == 61000ULL);
    CFE_PSP_HRT_Cancel(&c1);
    CHECK(g_scheduled_deadline == 110000ULL); /* Back to IntervalMaxUs keepalive */

    g_fake_now_us = 110015ULL;
    CFE_PSP_HRT_TimerCallbackAt(110015ULL);
    CHECK(CFE_PSP_HRT_GetLatencySnapshot(CFE_PSP_HRT_LATENCY_TICK, &tick_snap) == CFE_PSP_SUCCESS);
    CHECK(tick_snap.total_samples == 0ULL);

    /* 4. Multi-callout single tick:
     *    - Three entries scheduled at deadline = 200000 us (c1 burns 35 us, c2 burns 0 us, c3 has NULL callout)
     *    - ISR arrives 4 us late at actual_us = 200004, while clock inside ISR starts at 200006:
     *      * Tick histogram: 1 sample of (200004 - 200000) = 4 us -> bucket 2 (<= 5 us)
     *      * Callout #1 (c1): dequeued at 200006 -> latency 6 us -> bucket 3 (<= 10 us), advances clock by 35 us to 200041
     *      * Callout #2 (c2): dequeued at 200041 -> latency 41 us -> bucket 5 (<= 50 us)
     *      * Callout #3 (c3_null, callout == NULL): dequeued at 200041 -> latency 41 us -> bucket 5 (<= 50 us)
     */
    g_fake_now_us = 199000ULL;
    CFE_PSP_HRT_CallInit(&c1);
    CFE_PSP_HRT_CallInit(&c2);
    CFE_PSP_HRT_CallInit(&c3_null);
    CFE_PSP_HRT_CallAt(&c1, 200000ULL, cb_advance_clock, &burn1_us);
    CFE_PSP_HRT_CallAt(&c2, 200000ULL, cb_advance_clock, &burn2_us);
    CFE_PSP_HRT_CallAt(&c3_null, 200000ULL, NULL, NULL);
    CHECK(g_scheduled_deadline == 200000ULL);

    g_fake_now_us = 200006ULL;
    CFE_PSP_HRT_TimerCallbackAt(200004ULL);

    CHECK(CFE_PSP_HRT_GetLatencySnapshot(CFE_PSP_HRT_LATENCY_TICK, &tick_snap) == CFE_PSP_SUCCESS);
    CHECK(tick_snap.total_samples == 1ULL);
    CHECK(tick_snap.counters[2] == 1U); /* 4 us <= 5 us */
    CHECK(tick_snap.max_latency_us == 4ULL);

    CHECK(CFE_PSP_HRT_GetLatencySnapshot(CFE_PSP_HRT_LATENCY_CALLOUT, &call_snap) == CFE_PSP_SUCCESS);
    CHECK(call_snap.total_samples == 3ULL);
    CHECK(call_snap.counters[3] == 1U); /* 6 us <= 10 us */
    CHECK(call_snap.counters[5] == 2U); /* two 41 us <= 50 us */
    CHECK(call_snap.max_latency_us == 41ULL);
    CHECK(CFE_PSP_HRT_Called(&c3_null) == true);

    /* 5. Early wakeup (actual_us < baseline) clamps to 0 us (no uint16 underflow!)
     *    and >65535 us delay (65537 us) lands in overflow bucket [8] (no uint16 wraparound!) */
    g_fake_now_us = 300000ULL;
    CFE_PSP_HRT_CallAt(&c1, 301000ULL, cb_advance_clock, &burn2_us);
    CHECK(g_scheduled_deadline == 301000ULL);

    /* Early wakeup at 300998 (2 us early); callout not yet expired, rescheduled */
    g_fake_now_us = 300998ULL;
    CFE_PSP_HRT_TimerCallbackAt(300998ULL);
    CHECK(CFE_PSP_HRT_GetLatencySnapshot(CFE_PSP_HRT_LATENCY_TICK, &tick_snap) == CFE_PSP_SUCCESS);
    CHECK(tick_snap.total_samples == 2ULL);
    CHECK(tick_snap.counters[0] == 1U); /* 0 us <= 1 us */

    /* Rescheduled to 300998 + 50 (IntervalMinUs) = 301048; now arrives 65537 us late at 366585! */
    CHECK(g_scheduled_deadline == 301048ULL);
    g_fake_now_us = 366585ULL;
    CFE_PSP_HRT_TimerCallback(); /* Also exercises convenience wrapper */

    CHECK(CFE_PSP_HRT_GetLatencySnapshot(CFE_PSP_HRT_LATENCY_TICK, &tick_snap) == CFE_PSP_SUCCESS);
    CHECK(tick_snap.total_samples == 3ULL);
    CHECK(tick_snap.counters[8] == 1U); /* 65537 us > 1000 us overflow bucket */
    CHECK(tick_snap.max_latency_us == 65537ULL);

    CHECK(CFE_PSP_HRT_GetLatencySnapshot(CFE_PSP_HRT_LATENCY_CALLOUT, &call_snap) == CFE_PSP_SUCCESS);
    CHECK(call_snap.total_samples == 4ULL);
    CHECK(call_snap.counters[8] == 1U); /* 366585 - 301000 = 65585 us > 1000 us */
    CHECK(call_snap.max_latency_us == 65585ULL);

    /* 6. Independent reset of TICK vs CALLOUT, and ResetAllLatency */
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
