/************************************************************************
 * NASA Docket No. GSC-19,200-1, and identified as "cFS Draco"
 *
 * Copyright (c) 2023 United States Government as represented by the
 * Administrator of the National Aeronautics and Space Administration.
 * All Rights Reserved.
 *
 * Licensed under the Apache License, Version 2.0 (the "License"); you may
 * not use this file except in compliance with the License. You may obtain
 * a copy of the License at http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 ************************************************************************/

/**
 * \file
 *
 * Software high-resolution timer (HRT) callout scheduler PSP module.
 *
 * Ported from PX4 drv_hrt.cpp with in-place replacement by PSP and OSAL APIs:
 * - Singly-linked callout queue via CFE_PSP_SQ_*
 * - Recursive lock via OS_MutSemCreate(..., OS_MUTSEM_OPT_RECURSIVE)
 * - Monotonic clock via CFE_PSP_GetAbsoluteTime()
 * - Single latency histogram via CFE_PSP_Latency_*
 * - Deferred tick execution via internal CFE_PSP_HRT_Work* queue (wkr_hrt)
 */

/******************************************************************************
 INCLUDE FILES
 ******************************************************************************/

#include <string.h>

#include "cfe_psp.h"
#include "cfe_psp_module.h"
#include "cfe_psp_hrt_api.h"
#include "cfe_psp_hrt_work.h"

/******************************************************************************
 MACRO DEFINITIONS
 ******************************************************************************/

/** @brief Minimum reschedule interval in microseconds (matches PX4 HRT_INTERVAL_MIN) */
#define PSP_HRT_INTERVAL_MIN 50U

/** @brief Maximum reschedule interval in microseconds (matches PX4 HRT_INTERVAL_MAX) */
#define PSP_HRT_INTERVAL_MAX 50000000U

CFE_PSP_MODULE_DECLARE_SIMPLE(hrt_posix_soft);

/******************************************************************************
 LOCAL DATA
 ******************************************************************************/

/*
 * Global state data for the hrt_posix_soft module
 */
static struct
{
    CFE_PSP_SQ_Queue_t      callout_queue;    /**< Deadline-ordered queue of callout entries */
    CFE_PSP_HRT_Time_t      latency_baseline; /**< Last scheduled compare deadline (us) */
    CFE_PSP_HRT_Time_t      latency_actual;   /**< Timestamp captured in timer handler (us) */
    CFE_PSP_LatencyHist_t   latency;          /**< Single latency histogram instance */
    osal_id_t               lock_id;          /**< Recursive OSAL mutex protecting HRT state */
    CFE_PSP_HRT_WorkEntry_t hrt_work;         /**< Internal delayed work entry for tick dispatch */
    bool                    initialized;      /**< Module initialization flag */
} PSP_Hrt_Global;

/******************************************************************************
 LOCAL FUNCTION PROTOTYPES
 ******************************************************************************/

static void PSP_Hrt_Lock(void);
static void PSP_Hrt_Unlock(void);
static void PSP_Hrt_LatencyUpdate(void);
static void PSP_Hrt_CallReschedule(void);
static void PSP_Hrt_CallInvoke(void);
static void PSP_Hrt_CallEnter(CFE_PSP_HRT_Call_t *entry);
static void PSP_Hrt_TimIsr(void *arg);
static void PSP_Hrt_CallInternal(CFE_PSP_HRT_Call_t   *entry,
                                 CFE_PSP_HRT_Time_t    deadline,
                                 CFE_PSP_HRT_Time_t    interval,
                                 CFE_PSP_HRT_Callout_t callout,
                                 void                 *arg);

/******************************************************************************
 LOCAL FUNCTIONS
 ******************************************************************************/

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Acquire the recursive HRT mutex
 */
static void PSP_Hrt_Lock(void)
{
    (void)OS_MutSemTake(PSP_Hrt_Global.lock_id);
}

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Release the recursive HRT mutex
 */
static void PSP_Hrt_Unlock(void)
{
    (void)OS_MutSemGive(PSP_Hrt_Global.lock_id);
}

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Record the delta between actual handler entry time and baseline deadline
 */
static void PSP_Hrt_LatencyUpdate(void)
{
    uint64 delta = (PSP_Hrt_Global.latency_actual >= PSP_Hrt_Global.latency_baseline)
                       ? (PSP_Hrt_Global.latency_actual - PSP_Hrt_Global.latency_baseline)
                       : 0ULL;

    CFE_PSP_Latency_Record(&PSP_Hrt_Global.latency, delta);
}

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Insert @p entry into the deadline-ordered callout queue
 *
 * Caller must hold the HRT lock.
 *
 * @param[in,out] entry Callout record to insert
 */
