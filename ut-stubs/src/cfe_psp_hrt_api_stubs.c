/************************************************************************
 * Stub implementations for functions defined in cfe_psp_hrt_api.h
 ************************************************************************/

#include "cfe_psp_hrt_api.h"
#include "utgenstub.h"

void UT_DefaultHandler_CFE_PSP_HRT_Init(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_CFE_PSP_HRT_GetAbsoluteTime(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_CFE_PSP_HRT_GetElapsedTime(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_CFE_PSP_HRT_Called(void *, UT_EntryKey_t, const UT_StubContext_t *);

int32 CFE_PSP_HRT_Init(void)
{
    UT_GenStub_SetupReturnBuffer(CFE_PSP_HRT_Init, int32);
    UT_GenStub_Execute(CFE_PSP_HRT_Init, Basic, UT_DefaultHandler_CFE_PSP_HRT_Init);
    return UT_GenStub_GetReturnValue(CFE_PSP_HRT_Init, int32);
}

CFE_PSP_HRT_Time_t CFE_PSP_HRT_GetAbsoluteTime(void)
{
    UT_GenStub_SetupReturnBuffer(CFE_PSP_HRT_GetAbsoluteTime, CFE_PSP_HRT_Time_t);
    UT_GenStub_Execute(CFE_PSP_HRT_GetAbsoluteTime, Basic, UT_DefaultHandler_CFE_PSP_HRT_GetAbsoluteTime);
    return UT_GenStub_GetReturnValue(CFE_PSP_HRT_GetAbsoluteTime, CFE_PSP_HRT_Time_t);
}

void CFE_PSP_HRT_StoreAbsoluteTime(volatile CFE_PSP_HRT_Time_t *time)
{
    UT_GenStub_AddParam(CFE_PSP_HRT_StoreAbsoluteTime, volatile CFE_PSP_HRT_Time_t *, time);
    UT_GenStub_Execute(CFE_PSP_HRT_StoreAbsoluteTime, Basic, NULL);
}

CFE_PSP_HRT_Time_t CFE_PSP_HRT_GetElapsedTime(const volatile CFE_PSP_HRT_Time_t *then)
{
    UT_GenStub_SetupReturnBuffer(CFE_PSP_HRT_GetElapsedTime, CFE_PSP_HRT_Time_t);
    UT_GenStub_AddParam(CFE_PSP_HRT_GetElapsedTime, const volatile CFE_PSP_HRT_Time_t *, then);
    UT_GenStub_Execute(CFE_PSP_HRT_GetElapsedTime, Basic, UT_DefaultHandler_CFE_PSP_HRT_GetElapsedTime);
    return UT_GenStub_GetReturnValue(CFE_PSP_HRT_GetElapsedTime, CFE_PSP_HRT_Time_t);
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

void CFE_PSP_HRT_GetLatencyCounters(uint32 counts[CFE_PSP_HRT_LATENCY_BUCKETS + 1])
{
    UT_GenStub_AddParam(CFE_PSP_HRT_GetLatencyCounters, uint32 *, counts);
    UT_GenStub_Execute(CFE_PSP_HRT_GetLatencyCounters, Basic, NULL);
}
