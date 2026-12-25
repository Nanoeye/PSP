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
 * High-resolution timer (HRT) callout scheduling public API for the
 * cFE Platform Support Package (PSP).
 *
 * Use cfe_psp_timertick_api.h (CFE_PSP_GetAbsoluteTime() and
 * CFE_PSP_GetElapsedTime()) directly for monotonic timestamps and deltas.
 * Use cfe_psp_latency_api.h for the latency histogram snapshot type.
 */

#ifndef CFE_PSP_HRT_API_H
#define CFE_PSP_HRT_API_H

/******************************************************************************
 INCLUDE FILES
 ******************************************************************************/

#include "common_types.h"
#include "cfe_psp_error.h"
#include "cfe_psp_queue_api.h"
#include "cfe_psp_latency_api.h"

#ifdef __cplusplus
extern "C" {
#endif

/******************************************************************************
 TYPE DEFINITIONS
 ******************************************************************************/

/** @brief Absolute monotonic timestamp in microseconds */
typedef uint64 CFE_PSP_HRT_Time_t;

/**
 * @brief HRT callout callback prototype
 *
 * Callouts are serialized with respect to each other under the HRT lock
 * and must not block.
 */
typedef void (*CFE_PSP_HRT_Callout_t)(void *arg);

/**
 * @brief Intrusive singly-linked HRT callout record
 *
 * Caller allocates and owns this structure; do not modify its fields
 * directly while queued.
 */
typedef struct CFE_PSP_HRT_Call
{
    CFE_PSP_SQ_Entry_t    link;     /**< Singly-linked queue node */
    CFE_PSP_HRT_Time_t    deadline; /**< Scheduled expiration time in microseconds (0 if idle) */
    CFE_PSP_HRT_Time_t    period;   /**< Repeat period in microseconds (0 if one-shot) */
    CFE_PSP_HRT_Callout_t callout;  /**< Callback function to invoke */
    void                 *arg;      /**< Argument passed to @p callout */
} CFE_PSP_HRT_Call_t;

/** @brief Pointer handle to a callout record */
typedef CFE_PSP_HRT_Call_t *CFE_PSP_HRT_CallHandle_t;

/******************************************************************************
 FUNCTION PROTOTYPES
 ******************************************************************************/

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Initialize the HRT subsystem and its internal worker queue
 *
 * Idempotent: safe to call multiple times or after module initialization.
 *
 * @return Execution status
 * @retval #CFE_PSP_SUCCESS on success
 * @retval #CFE_PSP_ERROR if histogram, mutex, or worker queue initialization fails
 */
int32 CFE_PSP_HRT_Init(void);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Store the current absolute monotonic time into @p time
 *
 * @param[out] time Destination timestamp pointer (ignored if NULL)
 */
void CFE_PSP_HRT_StoreAbsoluteTime(volatile CFE_PSP_HRT_Time_t *time);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Initialize a callout record to zero/idle state
 *
 * @param[out] entry Callout record to initialize (ignored if NULL)
 */
void CFE_PSP_HRT_CallInit(CFE_PSP_HRT_Call_t *entry);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Schedule @p callout(@p arg) after @p delay_us microseconds
 *
 * If @p callout is NULL, this can be used to implement a timeout polled
 * with CFE_PSP_HRT_Called().
 *
 * @param[in,out] entry    Caller-owned callout record
 * @param[in]     delay_us Relative delay in microseconds
 * @param[in]     callout  Callback function (may be NULL)
 * @param[in]     arg      Callback argument
 */
void CFE_PSP_HRT_CallAfter(CFE_PSP_HRT_Call_t   *entry,
                           CFE_PSP_HRT_Time_t    delay_us,
                           CFE_PSP_HRT_Callout_t callout,
                           void                 *arg);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Schedule @p callout(@p arg) at absolute timestamp @p calltime_us
 *
 * @param[in,out] entry       Caller-owned callout record
 * @param[in]     calltime_us Absolute expiration time in microseconds
 * @param[in]     callout     Callback function (may be NULL)
 * @param[in]     arg         Callback argument
 */
void CFE_PSP_HRT_CallAt(CFE_PSP_HRT_Call_t   *entry,
                        CFE_PSP_HRT_Time_t    calltime_us,
                        CFE_PSP_HRT_Callout_t callout,
                        void                 *arg);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Schedule @p callout(@p arg) after @p delay_us, then every @p interval_us
 *
 * Intervals are timed between scheduled deadlines rather than actual call
 * times, so the call rate may jitter without cumulative drift.
 *
 * @param[in,out] entry       Caller-owned callout record
 * @param[in]     delay_us    Initial delay in microseconds
 * @param[in]     interval_us Repeat interval in microseconds
 * @param[in]     callout     Callback function (may be NULL)
 * @param[in]     arg         Callback argument
 */
void CFE_PSP_HRT_CallEvery(CFE_PSP_HRT_Call_t   *entry,
                           CFE_PSP_HRT_Time_t    delay_us,
                           CFE_PSP_HRT_Time_t    interval_us,
                           CFE_PSP_HRT_Callout_t callout,
                           void                 *arg);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Delay a periodic callout from within its callback
 *
 * Reschedules @p entry to now + @p delay_us; subsequent periodic calls
 * continue from the new base time at the previously configured period.
 *
 * @param[in,out] entry    Periodic callout record being invoked
 * @param[in]     delay_us New delay from now in microseconds
 */
void CFE_PSP_HRT_CallDelay(CFE_PSP_HRT_Call_t *entry, CFE_PSP_HRT_Time_t delay_us);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Remove @p entry from the callout list and stop periodic repetition
 *
 * @param[in,out] entry Callout record to cancel (ignored if NULL)
 */
void CFE_PSP_HRT_Cancel(CFE_PSP_HRT_Call_t *entry);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Test whether @p entry has fired or was never entered
 *
 * Always returns false for active repeating callouts.
 *
 * @param[in] entry Callout record to query
 *
 * @return true if fired, never entered, NULL, or HRT is uninitialized; false otherwise
 */
bool CFE_PSP_HRT_Called(CFE_PSP_HRT_Call_t *entry);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Capture a consistent snapshot of the HRT latency histogram
 *
 * @param[out] snapshot Destination snapshot buffer
 *
 * @return Execution status
 * @retval #CFE_PSP_SUCCESS on success
 * @retval #CFE_PSP_INVALID_POINTER if @p snapshot is NULL
 * @retval #CFE_PSP_ERROR if HRT is uninitialized or snapshot capture fails
 */
int32 CFE_PSP_HRT_GetLatencySnapshot(CFE_PSP_LatencySnapshot_t *snapshot);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Reset the HRT latency histogram counters and summary statistics
 *
 * @return Execution status
 * @retval #CFE_PSP_SUCCESS on success
 * @retval #CFE_PSP_ERROR if HRT is uninitialized or reset fails
 */
int32 CFE_PSP_HRT_ResetLatency(void);

#ifdef __cplusplus
}
#endif

#endif /* CFE_PSP_HRT_API_H */