static void PSP_Hrt_CallEnter(CFE_PSP_HRT_Call_t *entry)
{
    CFE_PSP_HRT_Call_t *call;
    CFE_PSP_HRT_Call_t *next;

    call = CFE_PSP_SQ_CONTAINER_OF(CFE_PSP_SQ_Peek(&PSP_Hrt_Global.callout_queue),
                                   CFE_PSP_HRT_Call_t,
                                   link);

    if ((call == NULL) || (entry->deadline < call->deadline))
    {
        CFE_PSP_SQ_AddFirst(&entry->link, &PSP_Hrt_Global.callout_queue);
        /* Changed the next deadline; reschedule the timer event */
        PSP_Hrt_CallReschedule();
    }
    else
    {
        do
        {
            next = CFE_PSP_SQ_CONTAINER_OF(CFE_PSP_SQ_Next(&call->link),
                                           CFE_PSP_HRT_Call_t,
                                           link);

            if ((next == NULL) || (entry->deadline < next->deadline))
            {
                CFE_PSP_SQ_AddAfter(&call->link, &entry->link, &PSP_Hrt_Global.callout_queue);
                break;
            }
        } while ((call = next) != NULL);
    }
}

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Simulated timer interrupt handler
 *
 * Holds the recursive HRT lock for the entire tick so latency tracking,
 * callback invocation, and rescheduling remain serialized while allowing
 * same-thread re-entry from callouts.
 *
 * @param[in] arg Unused callback argument
 */
static void PSP_Hrt_TimIsr(void *arg)
{
    (void)arg;

    PSP_Hrt_Lock();

    /* Grab the timer for latency tracking purposes */
    PSP_Hrt_Global.latency_actual = CFE_PSP_GetAbsoluteTime();

    /* Do latency calculations */
    PSP_Hrt_LatencyUpdate();

    /* Run any callouts that have met their deadline */
    PSP_Hrt_CallInvoke();

    /* Schedule the next interrupt */
    PSP_Hrt_CallReschedule();

    PSP_Hrt_Unlock();
}

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Reschedule the next timer tick on the internal HRT delayed work queue
 *
 * Caller must hold the HRT lock.
 */
static void PSP_Hrt_CallReschedule(void)
{
    CFE_PSP_HRT_Time_t  now      = CFE_PSP_GetAbsoluteTime();
    CFE_PSP_HRT_Time_t  delay    = PSP_HRT_INTERVAL_MAX;
    CFE_PSP_HRT_Call_t *next     = CFE_PSP_SQ_CONTAINER_OF(CFE_PSP_SQ_Peek(&PSP_Hrt_Global.callout_queue),
                                                           CFE_PSP_HRT_Call_t,
                                                           link);
    CFE_PSP_HRT_Time_t  deadline = now + PSP_HRT_INTERVAL_MAX;

    if (next != NULL)
    {
        if (next->deadline <= (now + PSP_HRT_INTERVAL_MIN))
        {
            /* Set a minimal deadline so we call ASAP */
            delay = PSP_HRT_INTERVAL_MIN;
        }
        else if (next->deadline < deadline)
        {
            delay = next->deadline - now;
        }
    }

    /* Set the new compare value and remember it for latency tracking */
    PSP_Hrt_Global.latency_baseline = now + delay;

    /* Remove any existing expiry and update with the new expiry */
    CFE_PSP_HRT_WorkCancel(&PSP_Hrt_Global.hrt_work);
    (void)CFE_PSP_HRT_WorkQueue(&PSP_Hrt_Global.hrt_work, PSP_Hrt_TimIsr, NULL, (uint32)delay);
}

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Queue or reschedule a callout entry under the HRT lock
 *
 * @param[in,out] entry    Caller-owned callout record
 * @param[in]     deadline Absolute expiration timestamp in microseconds
 * @param[in]     interval Repeat period in microseconds (0 for one-shot)
 * @param[in]     callout  Callback function (may be NULL)
 * @param[in]     arg      Callback argument
 */
