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
 * Internal high-resolution timer (HRT) delayed work queue implementation
 * for the hrt_posix_soft PSP module.
 *
 * Uses OSAL mutex, condition variable (CLOCK_MONOTONIC), task, and clock
 * APIs along with PSP doubly-linked queue and monotonic time APIs.
 */

/******************************************************************************
 INCLUDE FILES
 ******************************************************************************/

#include <string.h>

#include "cfe_psp.h"
#include "cfe_psp_hrt_work.h"

/******************************************************************************
 LOCAL DATA
 ******************************************************************************/

/*
 * Global state data for the internal HRT delayed work queue
 */
static struct
{
    CFE_PSP_HRT_WorkQueue_t wqueue;     /**< Delayed work queue state */
    osal_id_t               lock_id;    /**< Mutex protecting wqueue */
    osal_id_t               cond_id;    /**< Condition variable for sleep/wake */
    uint32                  wakeup_seq; /**< Monotonic wakeup sequence counter */
} PSP_HrtWork_Global;

/******************************************************************************
 LOCAL FUNCTION PROTOTYPES
 ******************************************************************************/

static void   PSP_HrtWork_Signal(void);
static uint32 PSP_HrtWork_ReadWakeupSeq(void);
static void   PSP_HrtWork_WaitUs(uint32 delay_us, uint32 observed_seq);
static void   PSP_HrtWork_Process(void);
static void   PSP_HrtWork_WorkerTask(void);

/******************************************************************************
 LOCAL FUNCTIONS
 ******************************************************************************/

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Signal the internal wkr_hrt thread to re-evaluate the queue
 *
 * Increments the wakeup sequence counter and signals the condition variable
 * so that timed waits never lose a wakeup notification.
 */
static void PSP_HrtWork_Signal(void)
{
    (void)OS_CondVarLock(PSP_HrtWork_Global.cond_id);
    PSP_HrtWork_Global.wakeup_seq++;
    (void)OS_CondVarSignal(PSP_HrtWork_Global.cond_id);
    (void)OS_CondVarUnlock(PSP_HrtWork_Global.cond_id);
}

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Read the current wakeup sequence counter under the condition variable lock
 *
 * @return Current value of PSP_HrtWork_Global.wakeup_seq
 */
static uint32 PSP_HrtWork_ReadWakeupSeq(void)
{
    uint32 seq;

    (void)OS_CondVarLock(PSP_HrtWork_Global.cond_id);
    seq = PSP_HrtWork_Global.wakeup_seq;
    (void)OS_CondVarUnlock(PSP_HrtWork_Global.cond_id);

    return seq;
}

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Wait until @p delay_us microseconds elapse or a new wakeup is signaled
 *
 * Uses OS_CLOCK_MONOTONIC so single wait intervals are unaffected by wall-clock
 * adjustments.
 *
 * @param[in] delay_us     Maximum wait duration in microseconds
 * @param[in] observed_seq Sequence value captured before releasing the queue lock
 */
static void PSP_HrtWork_WaitUs(uint32 delay_us, uint32 observed_seq)
{
    OS_time_t now_mono = {0};
    OS_time_t wakeup_time;

    if (delay_us == 0U)
    {
        return;
    }

    (void)OS_GetMonotonicTime(&now_mono);
    wakeup_time = OS_TimeAdd(now_mono, OS_TimeFromTotalMicroseconds((int64)delay_us));

    (void)OS_CondVarLock(PSP_HrtWork_Global.cond_id);
    if (PSP_HrtWork_Global.wakeup_seq == observed_seq)
    {
        (void)OS_CondVarTimedWaitUntil(PSP_HrtWork_Global.cond_id, OS_CLOCK_MONOTONIC, &wakeup_time);
    }
    (void)OS_CondVarUnlock(PSP_HrtWork_Global.cond_id);
}

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Process all ready entries in the internal HRT delayed work queue
 *
 * Scans the queue under lock, invokes ready callbacks outside the lock, and
 * then waits until the earliest remaining entry is due or a wakeup arrives.
 */
static void PSP_HrtWork_Process(void)
{
    CFE_PSP_HRT_WorkQueue_t   *wqueue = &PSP_HrtWork_Global.wqueue;
    CFE_PSP_HRT_WorkEntry_t   *work;
    CFE_PSP_HRT_WorkCallback_t worker;
    void                      *arg;
    uint64                     now;
    uint64                     elapsed;
    uint32                     remaining;
    uint32                     next;
    uint32                     observed_seq;

    /* Default to sleeping for 1 second */
    next = PSP_HRT_WORK_DEFAULT_SLEEP_US;

    (void)OS_MutSemTake(PSP_HrtWork_Global.lock_id);

    work = CFE_PSP_DQ_CONTAINER_OF(CFE_PSP_DQ_Peek(&wqueue->q), CFE_PSP_HRT_WorkEntry_t, dq);

    while (work != NULL)
    {
        now     = CFE_PSP_GetAbsoluteTime();
        elapsed = (now >= work->qtime) ? (now - work->qtime) : 0ULL;

        if (elapsed >= (uint64)work->delay)
        {
            /* Remove the ready-to-execute work entry from the queue */
            CFE_PSP_DQ_Rem(&work->dq, &wqueue->q);

            /* Extract work description in case the entry is reused in callback */
            worker = work->worker;
            arg    = work->arg;

            /* Mark the work entry as no longer queued */
            work->worker = NULL;

            /* Release lock while executing the callback */
            (void)OS_MutSemGive(PSP_HrtWork_Global.lock_id);

            if (worker == NULL)
            {
                OS_printf("CFE_PSP: HRT work queue error: worker is NULL\n");
            }
            else
            {
                worker(arg);
            }

            /* Re-acquire lock and restart scanning from the head of the queue */
            (void)OS_MutSemTake(PSP_HrtWork_Global.lock_id);
            work = CFE_PSP_DQ_CONTAINER_OF(CFE_PSP_DQ_Peek(&wqueue->q), CFE_PSP_HRT_WorkEntry_t, dq);
        }
        else
        {
            /* Entry is not ready; track the earliest upcoming expiration */
            remaining = work->delay - (uint32)elapsed;
            if (remaining < next)
            {
                next = remaining;
            }

            work = CFE_PSP_DQ_CONTAINER_OF(CFE_PSP_DQ_Next(&work->dq), CFE_PSP_HRT_WorkEntry_t, dq);
        }
    }

    observed_seq = PSP_HrtWork_ReadWakeupSeq();

    (void)OS_MutSemGive(PSP_HrtWork_Global.lock_id);

    /* Sleep until the next deadline or until signaled by CFE_PSP_HRT_WorkQueue() */
    PSP_HrtWork_WaitUs(next, observed_seq);
}

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Entry point for the internal wkr_hrt OSAL worker task
 */
