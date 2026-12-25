/** @file Deterministic white-box coverage tests for cfe_psp_latency.c */
#include "cfe_psp_latency_api.h"
#include <stdio.h>
#include <string.h>

#define CHECK(expr)                                                           \
    do                                                                        \
    {                                                                         \
        if (!(expr))                                                          \
        {                                                                     \
            fprintf(stderr, "%s:%d: %s failed\n", __FILE__, __LINE__, #expr); \
            return 1;                                                         \
        }                                                                     \
    } while (0)

int main(void)
{
    CFE_PSP_LatencyHist_t     hist;
    CFE_PSP_LatencySnapshot_t snap;
    const uint64              bad_dup[3]  = {10ULL, 10ULL, 20ULL};
    const uint64              bad_desc[3] = {10ULL, 5ULL, 20ULL};
    const uint64              custom[3]   = {100ULL, 5000ULL, 100000ULL};
    uint16                    i;

    memset(&hist, 0, sizeof(hist));
    memset(&snap, 0, sizeof(snap));

    /* 1. Argument validation & uninitialized state checks */
    CHECK(CFE_PSP_Latency_Init(NULL, custom, 3U) == CFE_PSP_INVALID_POINTER);
    CHECK(CFE_PSP_Latency_Init(&hist, NULL, 3U) == CFE_PSP_INVALID_POINTER);
    CHECK(CFE_PSP_Latency_InitDefault(NULL) == CFE_PSP_INVALID_POINTER);
    CHECK(CFE_PSP_Latency_Init(&hist, custom, 0U) == CFE_PSP_ERROR);
    CHECK(CFE_PSP_Latency_Init(&hist, custom, CFE_PSP_LATENCY_MAX_BUCKETS + 1U) == CFE_PSP_ERROR);
    CHECK(CFE_PSP_Latency_Init(&hist, bad_dup, 3U) == CFE_PSP_ERROR);
    CHECK(CFE_PSP_Latency_Init(&hist, bad_desc, 3U) == CFE_PSP_ERROR);

    /* Uninitialized operations must fail or safely no-op */
    CFE_PSP_Latency_Record(NULL, 10ULL);
    CFE_PSP_Latency_Record(&hist, 10ULL);
    CHECK(CFE_PSP_Latency_GetSnapshot(NULL, &snap) == CFE_PSP_INVALID_POINTER);
    CHECK(CFE_PSP_Latency_GetSnapshot(&hist, NULL) == CFE_PSP_INVALID_POINTER);
    CHECK(CFE_PSP_Latency_GetSnapshot(&hist, &snap) == CFE_PSP_ERROR);
    CHECK(CFE_PSP_Latency_Reset(NULL) == CFE_PSP_INVALID_POINTER);
    CHECK(CFE_PSP_Latency_Reset(&hist) == CFE_PSP_ERROR);

    /* 2. Default PX4 8+1 buckets: exact boundaries & >65535 us no-truncation check */
    CHECK(CFE_PSP_Latency_InitDefault(&hist) == CFE_PSP_SUCCESS);

    CFE_PSP_Latency_Record(&hist, 0ULL);      /* bucket 0 (<= 1) */
    CFE_PSP_Latency_Record(&hist, 1ULL);      /* bucket 0 (<= 1) */
    CFE_PSP_Latency_Record(&hist, 2ULL);      /* bucket 1 (<= 2) */
    CFE_PSP_Latency_Record(&hist, 5ULL);      /* bucket 2 (<= 5) */
    CFE_PSP_Latency_Record(&hist, 6ULL);      /* bucket 3 (<= 10) */
    CFE_PSP_Latency_Record(&hist, 20ULL);     /* bucket 4 (<= 20) */
    CFE_PSP_Latency_Record(&hist, 50ULL);     /* bucket 5 (<= 50) */
    CFE_PSP_Latency_Record(&hist, 100ULL);    /* bucket 6 (<= 100) */
    CFE_PSP_Latency_Record(&hist, 1000ULL);   /* bucket 7 (<= 1000) */
    CFE_PSP_Latency_Record(&hist, 1001ULL);   /* bucket 8 (> 1000) */
    CFE_PSP_Latency_Record(&hist, 65537ULL);  /* bucket 8 (> 1000, would wrap to 1 if uint16!) */

    CHECK(CFE_PSP_Latency_GetSnapshot(&hist, &snap) == CFE_PSP_SUCCESS);
    CHECK(snap.bucket_count == 8U);
    for (i = 0U; i < 8U; ++i)
    {
        CHECK(snap.buckets[i] == CFE_PSP_LatencyDefaultBuckets[i]);
    }
    CHECK(snap.counters[0] == 2U);
    CHECK(snap.counters[1] == 1U);
    CHECK(snap.counters[2] == 1U);
    CHECK(snap.counters[3] == 1U);
    CHECK(snap.counters[4] == 1U);
    CHECK(snap.counters[5] == 1U);
    CHECK(snap.counters[6] == 1U);
    CHECK(snap.counters[7] == 1U);
    CHECK(snap.counters[8] == 2U);
    CHECK(snap.total_samples == 11ULL);
    CHECK(snap.max_latency_us == 65537ULL);

    /* Failed re-init must not corrupt already-initialized histogram */
    CHECK(CFE_PSP_Latency_Init(&hist, bad_desc, 3U) == CFE_PSP_ERROR);
    CHECK(CFE_PSP_Latency_GetSnapshot(&hist, &snap) == CFE_PSP_SUCCESS);
    CHECK(snap.total_samples == 11ULL);

    /* 3. Reset clears counters, total_samples, max_latency_us while keeping buckets */
    CHECK(CFE_PSP_Latency_Reset(&hist) == CFE_PSP_SUCCESS);
    CHECK(CFE_PSP_Latency_GetSnapshot(&hist, &snap) == CFE_PSP_SUCCESS);
    CHECK(snap.bucket_count == 8U);
    CHECK(snap.buckets[7] == 1000ULL);
    CHECK(snap.total_samples == 0ULL);
    CHECK(snap.max_latency_us == 0ULL);
    for (i = 0U; i <= 8U; ++i)
    {
        CHECK(snap.counters[i] == 0U);
    }

    /* 4. Custom 64-bit bucket thresholds (> 65535 us) & uint32 counter saturation */
    CHECK(CFE_PSP_Latency_Init(&hist, custom, 3U) == CFE_PSP_SUCCESS);
    hist.counters[2]   = 0xFFFFFFFFU - 1U;
    hist.total_samples = 0xFFFFFFFFULL;

    CFE_PSP_Latency_Record(&hist, 80000ULL);  /* bucket 2 (<= 100000), reaches UINT32_MAX */
    CFE_PSP_Latency_Record(&hist, 90000ULL);  /* bucket 2 saturates at UINT32_MAX, total_samples continues */
    CFE_PSP_Latency_Record(&hist, 250000ULL); /* bucket 3 (> 100000 overflow) */

    CHECK(CFE_PSP_Latency_GetSnapshot(&hist, &snap) == CFE_PSP_SUCCESS);
    CHECK(snap.bucket_count == 3U);
    CHECK(snap.counters[2] == 0xFFFFFFFFU);
    CHECK(snap.counters[3] == 1U);
    CHECK(snap.total_samples == 0xFFFFFFFFULL + 3ULL);
    CHECK(snap.max_latency_us == 250000ULL);

    return 0;
}
