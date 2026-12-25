/************************************************************************
 * Stub implementations for functions defined in psp_hrt_api.h
 ************************************************************************/

#include "psp_hrt_api.h"
#include "utgenstub.h"

void UT_DefaultHandler_PSP_HRT_Init(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_PSP_HRT_Deinit(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_PSP_HRT_Called(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_PSP_HRT_WorkQueueInit(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_PSP_HRT_WorkQueue(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_PSP_HRT_GetLatencySnapshot(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_PSP_HRT_ResetLatency(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_PSP_HRT_ResetAllLatency(void *, UT_EntryKey_t, const UT_StubContext_t *);

int32 PSP_HRT_Init(void)
{
    UT_GenStub_SetupReturnBuffer(PSP_HRT_Init, int32);
    UT_GenStub_Execute(PSP_HRT_Init, Basic, UT_DefaultHandler_PSP_HRT_Init);
    return UT_GenStub_GetReturnValue(PSP_HRT_Init, int32);
}

int32 PSP_HRT_Deinit(void)
{
    UT_GenStub_SetupReturnBuffer(PSP_HRT_Deinit, int32);
    UT_GenStub_Execute(PSP_HRT_Deinit, Basic, UT_DefaultHandler_PSP_HRT_Deinit);
    return UT_GenStub_GetReturnValue(PSP_HRT_Deinit, int32);
}

void PSP_HRT_StoreAbsoluteTime(volatile PSP_HRT_Time_t *time)
{
    UT_GenStub_AddParam(PSP_HRT_StoreAbsoluteTime, volatile PSP_HRT_Time_t *, time);
    UT_GenStub_Execute(PSP_HRT_StoreAbsoluteTime, Basic, NULL);
}

void PSP_HRT_CallInit(PSP_HRT_Call_t *entry)
{
    UT_GenStub_AddParam(PSP_HRT_CallInit, PSP_HRT_Call_t *, entry);
    UT_GenStub_Execute(PSP_HRT_CallInit, Basic, NULL);
}

void PSP_HRT_CallAfter(PSP_HRT_Call_t   *entry,
                           PSP_HRT_Time_t    delay_us,
                           PSP_HRT_Callout_t callout,
                           void                 *arg)
{
    UT_GenStub_AddParam(PSP_HRT_CallAfter, PSP_HRT_Call_t *, entry);
    UT_GenStub_AddParam(PSP_HRT_CallAfter, PSP_HRT_Time_t, delay_us);
    UT_GenStub_AddParam(PSP_HRT_CallAfter, PSP_HRT_Callout_t, callout);
    UT_GenStub_AddParam(PSP_HRT_CallAfter, void *, arg);
    UT_GenStub_Execute(PSP_HRT_CallAfter, Basic, NULL);
}

void PSP_HRT_CallEvery(PSP_HRT_Call_t   *entry,
                           PSP_HRT_Time_t    delay_us,
                           PSP_HRT_Time_t    interval_us,
                           PSP_HRT_Callout_t callout,
                           void                 *arg)
{
    UT_GenStub_AddParam(PSP_HRT_CallEvery, PSP_HRT_Call_t *, entry);
    UT_GenStub_AddParam(PSP_HRT_CallEvery, PSP_HRT_Time_t, delay_us);
    UT_GenStub_AddParam(PSP_HRT_CallEvery, PSP_HRT_Time_t, interval_us);
    UT_GenStub_AddParam(PSP_HRT_CallEvery, PSP_HRT_Callout_t, callout);
    UT_GenStub_AddParam(PSP_HRT_CallEvery, void *, arg);
    UT_GenStub_Execute(PSP_HRT_CallEvery, Basic, NULL);
}

void PSP_HRT_CallAt(PSP_HRT_Call_t   *entry,
                        PSP_HRT_Time_t    calltime_us,
                        PSP_HRT_Callout_t callout,
                        void                 *arg)
{
    UT_GenStub_AddParam(PSP_HRT_CallAt, PSP_HRT_Call_t *, entry);
    UT_GenStub_AddParam(PSP_HRT_CallAt, PSP_HRT_Time_t, calltime_us);
    UT_GenStub_AddParam(PSP_HRT_CallAt, PSP_HRT_Callout_t, callout);
    UT_GenStub_AddParam(PSP_HRT_CallAt, void *, arg);
    UT_GenStub_Execute(PSP_HRT_CallAt, Basic, NULL);
}

void PSP_HRT_CallDelay(PSP_HRT_Call_t *entry, PSP_HRT_Time_t delay_us)
{
    UT_GenStub_AddParam(PSP_HRT_CallDelay, PSP_HRT_Call_t *, entry);
    UT_GenStub_AddParam(PSP_HRT_CallDelay, PSP_HRT_Time_t, delay_us);
    UT_GenStub_Execute(PSP_HRT_CallDelay, Basic, NULL);
}

void PSP_HRT_Cancel(PSP_HRT_Call_t *entry)
{
    UT_GenStub_AddParam(PSP_HRT_Cancel, PSP_HRT_Call_t *, entry);
    UT_GenStub_Execute(PSP_HRT_Cancel, Basic, NULL);
}

bool PSP_HRT_Called(PSP_HRT_Call_t *entry)
{
    UT_GenStub_SetupReturnBuffer(PSP_HRT_Called, bool);
    UT_GenStub_AddParam(PSP_HRT_Called, PSP_HRT_Call_t *, entry);
    UT_GenStub_Execute(PSP_HRT_Called, Basic, UT_DefaultHandler_PSP_HRT_Called);
    return UT_GenStub_GetReturnValue(PSP_HRT_Called, bool);
}

int32 PSP_HRT_WorkQueueInit(void)
{
    UT_GenStub_SetupReturnBuffer(PSP_HRT_WorkQueueInit, int32);
    UT_GenStub_Execute(PSP_HRT_WorkQueueInit, Basic, UT_DefaultHandler_PSP_HRT_WorkQueueInit);
    return UT_GenStub_GetReturnValue(PSP_HRT_WorkQueueInit, int32);
}

int32 PSP_HRT_WorkQueue(PSP_HRT_Work_t  *work,
                            PSP_HRT_Worker_t worker,
                            void                *arg,
                            uint32               delay_us)
{
    UT_GenStub_SetupReturnBuffer(PSP_HRT_WorkQueue, int32);
    UT_GenStub_AddParam(PSP_HRT_WorkQueue, PSP_HRT_Work_t *, work);
    UT_GenStub_AddParam(PSP_HRT_WorkQueue, PSP_HRT_Worker_t, worker);
    UT_GenStub_AddParam(PSP_HRT_WorkQueue, void *, arg);
    UT_GenStub_AddParam(PSP_HRT_WorkQueue, uint32, delay_us);
    UT_GenStub_Execute(PSP_HRT_WorkQueue, Basic, UT_DefaultHandler_PSP_HRT_WorkQueue);
    return UT_GenStub_GetReturnValue(PSP_HRT_WorkQueue, int32);
}

void PSP_HRT_WorkCancel(PSP_HRT_Work_t *work)
{
    UT_GenStub_AddParam(PSP_HRT_WorkCancel, PSP_HRT_Work_t *, work);
    UT_GenStub_Execute(PSP_HRT_WorkCancel, Basic, NULL);
}

int32 PSP_HRT_GetLatencySnapshot(PSP_HRT_LatencySource_t source,
                                     PSP_LatencySnapshot_t  *snapshot)
{
    UT_GenStub_SetupReturnBuffer(PSP_HRT_GetLatencySnapshot, int32);
    UT_GenStub_AddParam(PSP_HRT_GetLatencySnapshot, PSP_HRT_LatencySource_t, source);
    UT_GenStub_AddParam(PSP_HRT_GetLatencySnapshot, PSP_LatencySnapshot_t *, snapshot);
    UT_GenStub_Execute(PSP_HRT_GetLatencySnapshot, Basic, UT_DefaultHandler_PSP_HRT_GetLatencySnapshot);
    return UT_GenStub_GetReturnValue(PSP_HRT_GetLatencySnapshot, int32);
}

int32 PSP_HRT_ResetLatency(PSP_HRT_LatencySource_t source)
{
    UT_GenStub_SetupReturnBuffer(PSP_HRT_ResetLatency, int32);
    UT_GenStub_AddParam(PSP_HRT_ResetLatency, PSP_HRT_LatencySource_t, source);
    UT_GenStub_Execute(PSP_HRT_ResetLatency, Basic, UT_DefaultHandler_PSP_HRT_ResetLatency);
    return UT_GenStub_GetReturnValue(PSP_HRT_ResetLatency, int32);
}

int32 PSP_HRT_ResetAllLatency(void)
{
    UT_GenStub_SetupReturnBuffer(PSP_HRT_ResetAllLatency, int32);
    UT_GenStub_Execute(PSP_HRT_ResetAllLatency, Basic, UT_DefaultHandler_PSP_HRT_ResetAllLatency);
    return UT_GenStub_GetReturnValue(PSP_HRT_ResetAllLatency, int32);
}