static void PSP_Hrt_CallInternal(CFE_PSP_HRT_Call_t   *entry,
                                 CFE_PSP_HRT_Time_t    deadline,
                                 CFE_PSP_HRT_Time_t    interval,
                                 CFE_PSP_HRT_Callout_t callout,
                                 void                 *arg)
{
    if (entry == NULL)
    {
        return;
    }

    if (!PSP_Hrt_Global.initialized)
    {
        if (CFE_PSP_HRT_Init() != CFE_PSP_SUCCESS)
        {
            return;
        }
    }

    PSP_Hrt_Lock();

    /* Remove the entry if it is currently queued */
    if (entry->deadline != 0ULL)
    {
        CFE_PSP_SQ_Rem(&entry->link, &PSP_Hrt_Global.callout_queue);
    }

    entry->deadline = deadline;
    entry->period   = interval;
    entry->callout  = callout;
    entry->arg      = arg;

    PSP_Hrt_CallEnter(entry);

    PSP_Hrt_Unlock();
}

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Invoke all expired callouts in deadline order
 *
 * Keeps the recursive HRT lock held across callbacks to match PX4 POSIX
 * drv_hrt.cpp semantics and prevent concurrent queue corruption.
 */
static void PSP_Hrt_CallInvoke(void)
{
    CFE_PSP_HRT_Call_t   *call;
    CFE_PSP_HRT_Time_t    deadline;
    CFE_PSP_HRT_Time_t    now;
    CFE_PSP_HRT_Callout_t callout;
    void                 *arg;

    PSP_Hrt_Lock();

    for (;;)
    {
        now = CFE_PSP_GetAbsoluteTime();

        call = CFE_PSP_SQ_CONTAINER_OF(CFE_PSP_SQ_Peek(&PSP_Hrt_Global.callout_queue),
                                       CFE_PSP_HRT_Call_t,
                                       link);
        if ((call == NULL) || (call->deadline > now))
        {
            break;
        }

        CFE_PSP_SQ_Rem(&call->link, &PSP_Hrt_Global.callout_queue);

        /* Save intended deadline for periodic calls and mark call occurred */
        deadline       = call->deadline;
        call->deadline = 0ULL;

        /* Invoke the callout (if present) while holding the recursive lock */
        callout = call->callout;
        arg     = call->arg;

        if (callout != NULL)
        {
            callout(arg);
        }

        /* Re-enter periodic callouts unless cancelled inside the callback */
        if (call->period != 0ULL)
        {
            if (call->deadline <= now)
            {
                call->deadline = deadline + call->period;
            }

            PSP_Hrt_CallEnter(call);
        }
    }

    PSP_Hrt_Unlock();
}

/******************************************************************************
 PUBLIC FUNCTIONS
 ******************************************************************************/

/*--------------------------------------------------------------------------------------*/
int32 CFE_PSP_HRT_Init(void)
{
    int32 status;

    if (PSP_Hrt_Global.initialized)
    {
        return CFE_PSP_SUCCESS;
    }

    CFE_PSP_SQ_Init(&PSP_Hrt_Global.callout_queue);
    PSP_Hrt_Global.latency_baseline = 0ULL;
    PSP_Hrt_Global.latency_actual   = 0ULL;
    PSP_Hrt_Global.lock_id          = OS_OBJECT_ID_UNDEFINED;
    memset(&PSP_Hrt_Global.hrt_work, 0, sizeof(PSP_Hrt_Global.hrt_work));

    status = CFE_PSP_Latency_InitDefault(&PSP_Hrt_Global.latency);
    if (status != CFE_PSP_SUCCESS)
    {
        return status;
    }

    status = OS_MutSemCreate(&PSP_Hrt_Global.lock_id, "hrt_mtx", OS_MUTSEM_OPT_RECURSIVE);
    if (status != OS_SUCCESS)
    {
        return CFE_PSP_ERROR;
    }

    status = CFE_PSP_HRT_WorkQueueInit();
    if (status != CFE_PSP_SUCCESS)
    {
        (void)OS_MutSemDelete(PSP_Hrt_Global.lock_id);
        PSP_Hrt_Global.lock_id = OS_OBJECT_ID_UNDEFINED;
        return status;
    }

    PSP_Hrt_Global.initialized = true;
    return CFE_PSP_SUCCESS;
}

/*--------------------------------------------------------------------------------------*/
void CFE_PSP_HRT_StoreAbsoluteTime(volatile CFE_PSP_HRT_Time_t *time)
{
    if (time != NULL)
    {
        *time = CFE_PSP_GetAbsoluteTime();
    }
}

/*--------------------------------------------------------------------------------------*/
void CFE_PSP_HRT_CallInit(CFE_PSP_HRT_Call_t *entry)
{
    if (entry != NULL)
    {
        memset(entry, 0, sizeof(*entry));
    }
}

