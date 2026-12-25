/************************************************************************
 * Shared High-Resolution Timer (HRT) Callout Queue, Dispatcher & Dual Latency
 *
 * Functional behavior:
 * - Deadline-ordered FIFO callout list with IntervalMinUs / IntervalMaxUs clamping
 * - Dual private CFE_PSP_LatencyHist_t instances:
 *   1. CFE_PSP_HRT_LATENCY_TICK: per-wakeup timer jitter (actual_us - scheduled baseline),
 *      filtering out unscheduled (baseline == 0) and empty-queue IntervalMaxUs keepalive ticks,
 *      full 64-bit arithmetic with early-wakeup clamping to 0
 *   2. CFE_PSP_HRT_LATENCY_CALLOUT: Zephyr-aligned per-callout dispatch latency
 *      (now - entry->deadline at dequeue, including NULL-callout timeout entries)
 * - IsIsrContext-aware locking (recursive lock held across callouts on software
 *   backends; IRQ lock released around callouts on hardware/RTOS ISR backends)
 * - Idempotent WorkQueueInit + Init coordination and multi-node WorkQueue forwarding
 ************************************************************************/

#include "cfe_psp_hrt_backend.h"
#include "cfe_psp_timertick_api.h"

#include <string.h>

static const CFE_PSP_HRT_Backend_t *g_hrt_backend        = NULL;
static CFE_PSP_HRT_Call_t          *g_callout_head       = NULL;
static CFE_PSP_HRT_Time_t           g_latency_baseline   = 0;
static CFE_PSP_LatencyHist_t        g_hrt_tick_latency;
static CFE_PSP_LatencyHist_t        g_hrt_callout_latency;
static bool                         g_hrt_initialized    = false;

static CFE_PSP_LatencyHist_t *hrt_select_latency_hist(CFE_PSP_HRT_LatencySource_t source)
{
    switch (source)
    {
        case CFE_PSP_HRT_LATENCY_TICK:
            return &g_hrt_tick_latency;
        case CFE_PSP_HRT_LATENCY_CALLOUT:
            return &g_hrt_callout_latency;
        default:
            return NULL;
    }
}

