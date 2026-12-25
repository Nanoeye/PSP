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
 * Internal high-resolution timer (HRT) delayed work queue declarations
 * for the hrt_posix_soft PSP module.
 *
 * This header is private to the hrt_posix_soft module and is not exposed
 * to external modules.
 */

#ifndef CFE_PSP_HRT_WORK_H
#define CFE_PSP_HRT_WORK_H

/******************************************************************************
 INCLUDE FILES
 ******************************************************************************/

#include "common_types.h"
#include "osapi.h"
#include "cfe_psp_error.h"
#include "cfe_psp_queue_api.h"
#include "cfe_psp_timertick_api.h"

#ifdef __cplusplus
extern "C" {
#endif

/******************************************************************************
 MACRO DEFINITIONS
 ******************************************************************************/

#ifndef PSP_HRT_WORK_STACK_SIZE
/** @brief Default stack size in bytes for the internal wkr_hrt task */
#define PSP_HRT_WORK_STACK_SIZE 8192U
#endif

#ifndef PSP_HRT_WORK_PRIORITY
/** @brief Default OSAL task priority for wkr_hrt (lower value = higher priority) */
#define PSP_HRT_WORK_PRIORITY 1U
#endif

#ifndef PSP_HRT_WORK_DEFAULT_SLEEP_US
/** @brief Default idle sleep duration in microseconds (matches PX4 1 second) */
#define PSP_HRT_WORK_DEFAULT_SLEEP_US 1000000U
#endif

/******************************************************************************
 TYPE DEFINITIONS
 ******************************************************************************/

/** @brief Delayed work callback prototype */
typedef void (*CFE_PSP_HRT_WorkCallback_t)(void *arg);

/**
 * @brief Intrusive doubly-linked delayed work entry
 *
 * Caller allocates and owns this structure; do not modify its fields
 * while queued. Re-queue only after the previous callback executes or
 * CFE_PSP_HRT_WorkCancel() has been called.
 */
typedef struct CFE_PSP_HRT_WorkEntry
{
    CFE_PSP_DQ_Entry_t         dq;     /**< Doubly-linked queue entry */
    CFE_PSP_HRT_WorkCallback_t worker; /**< Work callback function */
    void                      *arg;    /**< Callback argument */
    uint64                     qtime;  /**< Absolute queue timestamp in microseconds */
    uint32                     delay;  /**< Delay in microseconds until execution */
} CFE_PSP_HRT_WorkEntry_t;

/** @brief Internal state of the HRT delayed work queue */
typedef struct CFE_PSP_HRT_WorkQueue
{
    osal_id_t          pid; /**< OSAL task ID of the worker thread */
    CFE_PSP_DQ_Queue_t q;   /**< Queue of pending delayed work entries */
} CFE_PSP_HRT_WorkQueue_t;

/******************************************************************************
 FUNCTION PROTOTYPES (MODULE INTERNAL)
 ******************************************************************************/

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Initialize the internal HRT delayed work queue and spawn wkr_hrt
 *
 * @return Execution status
 * @retval #CFE_PSP_SUCCESS on success
 * @retval #CFE_PSP_ERROR if OSAL resource or task creation fails
 */
int32 CFE_PSP_HRT_WorkQueueInit(void);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Queue delayed work to be executed on the internal wkr_hrt thread
 *
 * @param[in,out] work     Work entry structure allocated by the caller
 * @param[in]     worker   Callback function to invoke when ready
 * @param[in]     arg      Argument passed to @p worker
 * @param[in]     delay_us Delay in microseconds from queueing until invocation
 *
 * @return Execution status
 * @retval #CFE_PSP_SUCCESS on success
 * @retval #CFE_PSP_INVALID_POINTER if @p work is NULL
 */
int32 CFE_PSP_HRT_WorkQueue(CFE_PSP_HRT_WorkEntry_t   *work,
                            CFE_PSP_HRT_WorkCallback_t worker,
                            void                      *arg,
                            uint32                     delay_us);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Cancel previously queued delayed work
 *
 * Removes @p work from the internal queue and clears its worker callback.
 * Safe to ignore if @p work is NULL or not currently queued.
 *
 * @param[in,out] work Previously queued work entry structure
 */
void CFE_PSP_HRT_WorkCancel(CFE_PSP_HRT_WorkEntry_t *work);

#ifdef __cplusplus
}
#endif

#endif /* CFE_PSP_HRT_WORK_H */
