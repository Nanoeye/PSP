/************************************************************************
 * Lockstep High-Resolution Timer (HRT) PSP Module
 * (OSAL-isolated, virtual-time-driven PSP_HRT_* implementation)
 ************************************************************************/

/*
**  Purpose:  Implements psp_hrt_api.h driven exclusively by PSP_SimTime_*.
**            When virtual simulation time is paused, no business callouts
**            fire regardless of elapsed host wall-clock time.
*/

/******************************************************************************
 Include Files
 ******************************************************************************/

#include "psp.h"
#include "psp_module.h"
#include "psp_hrt_api.h"
#include "psp_simtime_api.h"

#include <string.h>

/******************************************************************************
 Module Declaration
 ******************************************************************************/

PSP_MODULE_DECLARE_SIMPLE(hrt_lockstep);

/******************************************************************************
 Internal Data
 ******************************************************************************/

static struct
{
    PSP_HRT_Call_t   *callout_head;
    osal_id_t         lock_id;
    PSP_LatencyHist_t callout_latency;
    bool              initialized;
} g_hrt_lockstep;

/******************************************************************************
 INTERNAL FUNCTION DEFINITIONS
 ******************************************************************************/

/*--------------------------------------------------------------------------------------*/
/*
 * Local helper: convert intrusive PSP_SQ_Entry_t pointer back to PSP_HRT_Call_t.
 */
static PSP_HRT_Call_t *hrt_ls_entry_next(const PSP_HRT_Call_t *entry)
{
    return (entry->link.flink != NULL) ? PSP_SQ_CONTAINER_OF(entry->link.flink, PSP_HRT_Call_t, link) : NULL;
}

/*--------------------------------------------------------------------------------------*/
/*
 * Local helper: remove @p entry from the deadline-ordered list (caller holds lock).
 */
static bool hrt_ls_remove_locked(PSP_HRT_Call_t *entry)
{
    PSP_HRT_Call_t *prev = NULL;
    PSP_HRT_Call_t *curr = g_hrt_lockstep.callout_head;

    while (curr != NULL)
    {
        if (curr == entry)
        {
            if (prev == NULL)
            {
                g_hrt_lockstep.callout_head = hrt_ls_entry_next(curr);
            }
            else
            {
                prev->link.flink = curr->link.flink;
            }

            curr->link.flink = NULL;
            return true;
        }

        prev = curr;
        curr = hrt_ls_entry_next(curr);
    }

    return false;
}

/*--------------------------------------------------------------------------------------*/
/*
 * Local helper: insert @p entry in ascending deadline order (caller holds lock).
 */
static void hrt_ls_insert_locked(PSP_HRT_Call_t *entry)
{
    PSP_HRT_Call_t *curr;

    if (g_hrt_lockstep.callout_head == NULL || entry->deadline < g_hrt_lockstep.callout_head->deadline)
    {
        entry->link.flink           = (g_hrt_lockstep.callout_head != NULL) ? &g_hrt_lockstep.callout_head->link : NULL;
        g_hrt_lockstep.callout_head = entry;
        return;
    }

    curr = g_hrt_lockstep.callout_head;
    while (curr->link.flink != NULL)
    {
        PSP_HRT_Call_t *next = hrt_ls_entry_next(curr);
        if (entry->deadline < next->deadline)
        {
            break;
        }
        curr = next;
    }

    entry->link.flink = curr->link.flink;
    curr->link.flink  = &entry->link;
}

/*--------------------------------------------------------------------------------------*/
/*
 * Local helper: dispatch all callouts with deadline <= @p now.
 */
static void hrt_ls_dispatch(PSP_HRT_Time_t now)
{
    if (!g_hrt_lockstep.initialized)
    {
        return;
    }

    (void)OS_MutSemTake(g_hrt_lockstep.lock_id);

    while (g_hrt_lockstep.callout_head != NULL)
    {
        PSP_HRT_Call_t   *call = g_hrt_lockstep.callout_head;
        PSP_HRT_Time_t    deadline;
        PSP_HRT_Callout_t callout;
        void             *arg;

        if (call->deadline > now)
        {
            break;
        }

        g_hrt_lockstep.callout_head = hrt_ls_entry_next(call);
        call->link.flink            = NULL;

        deadline       = call->deadline;
        call->deadline = 0ULL;

        PSP_Latency_Record(&g_hrt_lockstep.callout_latency, now - deadline);

        callout = call->callout;
        arg     = call->arg;

        (void)OS_MutSemGive(g_hrt_lockstep.lock_id);

        if (callout != NULL)
        {
            callout(arg);
        }

        (void)OS_MutSemTake(g_hrt_lockstep.lock_id);

        /* Re-enter periodic callouts unless cancelled (period == 0) inside callback. */
        if (call->period != 0ULL)
        {
            if (call->deadline <= now)
            {
                call->deadline = deadline + call->period;
            }
            (void)hrt_ls_remove_locked(call);
            hrt_ls_insert_locked(call);
        }
    }

    (void)OS_MutSemGive(g_hrt_lockstep.lock_id);
}