/* Must be called with backend Lock held. Does NOT dereference entry->next unless found in list. */
static bool hrt_queue_remove_locked(CFE_PSP_HRT_Call_t *entry)
{
    CFE_PSP_HRT_Call_t *prev = NULL;
    CFE_PSP_HRT_Call_t *curr = g_callout_head;

    while (curr != NULL)
    {
        if (curr == entry)
        {
            if (prev == NULL)
            {
                g_callout_head = curr->next;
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

/* Clamps to [now + IntervalMinUs, now + IntervalMaxUs]. Clears g_latency_baseline when queue is empty. */
static void hrt_reschedule_locked(void)
{
    CFE_PSP_HRT_Time_t now;
    CFE_PSP_HRT_Time_t deadline;
    uint32             min_us;
    uint32             max_us;

    if (g_hrt_backend == NULL || g_hrt_backend->ScheduleNext == NULL)
    {
        return;
    }

    now    = CFE_PSP_GetAbsoluteTime();
    min_us = g_hrt_backend->IntervalMinUs;
    max_us = g_hrt_backend->IntervalMaxUs;

    if (g_callout_head == NULL)
    {
        /* Do not count empty-queue disarm or IntervalMaxUs rollover keepalive wakeups in Tick histogram. */
        g_latency_baseline = 0;

        if (max_us == 0U)
        {
            g_hrt_backend->ScheduleNext(0);
            return;
        }

        deadline = now + (CFE_PSP_HRT_Time_t)max_us;
        g_hrt_backend->ScheduleNext(deadline);
        return;
    }

    deadline = g_callout_head->deadline;

    if (deadline <= (now + (CFE_PSP_HRT_Time_t)min_us))
    {
        deadline = now + (CFE_PSP_HRT_Time_t)min_us;
    }
    else if ((max_us > 0U) && (deadline > (now + (CFE_PSP_HRT_Time_t)max_us)))
    {
        deadline = now + (CFE_PSP_HRT_Time_t)max_us;
    }

    g_latency_baseline = deadline;
    g_hrt_backend->ScheduleNext(deadline);
}

/* Matches PX4 hrt_call_enter(): sorted by deadline, FIFO for equal deadlines. */
static void hrt_queue_enter_locked(CFE_PSP_HRT_Call_t *entry)
{
    if (g_callout_head == NULL || entry->deadline < g_callout_head->deadline)
    {
        entry->next    = g_callout_head;
        g_callout_head = entry;
        hrt_reschedule_locked();
        return;
    }

    CFE_PSP_HRT_Call_t *curr = g_callout_head;
    while (curr->next != NULL && entry->deadline >= curr->next->deadline)
    {
        curr = curr->next;
    }

    entry->next = curr->next;
    curr->next  = entry;
}

static void hrt_call_internal(CFE_PSP_HRT_Call_t   *entry,
                              CFE_PSP_HRT_Time_t    deadline,
                              CFE_PSP_HRT_Time_t    interval,
                              CFE_PSP_HRT_Callout_t callout,
                              void                 *arg)
{
    uintptr_t state;

    if (entry == NULL || g_hrt_backend == NULL)
    {
        return;
    }

    state = g_hrt_backend->Lock();

    if (entry->deadline != 0)
    {
        (void)hrt_queue_remove_locked(entry);
    }

    entry->deadline = deadline;
    entry->period   = interval;
    entry->callout  = callout;
    entry->arg      = arg;

    hrt_queue_enter_locked(entry);

    g_hrt_backend->Unlock(state);
}

int32 CFE_PSP_HRT_RegisterBackend(const CFE_PSP_HRT_Backend_t *backend)
{
    if (backend == NULL || backend->Lock == NULL || backend->Unlock == NULL)
    {
        return CFE_PSP_INVALID_POINTER;
    }

    g_hrt_backend = backend;
    return CFE_PSP_SUCCESS;
}

int32 CFE_PSP_HRT_WorkQueueInit(void)
{
    if (g_hrt_backend == NULL || g_hrt_backend->WorkQueueInit == NULL)
    {
        return CFE_PSP_ERROR_NOT_IMPLEMENTED;
    }

    return g_hrt_backend->WorkQueueInit();
}

int32 CFE_PSP_HRT_Init(void)
{
    int32 status;

    if (g_hrt_backend == NULL)
    {
        return CFE_PSP_ERROR_NOT_IMPLEMENTED;
    }

    if (g_hrt_initialized)
    {
        return CFE_PSP_SUCCESS;
    }

    g_callout_head     = NULL;
    g_latency_baseline = 0;

    status = CFE_PSP_Latency_InitDefault(&g_hrt_tick_latency);
    if (status != CFE_PSP_SUCCESS)
    {
        return status;
    }

    status = CFE_PSP_Latency_InitDefault(&g_hrt_callout_latency);
    if (status != CFE_PSP_SUCCESS)
    {
        return status;
    }

    /* Automatically initialize backend work queue if provided (idempotent). */
    if (g_hrt_backend->WorkQueueInit != NULL)
    {
        status = g_hrt_backend->WorkQueueInit();
        if (status != CFE_PSP_SUCCESS)
        {
            return status;
        }
    }

    if (g_hrt_backend->Init != NULL)
    {
        status = g_hrt_backend->Init();
        if (status != CFE_PSP_SUCCESS)
        {
            return status;
        }
    }

    g_hrt_initialized = true;
    return CFE_PSP_SUCCESS;
}

int32 CFE_PSP_HRT_Deinit(void)
{
    if (g_hrt_backend == NULL)
    {
        return CFE_PSP_ERROR_NOT_IMPLEMENTED;
    }

    if (!g_hrt_initialized && g_hrt_backend->Deinit == NULL)
    {
        return CFE_PSP_SUCCESS;
    }

    if (g_hrt_backend->Deinit != NULL)
    {
        g_hrt_backend->Deinit();
    }

    g_callout_head     = NULL;
    g_latency_baseline = 0;
    g_hrt_initialized  = false;
    return CFE_PSP_SUCCESS;
}

void CFE_PSP_HRT_StoreAbsoluteTime(volatile CFE_PSP_HRT_Time_t *time)
{
    if (time == NULL || g_hrt_backend == NULL)
    {
        return;
    }

    if (g_hrt_backend->IsIsrContext)
    {
        uintptr_t state = g_hrt_backend->Lock();
        *time           = CFE_PSP_GetAbsoluteTime();
        g_hrt_backend->Unlock(state);
    }
    else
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
    hrt_call_internal(entry, CFE_PSP_GetAbsoluteTime() + delay_us, 0, callout, arg);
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
    hrt_call_internal(entry, calltime_us, 0, callout, arg);
}

void CFE_PSP_HRT_CallDelay(CFE_PSP_HRT_Call_t *entry, CFE_PSP_HRT_Time_t delay_us)
{
    uintptr_t state;

    if (entry == NULL || g_hrt_backend == NULL)
    {
        return;
    }

    state           = g_hrt_backend->Lock();
    entry->deadline = CFE_PSP_GetAbsoluteTime() + delay_us;
    g_hrt_backend->Unlock(state);
}

void CFE_PSP_HRT_Cancel(CFE_PSP_HRT_Call_t *entry)
{
    uintptr_t state;
    bool      was_head;

    if (entry == NULL || g_hrt_backend == NULL)
    {
        return;
    }

    state    = g_hrt_backend->Lock();
    was_head = (g_callout_head == entry);

    (void)hrt_queue_remove_locked(entry);
    entry->deadline = 0;
    entry->period   = 0;

    if (was_head)
    {
        hrt_reschedule_locked();
    }

    g_hrt_backend->Unlock(state);
}

bool CFE_PSP_HRT_Called(CFE_PSP_HRT_Call_t *entry)
{
    uintptr_t state;
    bool      called;

    if (entry == NULL || g_hrt_backend == NULL)
    {
        return true;
    }

    state  = g_hrt_backend->Lock();
    called = (entry->deadline == 0);
    g_hrt_backend->Unlock(state);

    return called;
}

int32 CFE_PSP_HRT_WorkQueue(CFE_PSP_HRT_Work_t  *work,
                            CFE_PSP_HRT_Worker_t worker,
                            void                *arg,
                            uint32               delay_us)
{
    if (g_hrt_backend == NULL || g_hrt_backend->WorkQueue == NULL)
    {
        return CFE_PSP_ERROR_NOT_IMPLEMENTED;
    }

    if (work == NULL)
    {
        return CFE_PSP_INVALID_POINTER;
    }

    return g_hrt_backend->WorkQueue(work, worker, arg, delay_us);
}

void CFE_PSP_HRT_WorkCancel(CFE_PSP_HRT_Work_t *work)
{
    if (work == NULL || g_hrt_backend == NULL || g_hrt_backend->WorkCancel == NULL)
    {
        return;
    }

    g_hrt_backend->WorkCancel(work);
}

int32 CFE_PSP_HRT_GetLatencySnapshot(CFE_PSP_HRT_LatencySource_t source,
                                     CFE_PSP_LatencySnapshot_t  *snapshot)
{
    CFE_PSP_LatencyHist_t *hist;
    uintptr_t              state;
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

    if (g_hrt_backend == NULL)
    {
        return CFE_PSP_ERROR_NOT_IMPLEMENTED;
    }

    if (!g_hrt_initialized)
    {
        return CFE_PSP_ERROR;
    }

    state  = g_hrt_backend->Lock();
    status = CFE_PSP_Latency_GetSnapshot(hist, snapshot);
    g_hrt_backend->Unlock(state);
    return status;
}

int32 CFE_PSP_HRT_ResetLatency(CFE_PSP_HRT_LatencySource_t source)
{
    CFE_PSP_LatencyHist_t *hist;
    uintptr_t              state;
    int32                  status;

    hist = hrt_select_latency_hist(source);
    if (hist == NULL)
    {
        return CFE_PSP_ERROR;
    }

    if (g_hrt_backend == NULL)
    {
        return CFE_PSP_ERROR_NOT_IMPLEMENTED;
    }

    if (!g_hrt_initialized)
    {
        return CFE_PSP_ERROR;
    }

    state  = g_hrt_backend->Lock();
    status = CFE_PSP_Latency_Reset(hist);
    g_hrt_backend->Unlock(state);
    return status;
}

int32 CFE_PSP_HRT_ResetAllLatency(void)
{
    uintptr_t state;
    int32     s1;
    int32     s2;

    if (g_hrt_backend == NULL)
    {
        return CFE_PSP_ERROR_NOT_IMPLEMENTED;
    }

    if (!g_hrt_initialized)
    {
        return CFE_PSP_ERROR;
    }

    state = g_hrt_backend->Lock();
    s1    = CFE_PSP_Latency_Reset(&g_hrt_tick_latency);
    s2    = CFE_PSP_Latency_Reset(&g_hrt_callout_latency);
    g_hrt_backend->Unlock(state);

    return (s1 == CFE_PSP_SUCCESS) ? s2 : s1;
}

void CFE_PSP_HRT_TimerCallbackAt(CFE_PSP_HRT_Time_t actual_us)
{
    uintptr_t state;

    if (g_hrt_backend == NULL)
    {
        return;
    }

    state = g_hrt_backend->Lock();

    /* Per-Tick wakeup jitter: only recorded when an active callout deadline was scheduled. */
    if (g_latency_baseline != 0ULL)
    {
        uint64 tick_delta = (actual_us > g_latency_baseline) ? (actual_us - g_latency_baseline) : 0ULL;
        CFE_PSP_Latency_Record(&g_hrt_tick_latency, tick_delta);
    }

    /* Invoke all expired callouts (matching PX4 hrt_call_invoke & Zephyr per-callout latency). */
    while (g_callout_head != NULL)
    {
        CFE_PSP_HRT_Call_t   *call = g_callout_head;
        CFE_PSP_HRT_Time_t    now  = CFE_PSP_GetAbsoluteTime();
        CFE_PSP_HRT_Time_t    deadline;
        CFE_PSP_HRT_Callout_t callout;
        void                 *arg;

        if (call->deadline > now)
        {
            break;
        }

        g_callout_head = call->next;
        call->next     = NULL;

        deadline       = call->deadline;
        call->deadline = 0;

        /* Zephyr-aligned Per-Callout dispatch latency (recorded for every dequeued entry). */
        CFE_PSP_Latency_Record(&g_hrt_callout_latency, now - deadline);

        callout = call->callout;
        arg     = call->arg;

        if (g_hrt_backend->IsIsrContext)
        {
            /* ISR backend (STM32/i.MXRT/Zephyr): run callout with interrupts enabled. */
            g_hrt_backend->Unlock(state);

            if (callout != NULL)
            {
                callout(arg);
            }

            state = g_hrt_backend->Lock();
        }
        else
        {
            /* Thread backend (hrt_soft_osal): keep recursive lock held across callout
             * to prevent concurrent queue/entry corruption under multi-threaded load,
             * 100% matching PX4 POSIX drv_hrt.cpp. */
            if (callout != NULL)
            {
                callout(arg);
            }
        }

        /* Re-enter periodic callouts unless cancelled (period == 0) inside the callback. */
        if (call->period != 0)
        {
            if (call->deadline <= now)
            {
                call->deadline = deadline + call->period;
            }

            /* Remove first in case callback already re-queued the entry via CallEvery(). */
            (void)hrt_queue_remove_locked(call);
            hrt_queue_enter_locked(call);
        }
    }

    /* Schedule the next timer event. */
    hrt_reschedule_locked();

    g_hrt_backend->Unlock(state);
}

void CFE_PSP_HRT_TimerCallback(void)
{
    if (g_hrt_backend == NULL)
    {
        return;
    }

    CFE_PSP_HRT_TimerCallbackAt(CFE_PSP_GetAbsoluteTime());
}
