/************************************************************************
 * Stub implementations for functions and symbols defined in cfe_psp_latency_api.h
 ************************************************************************/

#include "cfe_psp_latency_api.h"
#include "utgenstub.h"

const uint64 CFE_PSP_LatencyDefaultBuckets[CFE_PSP_LATENCY_DEFAULT_BUCKET_COUNT] = {
    1ULL, 2ULL, 5ULL, 10ULL, 20ULL, 50ULL, 100ULL, 1000ULL};

void UT_DefaultHandler_CFE_PSP_Latency_Init(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_CFE_PSP_Latency_InitDefault(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_CFE_PSP_Latency_GetSnapshot(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_CFE_PSP_Latency_Reset(void *, UT_EntryKey_t, const UT_StubContext_t *);

int32 CFE_PSP_Latency_Init(CFE_PSP_LatencyHist_t *hist, const uint64 *buckets, uint16 bucket_count)
{
    UT_GenStub_SetupReturnBuffer(CFE_PSP_Latency_Init, int32);
    UT_GenStub_AddParam(CFE_PSP_Latency_Init, CFE_PSP_LatencyHist_t *, hist);
    UT_GenStub_AddParam(CFE_PSP_Latency_Init, const uint64 *, buckets);
    UT_GenStub_AddParam(CFE_PSP_Latency_Init, uint16, bucket_count);
    UT_GenStub_Execute(CFE_PSP_Latency_Init, Basic, UT_DefaultHandler_CFE_PSP_Latency_Init);
    return UT_GenStub_GetReturnValue(CFE_PSP_Latency_Init, int32);
}

int32 CFE_PSP_Latency_InitDefault(CFE_PSP_LatencyHist_t *hist)
{
    UT_GenStub_SetupReturnBuffer(CFE_PSP_Latency_InitDefault, int32);
    UT_GenStub_AddParam(CFE_PSP_Latency_InitDefault, CFE_PSP_LatencyHist_t *, hist);
    UT_GenStub_Execute(CFE_PSP_Latency_InitDefault, Basic, UT_DefaultHandler_CFE_PSP_Latency_InitDefault);
    return UT_GenStub_GetReturnValue(CFE_PSP_Latency_InitDefault, int32);
}

void CFE_PSP_Latency_Record(CFE_PSP_LatencyHist_t *hist, uint64 latency_us)
{
    UT_GenStub_AddParam(CFE_PSP_Latency_Record, CFE_PSP_LatencyHist_t *, hist);
    UT_GenStub_AddParam(CFE_PSP_Latency_Record, uint64, latency_us);
    UT_GenStub_Execute(CFE_PSP_Latency_Record, Basic, NULL);
}

int32 CFE_PSP_Latency_GetSnapshot(const CFE_PSP_LatencyHist_t *hist, CFE_PSP_LatencySnapshot_t *snapshot)
{
    UT_GenStub_SetupReturnBuffer(CFE_PSP_Latency_GetSnapshot, int32);
    UT_GenStub_AddParam(CFE_PSP_Latency_GetSnapshot, const CFE_PSP_LatencyHist_t *, hist);
    UT_GenStub_AddParam(CFE_PSP_Latency_GetSnapshot, CFE_PSP_LatencySnapshot_t *, snapshot);
    UT_GenStub_Execute(CFE_PSP_Latency_GetSnapshot, Basic, UT_DefaultHandler_CFE_PSP_Latency_GetSnapshot);
    return UT_GenStub_GetReturnValue(CFE_PSP_Latency_GetSnapshot, int32);
}

int32 CFE_PSP_Latency_Reset(CFE_PSP_LatencyHist_t *hist)
{
    UT_GenStub_SetupReturnBuffer(CFE_PSP_Latency_Reset, int32);
    UT_GenStub_AddParam(CFE_PSP_Latency_Reset, CFE_PSP_LatencyHist_t *, hist);
    UT_GenStub_Execute(CFE_PSP_Latency_Reset, Basic, UT_DefaultHandler_CFE_PSP_Latency_Reset);
    return UT_GenStub_GetReturnValue(CFE_PSP_Latency_Reset, int32);
}
