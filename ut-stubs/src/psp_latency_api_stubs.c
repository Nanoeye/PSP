/************************************************************************
 * Stub implementations for functions and symbols defined in psp_latency_api.h
 ************************************************************************/

#include "psp_latency_api.h"
#include "utgenstub.h"

const uint64 PSP_LatencyDefaultBuckets[PSP_LATENCY_DEFAULT_BUCKET_COUNT] = {
    1ULL, 2ULL, 5ULL, 10ULL, 20ULL, 50ULL, 100ULL, 1000ULL};

void UT_DefaultHandler_PSP_Latency_Init(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_PSP_Latency_InitDefault(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_PSP_Latency_GetSnapshot(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_PSP_Latency_Reset(void *, UT_EntryKey_t, const UT_StubContext_t *);

int32 PSP_Latency_Init(PSP_LatencyHist_t *hist, const uint64 *buckets, uint16 bucket_count)
{
    UT_GenStub_SetupReturnBuffer(PSP_Latency_Init, int32);
    UT_GenStub_AddParam(PSP_Latency_Init, PSP_LatencyHist_t *, hist);
    UT_GenStub_AddParam(PSP_Latency_Init, const uint64 *, buckets);
    UT_GenStub_AddParam(PSP_Latency_Init, uint16, bucket_count);
    UT_GenStub_Execute(PSP_Latency_Init, Basic, UT_DefaultHandler_PSP_Latency_Init);
    return UT_GenStub_GetReturnValue(PSP_Latency_Init, int32);
}

int32 PSP_Latency_InitDefault(PSP_LatencyHist_t *hist)
{
    UT_GenStub_SetupReturnBuffer(PSP_Latency_InitDefault, int32);
    UT_GenStub_AddParam(PSP_Latency_InitDefault, PSP_LatencyHist_t *, hist);
    UT_GenStub_Execute(PSP_Latency_InitDefault, Basic, UT_DefaultHandler_PSP_Latency_InitDefault);
    return UT_GenStub_GetReturnValue(PSP_Latency_InitDefault, int32);
}

void PSP_Latency_Record(PSP_LatencyHist_t *hist, uint64 latency_us)
{
    UT_GenStub_AddParam(PSP_Latency_Record, PSP_LatencyHist_t *, hist);
    UT_GenStub_AddParam(PSP_Latency_Record, uint64, latency_us);
    UT_GenStub_Execute(PSP_Latency_Record, Basic, NULL);
}

int32 PSP_Latency_GetSnapshot(const PSP_LatencyHist_t *hist, PSP_LatencySnapshot_t *snapshot)
{
    UT_GenStub_SetupReturnBuffer(PSP_Latency_GetSnapshot, int32);
    UT_GenStub_AddParam(PSP_Latency_GetSnapshot, const PSP_LatencyHist_t *, hist);
    UT_GenStub_AddParam(PSP_Latency_GetSnapshot, PSP_LatencySnapshot_t *, snapshot);
    UT_GenStub_Execute(PSP_Latency_GetSnapshot, Basic, UT_DefaultHandler_PSP_Latency_GetSnapshot);
    return UT_GenStub_GetReturnValue(PSP_Latency_GetSnapshot, int32);
}

int32 PSP_Latency_Reset(PSP_LatencyHist_t *hist)
{
    UT_GenStub_SetupReturnBuffer(PSP_Latency_Reset, int32);
    UT_GenStub_AddParam(PSP_Latency_Reset, PSP_LatencyHist_t *, hist);
    UT_GenStub_Execute(PSP_Latency_Reset, Basic, UT_DefaultHandler_PSP_Latency_Reset);
    return UT_GenStub_GetReturnValue(PSP_Latency_Reset, int32);
}
