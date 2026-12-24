/************************************************************************
 * Stub implementations for functions and symbols defined in cfe_psp_hrt_api.h
 ************************************************************************/

#include "cfe_psp_hrt_api.h"
#include "utgenstub.h"

const uint16 CFE_PSP_HRT_LatencyBucketCount                         = CFE_PSP_HRT_LATENCY_BUCKETS;
const uint16 CFE_PSP_HRT_LatencyBuckets[CFE_PSP_HRT_LATENCY_BUCKETS] = {1, 2, 5, 10, 20, 50, 100, 1000};
uint32       CFE_PSP_HRT_LatencyCounters[CFE_PSP_HRT_LATENCY_BUCKETS + 1];

void UT_DefaultHandler_CFE_PSP_HRT_Init(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_CFE_PSP_HRT_Deinit(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_CFE_PSP_HRT_Called(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_CFE_PSP_HRT_WorkQueueInit(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_CFE_PSP_HRT_WorkQueue(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_CFE_PSP_HRT_GetLatency(void *, UT_EntryKey_t, const UT_StubContext_t *);

int32 CFE_PSP_HRT_Init(void)
{
    UT_GenStub_SetupReturnBuffer(CFE_PSP_HRT_Init, int32);
    UT_GenStub_Execute(CFE_PSP_HRT_Init, Basic, UT_DefaultHandler_CFE_PSP_HRT_Init);
    return UT_GenStub_GetReturnValue(CFE_PSP_HRT_Init, int32);
}

int32 CFE_PSP_HRT_Deinit(void)
{
    UT_GenStub_SetupReturnBuffer(CFE_PSP_HRT_Deinit, int32);
    UT_GenStub_Execute(CFE_PSP_HRT_Deinit, Basic, UT_DefaultHandler_CFE_PSP_HRT_Deinit);
    return UT_GenStub_GetReturnValue(CFE_PSP_HRT_Deinit, int32);
}

void CFE_PSP_HRT_StoreAbsoluteTime(volatile CFE_PSP_HRT_Time_t *time)
{
    UT_GenStub_AddParam(CFE_PSP_HRT_StoreAbsoluteTime, volatile CFE_PSP_HRT_Time_t *, time);
    UT_GenStub_Execute(CFE_PSP_HRT_StoreAbsoluteTime, Basic, NULL);
}

void CFE_PSP_HRT_CallInit(CFE_PSP_HRT_Call_t *entry)
{
    UT_GenStub_AddParam(CFE_PSP_HRT_CallInit, CFE_PSP_HRT_Call_t *, entry);
    UT_GenStub_Execute(CFE_PSP_HRT_CallInit, Basic, NULL);
}

void CFE_PSP_HRT_CallAfter(CFE_PSP_HRT_Call_t   *entry,
                           CFE_PSP_HRT_Time_t    delay_us,
                           CFE_PSP_HRT_Callout_t callout,
                           void                 *arg)
{
    UT_GenStub_AddParam(CFE_PSP_HRT_CallAfter, CFE_PSP_HRT_Call_t *, entry);
    UT_GenStub_AddParam(CFE_PSP_HRT_CallAfter, CFE_PSP_HRT_Time_t, delay_us);
    UT_GenStub_AddParam(CFE_PSP_HRT_CallAfter, CFE_PSP_HRT_Callout_t, callout);
    UT_GenStub_AddParam(CFE_PSP_HRT_CallAfter, void *, arg);
    UT_GenStub_Execute(CFE_PSP_HRT_CallAfter, Basic, NULL);
}

void CFE_PSP_HRT_CallEvery(CFE_PSP_HRT_Call_t   *entry,
                           CFE_PSP_HRT_Time_t    delay_us,
                           CFE_PSP_HRT_Time_t    interval_us,
                           CFE_PSP_HRT_Callout_t callout,
                           void                 *arg)
{
    UT_GenStub_AddParam(CFE_PSP_HRT_CallEvery, CFE_PSP_HRT_Call_t *, entry);
    UT_GenStub_AddParam(CFE_PSP_HRT_CallEvery, CFE_PSP_HRT_Time_t, delay_us);
    UT_GenStub_AddParam(CFE_PSP_HRT_CallEvery, CFE_PSP_HRT_Time_t, interval_us);
    UT_GenStub_AddParam(CFE_PSP_HRT_CallEvery, CFE_PSP_HRT_Callout_t, callout);
    UT_GenStub_AddParam(CFE_PSP_HRT_CallEvery, void *, arg);
    UT_GenStub_Execute(CFE_PSP_HRT_CallEvery, Basic, NULL);
}

void CFE_PSP_HRT_CallAt(CFE_PSP_HRT_Call_t   *entry,
                        CFE_PSP_HRT_Time_t    calltime_us,
                        CFE_PSP_HRT_Callout_t callout,
                        void                 *arg)
{
    UT_GenStub_AddParam(CFE_PSP_HRT_CallAt, CFE_PSP_HRT_Call_t *, entry);
    UT_GenStub_AddParam(CFE_PSP_HRT_CallAt, CFE_PSP_HRT_Time_t, calltime_us);
    UT_GenStub_AddParam(CFE_PSP_HRT_CallAt, CFE_PSP_HRT_Callout_t, callout);
    UT_GenStub_AddParam(CFE_PSP_HRT_CallAt, void *, arg);
    UT_GenStub_Execute(CFE_PSP_HRT_CallAt, Basic, NULL);
}

void CFE_PSP_HRT_CallDelay(CFE_PSP_HRT_Call_t *entry, CFE_PSP_HRT_Time_t delay_us)
{
    UT_GenStub_AddParam(CFE_PSP_HRT_CallDelay, CFE_PSP_HRT_Call_t *, entry);
    UT_GenStub_AddParam(CFE_PSP_HRT_CallDelay, CFE_PSP_HRT_Time_t, delay_us);
    UT_GenStub_Execute(CFE_PSP_HRT_CallDelay, Basic, NULL);
}

void CFE_PSP_HRT_Cancel(CFE_PSP_HRT_Call_t *entry)
{
    UT_GenStub_AddParam(CFE_PSP_HRT_Cancel, CFE_PSP_HRT_Call_t *, entry);
    UT_GenStub_Execute(CFE_PSP_HRT_Cancel, Basic, NULL);
}

bool CFE_PSP_HRT_Called(CFE_PSP_HRT_Call_t *entry)
{
    UT_GenStub_SetupReturnBuffer(CFE_PSP_HRT_Called, bool);
    UT_GenStub_AddParam(CFE_PSP_HRT_Called, CFE_PSP_HRT_Call_t *, entry);
    UT_GenStub_Execute(CFE_PSP_HRT_Called, Basic, UT_DefaultHandler_CFE_PSP_HRT_Called);
    return UT_GenStub_GetReturnValue(CFE_PSP_HRT_Called, bool);
}

int32 CFE_PSP_HRT_WorkQueueInit(void)
{
    UT_GenStub_SetupReturnBuffer(CFE_PSP_HRT_WorkQueueInit, int32);
    UT_GenStub_Execute(CFE_PSP_HRT_WorkQueueInit, Basic, UT_DefaultHandler_CFE_PSP_HRT_WorkQueueInit);
    return UT_GenStub_GetReturnValue(CFE_PSP_HRT_WorkQueueInit, int32);
}

int32 CFE_PSP_HRT_WorkQueue(CFE_PSP_HRT_Work_t  *work,
                            CFE_PSP_HRT_Worker_t worker,
                            void                *arg,
                            uint32               delay_us)
{
    UT_GenStub_SetupReturnBuffer(CFE_PSP_HRT_WorkQueue, int32);
    UT_GenStub_AddParam(CFE_PSP_HRT_WorkQueue, CFE_PSP_HRT_Work_t *, work);
    UT_GenStub_AddParam(CFE_PSP_HRT_WorkQueue, CFE_PSP_HRT_Worker_t, worker);
    UT_GenStub_AddParam(CFE_PSP_HRT_WorkQueue, void *, arg);
    UT_GenStub_AddParam(CFE_PSP_HRT_WorkQueue, uint32, delay_us);
    UT_GenStub_Execute(CFE_PSP_HRT_WorkQueue, Basic, UT_DefaultHandler_CFE_PSP_HRT_WorkQueue);
    return UT_GenStub_GetReturnValue(CFE_PSP_HRT_WorkQueue, int32);
}

void CFE_PSP_HRT_WorkCancel(CFE_PSP_HRT_Work_t *work)
{
    UT_GenStub_AddParam(CFE_PSP_HRT_WorkCancel, CFE_PSP_HRT_Work_t *, work);
    UT_GenStub_Execute(CFE_PSP_HRT_WorkCancel, Basic, NULL);
}

CFE_PSP_HRT_LatencyInfo_t CFE_PSP_HRT_GetLatency(uint16 bucket_idx, uint16 counter_idx)
{
    UT_GenStub_SetupReturnBuffer(CFE_PSP_HRT_GetLatency, CFE_PSP_HRT_LatencyInfo_t);
    UT_GenStub_AddParam(CFE_PSP_HRT_GetLatency, uint16, bucket_idx);
    UT_GenStub_AddParam(CFE_PSP_HRT_GetLatency, uint16, counter_idx);
    UT_GenStub_Execute(CFE_PSP_HRT_GetLatency, Basic, UT_DefaultHandler_CFE_PSP_HRT_GetLatency);
    return UT_GenStub_GetReturnValue(CFE_PSP_HRT_GetLatency, CFE_PSP_HRT_LatencyInfo_t);
}

void CFE_PSP_HRT_ResetLatencyCounters(void)
{
    UT_GenStub_Execute(CFE_PSP_HRT_ResetLatencyCounters, Basic, NULL);
}

void CFE_PSP_HRT_GetLatencyCounters(uint32 counts[CFE_PSP_HRT_LATENCY_BUCKETS + 1])
{
    UT_GenStub_AddParam(CFE_PSP_HRT_GetLatencyCounters, uint32 *, counts);
    UT_GenStub_Execute(CFE_PSP_HRT_GetLatencyCounters, Basic, NULL);
}