static void PSP_HrtWork_WorkerTask(void)
{
    for (;;)
    {
        PSP_HrtWork_Process();
    }
}

/******************************************************************************
 MODULE INTERNAL FUNCTIONS
 ******************************************************************************/

/*--------------------------------------------------------------------------------------*/
int32 CFE_PSP_HRT_WorkQueueInit(void)
{
    int32 status;

    memset(&PSP_HrtWork_Global, 0, sizeof(PSP_HrtWork_Global));
    CFE_PSP_DQ_Init(&PSP_HrtWork_Global.wqueue.q);
    PSP_HrtWork_Global.wqueue.pid = OS_OBJECT_ID_UNDEFINED;
    PSP_HrtWork_Global.lock_id    = OS_OBJECT_ID_UNDEFINED;
    PSP_HrtWork_Global.cond_id    = OS_OBJECT_ID_UNDEFINED;
    PSP_HrtWork_Global.wakeup_seq = 0U;

    status = OS_MutSemCreate(&PSP_HrtWork_Global.lock_id, "hrt_wlk", 0);
    if (status != OS_SUCCESS)
    {
        return CFE_PSP_ERROR;
    }

    status = OS_CondVarCreate(&PSP_HrtWork_Global.cond_id, "hrt_wcv", 0);
    if (status != OS_SUCCESS)
    {
        (void)OS_MutSemDelete(PSP_HrtWork_Global.lock_id);
        PSP_HrtWork_Global.lock_id = OS_OBJECT_ID_UNDEFINED;
        return CFE_PSP_ERROR;
    }

    /* Create high-priority worker task */
    status = OS_TaskCreate(&PSP_HrtWork_Global.wqueue.pid,
                           "wkr_hrt",
                           PSP_HrtWork_WorkerTask,
                           OSAL_TASK_STACK_ALLOCATE,
                           PSP_HRT_WORK_STACK_SIZE,
                           PSP_HRT_WORK_PRIORITY,
                           0);
    if (status != OS_SUCCESS)
    {
        (void)OS_CondVarDelete(PSP_HrtWork_Global.cond_id);
        (void)OS_MutSemDelete(PSP_HrtWork_Global.lock_id);
        PSP_HrtWork_Global.cond_id    = OS_OBJECT_ID_UNDEFINED;
        PSP_HrtWork_Global.lock_id    = OS_OBJECT_ID_UNDEFINED;
        PSP_HrtWork_Global.wqueue.pid = OS_OBJECT_ID_UNDEFINED;
        return CFE_PSP_ERROR;
    }

    return CFE_PSP_SUCCESS;
}

/*--------------------------------------------------------------------------------------*/
int32 CFE_PSP_HRT_WorkQueue(CFE_PSP_HRT_WorkEntry_t   *work,
                            CFE_PSP_HRT_WorkCallback_t worker,
                            void                      *arg,
                            uint32                     delay_us)
{
    CFE_PSP_HRT_WorkQueue_t *wqueue = &PSP_HrtWork_Global.wqueue;
    osal_id_t                self_task;

    if (work == NULL)
    {
        return CFE_PSP_INVALID_POINTER;
    }

    /* Initialize the work entry structure */
    work->worker = worker;
    work->arg    = arg;
    work->delay  = delay_us;

    /* Time-tag and enqueue the work entry under lock */
    (void)OS_MutSemTake(PSP_HrtWork_Global.lock_id);

    work->qtime = CFE_PSP_GetAbsoluteTime();
    CFE_PSP_DQ_AddLast(&work->dq, &wqueue->q);

    self_task = OS_TaskGetId();
    if (!OS_ObjectIdEqual(self_task, wqueue->pid))
    {
        /* Only need to wake the worker thread if called from a different task */
        PSP_HrtWork_Signal();
    }

    (void)OS_MutSemGive(PSP_HrtWork_Global.lock_id);

    return CFE_PSP_SUCCESS;
}

/*--------------------------------------------------------------------------------------*/
void CFE_PSP_HRT_WorkCancel(CFE_PSP_HRT_WorkEntry_t *work)
{
    CFE_PSP_HRT_WorkQueue_t *wqueue = &PSP_HrtWork_Global.wqueue;

    if (work == NULL)
    {
        return;
    }

    /* Remove the work entry from the queue under lock */
    (void)OS_MutSemTake(PSP_HrtWork_Global.lock_id);

    if (work->worker != NULL)
    {
        CFE_PSP_DQ_Rem(&work->dq, &wqueue->q);
        work->worker = NULL;
    }

    (void)OS_MutSemGive(PSP_HrtWork_Global.lock_id);
}