/*--------------------------------------------------------------------------------------*/
/*
 * Local helper: PSP_SimTime_AdvanceTo() callback.
 */
static void hrt_ls_on_time_advance(uint64 time_us)
{
    hrt_ls_dispatch(time_us);
}

/*--------------------------------------------------------------------------------------*/
/*
 * Local helper: common scheduling path for CallAfter / CallAt / CallEvery.
 */
static void hrt_ls_schedule(PSP_HRT_Call_t   *entry,
                            PSP_HRT_Time_t    deadline,
                            PSP_HRT_Time_t    interval,
                            PSP_HRT_Callout_t callout,
                            void             *arg)
{
    PSP_HRT_Time_t now;

    if (entry == NULL)
    {
        return;
    }

    if (!g_hrt_lockstep.initialized)
    {
        if (PSP_HRT_Init() != PSP_SUCCESS)
        {
            return;
        }
    }

    (void)OS_MutSemTake(g_hrt_lockstep.lock_id);

    if (entry->deadline != 0ULL)
    {
        (void)hrt_ls_remove_locked(entry);
    }

    entry->deadline = deadline;
    entry->period   = interval;
    entry->callout  = callout;
    entry->arg      = arg;

    hrt_ls_insert_locked(entry);

    (void)OS_MutSemGive(g_hrt_lockstep.lock_id);

    /* If already expired in current virtual time, dispatch immediately. */
    now = PSP_SimTime_Get();
    if (deadline <= now)
    {
        hrt_ls_dispatch(now);
    }
}

/******************************************************************************
 EXTERNAL FUNCTION DEFINITIONS
 ******************************************************************************/

/*--------------------------------------------------------------------------------------*/
/*
 * Implemented per public API
 */
int32 PSP_HRT_Init(void)
{
    int32 status;

    if (g_hrt_lockstep.initialized)
    {
        return PSP_SUCCESS;
    }

    g_hrt_lockstep.callout_head = NULL;

    status = PSP_Latency_InitDefault(&g_hrt_lockstep.callout_latency);
    if (status != PSP_SUCCESS)
    {
        return status;
    }

    status = OS_MutSemCreate(&g_hrt_lockstep.lock_id, "hrt_lsm", OS_MUTSEM_OPT_NON_RECURSIVE);
    if (status != OS_SUCCESS)
    {
        g_hrt_lockstep.lock_id = OS_OBJECT_ID_UNDEFINED;
        return PSP_ERROR;
    }

    g_hrt_lockstep.initialized = true;
    (void)PSP_SimTime_RegisterNotify(hrt_ls_on_time_advance);

    return PSP_SUCCESS;
}

/*--------------------------------------------------------------------------------------*/
/*
 * Local module teardown helper (symmetry with hrt_posix_soft).
 */
int32 PSP_HRT_Deinit(void)
{
    if (!g_hrt_lockstep.initialized)
    {
        return PSP_SUCCESS;
    }

    (void)PSP_SimTime_RegisterNotify(NULL);

    (void)OS_MutSemTake(g_hrt_lockstep.lock_id);
    g_hrt_lockstep.callout_head = NULL;
    (void)OS_MutSemGive(g_hrt_lockstep.lock_id);

    (void)OS_MutSemDelete(g_hrt_lockstep.lock_id);
    g_hrt_lockstep.lock_id     = OS_OBJECT_ID_UNDEFINED;
    g_hrt_lockstep.initialized = false;

    return PSP_SUCCESS;
}

/*--------------------------------------------------------------------------------------*/
/*
 * Implemented per public API
 */
void PSP_HRT_StoreAbsoluteTime(volatile PSP_HRT_Time_t *time)
{
    if (time != NULL)
    {
        *time = PSP_SimTime_Get();
    }
}

/*--------------------------------------------------------------------------------------*/
/*
 * Implemented per public API
 */
void PSP_HRT_CallInit(PSP_HRT_Call_t *entry)
{
    if (entry != NULL)
    {
        memset(entry, 0, sizeof(*entry));
    }
}

