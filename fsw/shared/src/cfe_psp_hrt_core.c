/************************************************************************
 * Shared High-Resolution Timer (HRT) Callout Queue and Dispatcher
 *
 * Manages the deadline-ordered callout list, periodic re-insertion,
 * and latency histogram counters across all PSP HRT backends.
 ************************************************************************/

#include "cfe_psp_hrt_backend.h"

#include <string.h>

static const CFE_PSP_HRT_Backend_t *g_hrt_backend = NULL;
static CFE_PSP_HRT_Call_t          *g_callout_head = NULL;
static bool                         g_hrt_initialized = false;

static const uint16 g_latency_buckets[CFE_PSP_HRT_LATENCY_BUCKETS] = {1, 2, 5, 10, 20, 50, 100, 1000};
static uint32       g_latency_counters[CFE_PSP_HRT_LATENCY_BUCKETS + 1];

static void hrt_latency_update(CFE_PSP_HRT_Time_t latency_us)
{
    uint32 index;

    for (index = 0; index < CFE_PSP_HRT_LATENCY_BUCKETS; ++index)
    {
        if (latency_us <= g_latency_buckets[index])
        {
            g_latency_counters[index]++;
            return;
        }
    }

    g_latency_counters[CFE_PSP_HRT_LATENCY_BUCKETS]++;
}

/* Must be called with backend Lock held. */
static bool hrt_queue_remove(CFE_PSP_HRT_Call_t *entry)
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

/* Must be called with backend Lock held. */
static void hrt_reschedule_locked(void)
{
    if (g_hrt_backend == NULL || g_hrt_backend->ScheduleNext == NULL)
    {
        return;
    }

    if (g_callout_head == NULL)
    {
        g_hrt_backend->ScheduleNext(0);
    }
    else
    {
        g_hrt_backend->ScheduleNext(g_callout_head->deadline);
    }
}

/* Must be called with backend Lock held. */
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
    if (entry == NULL || g_hrt_backend == NULL)
    {
        return;
    }

    uintptr_t state = g_hrt_backend->Lock();

    if (entry->deadline != 0)
    {
        (void)hrt_queue_remove(entry);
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
    if (backend == NULL || backend->GetTimeUs == NULL || backend->Lock == NULL || backend->Unlock == NULL)
    {
        return CFE_PSP_INVALID_POINTER;
    }

    g_hrt_backend = backend;
    return CFE_PSP_SUCCESS;
}

int32 CFE_PSP_HRT_Init(void)
{
    if (g_hrt_backend == NULL)
    {
        return CFE_PSP_ERROR_NOT_IMPLEMENTED;
    }

    if (g_hrt_initialized)
    {
        return CFE_PSP_SUCCESS;
    }

    g_callout_head = NULL;
    memset(g_latency_counters, 0, sizeof(g_latency_counters));

    if (g_hrt_backend->Init != NULL)
    {
        int32 status = g_hrt_backend->Init();
        if (status != CFE_PSP_SUCCESS)
        {
            return status;
        }
    }

    g_hrt_initialized = true;
    return CFE_PSP_SUCCESS;
}

CFE_PSP_HRT_Time_t CFE_PSP_HRT_GetAbsoluteTime(void)
{
    if (g_hrt_backend == NULL)
    {
        return 0;
    }

    return g_hrt_backend->GetTimeUs();
}

void CFE_PSP_HRT_StoreAbsoluteTime(volatile CFE_PSP_HRT_Time_t *time)
{
    if (time != NULL)
    {
        *time = CFE_PSP_HRT_GetAbsoluteTime();
    }
}

CFE_PSP_HRT_Time_t CFE_PSP_HRT_GetElapsedTime(const volatile CFE_PSP_HRT_Time_t *then)
{
    CFE_PSP_HRT_Time_t now = CFE_PSP_HRT_GetAbsoluteTime();
    CFE_PSP_HRT_Time_t delta;

    if (then == NULL)
    {
        return 0;
    }

    delta = *then;
    if (now >= delta)
    {
        return now - delta;
    }

    return 0;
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
    CFE_PSP_HRT_Time_t now = CFE_PSP_HRT_GetAbsoluteTime();
    hrt_call_internal(entry, now + delay_us, 0, callout, arg);
}

void CFE_PSP_HRT_CallEvery(CFE_PSP_HRT_Call_t   *entry,
                           CFE_PSP_HRT_Time_t    delay_us,
                           CFE_PSP_HRT_Time_t    interval_us,
                           CFE_PSP_HRT_Callout_t callout,
                           void                 *arg)
{
    CFE_PSP_HRT_Time_t now = CFE_PSP_HRT_GetAbsoluteTime();
    hrt_call_internal(entry, now + delay_us, interval_us, callout, arg);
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
    if (entry == NULL || g_hrt_backend == NULL)
    {
        return;
    }

    uintptr_t state = g_hrt_backend->Lock();
    entry->deadline = g_hrt_backend->GetTimeUs() + delay_us;
    g_hrt_backend->Unlock(state);
}

void CFE_PSP_HRT_Cancel(CFE_PSP_HRT_Call_t *entry)
{
    if (entry == NULL || g_hrt_backend == NULL)
    {
        return;
    }

    uintptr_t state = g_hrt_backend->Lock();
    bool      was_head = (g_callout_head == entry);

    (void)hrt_queue_remove(entry);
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
    bool called = true;

    if (entry == NULL || g_hrt_backend == NULL)
    {
        return true;
    }

    uintptr_t state = g_hrt_backend->Lock();
    called          = (entry->deadline == 0);
    g_hrt_backend->Unlock(state);

    return called;
}

void CFE_PSP_HRT_GetLatencyCounters(uint32 counts[CFE_PSP_HRT_LATENCY_BUCKETS + 1])
{
    if (counts == NULL || g_hrt_backend == NULL)
    {
        return;
    }

    uintptr_t state = g_hrt_backend->Lock();
    memcpy(counts, g_latency_counters, sizeof(g_latency_counters));
    g_hrt_backend->Unlock(state);
}

void CFE_PSP_HRT_TimerCallback(void)
{
    if (g_hrt_backend == NULL)
    {
        return;
    }

    uintptr_t state = g_hrt_backend->Lock();

    while (g_callout_head != NULL)
    {
        CFE_PSP_HRT_Call_t *call = g_callout_head;
        CFE_PSP_HRT_Time_t  now  = g_hrt_backend->GetTimeUs();

        if (call->deadline > now)
        {
            break;
        }

        CFE_PSP_HRT_Time_t    deadline = call->deadline;
        CFE_PSP_HRT_Callout_t callout  = call->callout;
        void                 *arg      = call->arg;

        g_callout_head  = call->next;
        call->next      = NULL;
        call->deadline  = 0;

        hrt_latency_update(now - deadline);

        /* Release lock while executing callout so it can reschedule/cancel safely. */
        g_hrt_backend->Unlock(state);

        if (callout != NULL)
        {
            callout(arg);
        }

        state = g_hrt_backend->Lock();

        /* Re-insert periodic callout unless cancelled inside the callback. */
        if (call->period != 0)
        {
            if (call->deadline <= now)
            {
                call->deadline = deadline + call->period;
            }

            (void)hrt_queue_remove(call);
            hrt_queue_enter_locked(call);
        }
    }

    hrt_reschedule_locked();

    g_hrt_backend->Unlock(state);
}