/*--------------------------------------------------------------------------------------*/
void CFE_PSP_HRT_CallAfter(CFE_PSP_HRT_Call_t   *entry,
                           CFE_PSP_HRT_Time_t    delay_us,
                           CFE_PSP_HRT_Callout_t callout,
                           void                 *arg)
{
    PSP_Hrt_CallInternal(entry, CFE_PSP_GetAbsoluteTime() + delay_us, 0ULL, callout, arg);
}

/*--------------------------------------------------------------------------------------*/
void CFE_PSP_HRT_CallAt(CFE_PSP_HRT_Call_t   *entry,
                        CFE_PSP_HRT_Time_t    calltime_us,
                        CFE_PSP_HRT_Callout_t callout,
                        void                 *arg)
{
    PSP_Hrt_CallInternal(entry, calltime_us, 0ULL, callout, arg);
}

/*--------------------------------------------------------------------------------------*/
void CFE_PSP_HRT_CallEvery(CFE_PSP_HRT_Call_t   *entry,
                           CFE_PSP_HRT_Time_t    delay_us,
                           CFE_PSP_HRT_Time_t    interval_us,
                           CFE_PSP_HRT_Callout_t callout,
                           void                 *arg)
{
    PSP_Hrt_CallInternal(entry, CFE_PSP_GetAbsoluteTime() + delay_us, interval_us, callout, arg);
}

/*--------------------------------------------------------------------------------------*/
void CFE_PSP_HRT_CallDelay(CFE_PSP_HRT_Call_t *entry, CFE_PSP_HRT_Time_t delay_us)
{
    if (entry != NULL)
    {
        entry->deadline = CFE_PSP_GetAbsoluteTime() + delay_us;
    }
}

/*--------------------------------------------------------------------------------------*/
void CFE_PSP_HRT_Cancel(CFE_PSP_HRT_Call_t *entry)
{
    if ((entry == NULL) || (!PSP_Hrt_Global.initialized))
    {
        return;
    }

    PSP_Hrt_Lock();
    CFE_PSP_SQ_Rem(&entry->link, &PSP_Hrt_Global.callout_queue);
    entry->deadline = 0ULL;

    /* Prevent a periodic call being cancelled inside its callback from re-entering */
    entry->period = 0ULL;
    PSP_Hrt_Unlock();
}

/*--------------------------------------------------------------------------------------*/
bool CFE_PSP_HRT_Called(CFE_PSP_HRT_Call_t *entry)
{
    bool result;

    if ((entry == NULL) || (!PSP_Hrt_Global.initialized))
    {
        return true;
    }

    PSP_Hrt_Lock();
    result = (entry->deadline == 0ULL);
    PSP_Hrt_Unlock();

    return result;
}

/*--------------------------------------------------------------------------------------*/
int32 CFE_PSP_HRT_GetLatencySnapshot(CFE_PSP_LatencySnapshot_t *snapshot)
{
    int32 status;

    if (snapshot == NULL)
    {
        return CFE_PSP_INVALID_POINTER;
    }

    if (!PSP_Hrt_Global.initialized)
    {
        return CFE_PSP_ERROR;
    }

    PSP_Hrt_Lock();
    status = CFE_PSP_Latency_GetSnapshot(&PSP_Hrt_Global.latency, snapshot);
    PSP_Hrt_Unlock();

    return status;
}

/*--------------------------------------------------------------------------------------*/
int32 CFE_PSP_HRT_ResetLatency(void)
{
    int32 status;

    if (!PSP_Hrt_Global.initialized)
    {
        return CFE_PSP_ERROR;
    }

    PSP_Hrt_Lock();
    status = CFE_PSP_Latency_Reset(&PSP_Hrt_Global.latency);
    PSP_Hrt_Unlock();

    return status;
}

/*--------------------------------------------------------------------------------------*/
void hrt_posix_soft_Init(uint32 PspModuleId)
{
    int32 status;

    (void)PspModuleId;

    memset(&PSP_Hrt_Global, 0, sizeof(PSP_Hrt_Global));
    PSP_Hrt_Global.lock_id = OS_OBJECT_ID_UNDEFINED;

    status = CFE_PSP_HRT_Init();
    if (status != CFE_PSP_SUCCESS)
    {
        OS_printf("CFE_PSP: Failed to initialize hrt_posix_soft module, status = %d\n", (int)status);
    }
}