/*--------------------------------------------------------------------------------------*/
/*
 * Implemented per public API
 */
void PSP_HRT_CallAfter(PSP_HRT_Call_t   *entry,
                       PSP_HRT_Time_t    delay_us,
                       PSP_HRT_Callout_t callout,
                       void             *arg)
{
    hrt_ls_schedule(entry, PSP_SimTime_Get() + delay_us, 0ULL, callout, arg);
}

/*--------------------------------------------------------------------------------------*/
/*
 * Implemented per public API
 */
void PSP_HRT_CallEvery(PSP_HRT_Call_t   *entry,
                       PSP_HRT_Time_t    delay_us,
                       PSP_HRT_Time_t    interval_us,
                       PSP_HRT_Callout_t callout,
                       void             *arg)
{
    hrt_ls_schedule(entry, PSP_SimTime_Get() + delay_us, interval_us, callout, arg);
}

/*--------------------------------------------------------------------------------------*/
/*
 * Implemented per public API
 */
void PSP_HRT_CallAt(PSP_HRT_Call_t   *entry,
                    PSP_HRT_Time_t    calltime_us,
                    PSP_HRT_Callout_t callout,
                    void             *arg)
{
    hrt_ls_schedule(entry, calltime_us, 0ULL, callout, arg);
}

/*--------------------------------------------------------------------------------------*/
/*
 * Implemented per public API
 */
void PSP_HRT_CallDelay(PSP_HRT_Call_t *entry, PSP_HRT_Time_t delay_us)
{
    if (entry == NULL || !g_hrt_lockstep.initialized)
    {
        return;
    }

    (void)OS_MutSemTake(g_hrt_lockstep.lock_id);
    entry->deadline = PSP_SimTime_Get() + delay_us;
    (void)OS_MutSemGive(g_hrt_lockstep.lock_id);
}

/*--------------------------------------------------------------------------------------*/
/*
 * Implemented per public API
 */
void PSP_HRT_Cancel(PSP_HRT_Call_t *entry)
{
    if (entry == NULL || !g_hrt_lockstep.initialized)
    {
        return;
    }

    (void)OS_MutSemTake(g_hrt_lockstep.lock_id);
    (void)hrt_ls_remove_locked(entry);
    entry->deadline = 0ULL;
    entry->period   = 0ULL;
    (void)OS_MutSemGive(g_hrt_lockstep.lock_id);
}

/*--------------------------------------------------------------------------------------*/
/*
 * Implemented per public API
 */
bool PSP_HRT_Called(PSP_HRT_Call_t *entry)
{
    bool called;

    if (entry == NULL || !g_hrt_lockstep.initialized)
    {
        return true;
    }

    (void)OS_MutSemTake(g_hrt_lockstep.lock_id);
    called = (entry->deadline == 0ULL);
    (void)OS_MutSemGive(g_hrt_lockstep.lock_id);

    return called;
}

/*--------------------------------------------------------------------------------------*/
/*
 * Implemented per public API
 */
int32 PSP_HRT_GetLatencySnapshot(PSP_LatencySnapshot_t *snapshot)
{
    int32 status;

    if (snapshot == NULL)
    {
        return PSP_INVALID_POINTER;
    }

    if (!g_hrt_lockstep.initialized)
    {
        return PSP_ERROR;
    }

    (void)OS_MutSemTake(g_hrt_lockstep.lock_id);
    status = PSP_Latency_GetSnapshot(&g_hrt_lockstep.callout_latency, snapshot);
    (void)OS_MutSemGive(g_hrt_lockstep.lock_id);

    return status;
}

/*--------------------------------------------------------------------------------------*/
/*
 * Implemented per public API
 */
int32 PSP_HRT_ResetLatency(void)
{
    int32 status;

    if (!g_hrt_lockstep.initialized)
    {
        return PSP_ERROR;
    }

    (void)OS_MutSemTake(g_hrt_lockstep.lock_id);
    status = PSP_Latency_Reset(&g_hrt_lockstep.callout_latency);
    (void)OS_MutSemGive(g_hrt_lockstep.lock_id);

    return status;
}

/*--------------------------------------------------------------------------------------*/
/*
 * PSP module entry point
 */
void hrt_lockstep_Init(uint32 PspModuleId)
{
    (void)PspModuleId;
    memset(&g_hrt_lockstep, 0, sizeof(g_hrt_lockstep));
    g_hrt_lockstep.lock_id = OS_OBJECT_ID_UNDEFINED;
}
