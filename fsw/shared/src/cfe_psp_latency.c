/************************************************************************
 * Standalone Latency Histogram Implementation
 * for cFE Platform Support Package (PSP)
 ************************************************************************/

/*
**  Include Files
*/
#include <string.h>

/*
**  cFE includes
*/
#include "cfe_psp_latency_api.h"

/*
**  Constants
*/
const uint64 CFE_PSP_LatencyDefaultBuckets[CFE_PSP_LATENCY_DEFAULT_BUCKET_COUNT] = {
    1ULL, 2ULL, 5ULL, 10ULL, 20ULL, 50ULL, 100ULL, 1000ULL};

/***************************************************************************
 **                    INTERNAL FUNCTION DEFINITIONS
 **                 (Functions used only within the PSP itself)
 ***************************************************************************/

/*---------------------------------------------------------------------------
 * latency_atomic_load_bool
 * Read the initialization flag with acquire ordering so subsequent reads of
 * bucket_count and buckets[] observe the completed Init() writes.
 *---------------------------------------------------------------------------*/
static inline bool latency_atomic_load_bool(const bool *ptr)
{
#if defined(__GNUC__) || defined(__clang__)
    return __atomic_load_n(ptr, __ATOMIC_ACQUIRE);
#else
    return *ptr;
#endif
}

/*---------------------------------------------------------------------------
 * latency_atomic_store_bool
 * Publish the initialization flag with release ordering after bucket_count
 * and buckets[] have been populated.
 *---------------------------------------------------------------------------*/
static inline void latency_atomic_store_bool(bool *ptr, bool val)
{
#if defined(__GNUC__) || defined(__clang__)
    __atomic_store_n(ptr, val, __ATOMIC_RELEASE);
#else
    *ptr = val;
#endif
}

/*---------------------------------------------------------------------------
 * latency_atomic_load_u32
 * Read a 32-bit bucket counter atomically when 4-byte CAS is supported.
 *---------------------------------------------------------------------------*/
static inline uint32 latency_atomic_load_u32(const uint32 *ptr)
{
#if (defined(__GNUC__) || defined(__clang__)) && defined(__GCC_HAVE_SYNC_COMPARE_AND_SWAP_4)
    return __atomic_load_n(ptr, __ATOMIC_RELAXED);
#else
    return *ptr;
#endif
}

/*---------------------------------------------------------------------------
 * latency_atomic_store_u32
 * Write a 32-bit bucket counter atomically when 4-byte CAS is supported.
 *---------------------------------------------------------------------------*/
static inline void latency_atomic_store_u32(uint32 *ptr, uint32 val)
{
#if (defined(__GNUC__) || defined(__clang__)) && defined(__GCC_HAVE_SYNC_COMPARE_AND_SWAP_4)
    __atomic_store_n(ptr, val, __ATOMIC_RELAXED);
#else
    *ptr = val;
#endif
}

/*---------------------------------------------------------------------------
 * latency_atomic_inc_sat_u32
 * Increment a 32-bit bucket counter with saturation at UINT32_MAX so heavy
 * load never wraps a counter back to zero.
 *---------------------------------------------------------------------------*/
static inline void latency_atomic_inc_sat_u32(uint32 *ptr)
{
#if (defined(__GNUC__) || defined(__clang__)) && defined(__GCC_HAVE_SYNC_COMPARE_AND_SWAP_4)
    uint32 cur = __atomic_load_n(ptr, __ATOMIC_RELAXED);
    while (cur < 0xFFFFFFFFU)
    {
        if (__atomic_compare_exchange_n(ptr, &cur, cur + 1U, true, __ATOMIC_RELAXED, __ATOMIC_RELAXED))
        {
            break;
        }
    }
#else
    if (*ptr < 0xFFFFFFFFU)
    {
        (*ptr)++;
    }
#endif
}

/*---------------------------------------------------------------------------
 * latency_atomic_load_u64
 * Read a 64-bit statistic atomically only when native 8-byte CAS is present,
 * avoiding libatomic dependencies on 32-bit targets.
 *---------------------------------------------------------------------------*/
static inline uint64 latency_atomic_load_u64(const uint64 *ptr)
{
#if (defined(__GNUC__) || defined(__clang__)) && defined(__GCC_HAVE_SYNC_COMPARE_AND_SWAP_8)
    return __atomic_load_n(ptr, __ATOMIC_RELAXED);
#else
    return *ptr;
#endif
}

/*---------------------------------------------------------------------------
 * latency_atomic_store_u64
 * Write a 64-bit statistic atomically only when native 8-byte CAS is present,
 * avoiding libatomic dependencies on 32-bit targets.
 *---------------------------------------------------------------------------*/
static inline void latency_atomic_store_u64(uint64 *ptr, uint64 val)
{
#if (defined(__GNUC__) || defined(__clang__)) && defined(__GCC_HAVE_SYNC_COMPARE_AND_SWAP_8)
    __atomic_store_n(ptr, val, __ATOMIC_RELAXED);
#else
    *ptr = val;
#endif
}

/*---------------------------------------------------------------------------
 * latency_atomic_inc_sat_u64
 * Increment a 64-bit sample counter with saturation at UINT64_MAX.
 *---------------------------------------------------------------------------*/
static inline void latency_atomic_inc_sat_u64(uint64 *ptr)
{
#if (defined(__GNUC__) || defined(__clang__)) && defined(__GCC_HAVE_SYNC_COMPARE_AND_SWAP_8)
    uint64 cur = __atomic_load_n(ptr, __ATOMIC_RELAXED);
    while (cur < 0xFFFFFFFFFFFFFFFFULL)
    {
        if (__atomic_compare_exchange_n(ptr, &cur, cur + 1ULL, true, __ATOMIC_RELAXED, __ATOMIC_RELAXED))
        {
            break;
        }
    }
#else
    if (*ptr < 0xFFFFFFFFFFFFFFFFULL)
    {
        (*ptr)++;
    }
#endif
}

/*---------------------------------------------------------------------------
 * latency_atomic_max_u64
 * Update the peak latency tracker only when val exceeds the current maximum.
 *---------------------------------------------------------------------------*/
static inline void latency_atomic_max_u64(uint64 *ptr, uint64 val)
{
#if (defined(__GNUC__) || defined(__clang__)) && defined(__GCC_HAVE_SYNC_COMPARE_AND_SWAP_8)
    uint64 cur = __atomic_load_n(ptr, __ATOMIC_RELAXED);
    while (val > cur)
    {
        if (__atomic_compare_exchange_n(ptr, &cur, val, true, __ATOMIC_RELAXED, __ATOMIC_RELAXED))
        {
            break;
        }
    }
#else
    if (val > *ptr)
    {
        *ptr = val;
    }
#endif
}

/***************************************************************************
 **                    EXTERNAL FUNCTION DEFINITIONS
 **                   (Functions used by CFE or PSP)
 ***************************************************************************/

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
int32 CFE_PSP_Latency_Init(CFE_PSP_LatencyHist_t *hist, const uint64 *buckets, uint16 bucket_count)
{
    uint16 i;

    if (hist == NULL || buckets == NULL)
    {
        /* Invalid instance or threshold array pointer */
        return CFE_PSP_INVALID_POINTER;
    }

    if (bucket_count == 0U || bucket_count > CFE_PSP_LATENCY_MAX_BUCKETS)
    {
        /* Bucket count is outside the static storage capacity */
        return CFE_PSP_ERROR;
    }

    /*
     * Validate thresholds before clearing hist so a failed re-init does not
     * corrupt an already-initialized histogram.
     */
    for (i = 1U; i < bucket_count; ++i)
    {
        if (buckets[i] <= buckets[i - 1U])
        {
            /* Thresholds must be strictly ascending to avoid unreachable buckets */
            return CFE_PSP_ERROR;
        }
    }

    memset(hist, 0, sizeof(*hist));

    for (i = 0U; i < bucket_count; ++i)
    {
        hist->buckets[i] = buckets[i];
    }

    hist->bucket_count = bucket_count;

    /* Publish initialized state after thresholds and bucket_count are in place */
    latency_atomic_store_bool(&hist->initialized, true);
    return CFE_PSP_SUCCESS;
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
int32 CFE_PSP_Latency_InitDefault(CFE_PSP_LatencyHist_t *hist)
{
    return CFE_PSP_Latency_Init(hist, CFE_PSP_LatencyDefaultBuckets, CFE_PSP_LATENCY_DEFAULT_BUCKET_COUNT);
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
void CFE_PSP_Latency_Record(CFE_PSP_LatencyHist_t *hist, uint64 latency_us)
{
    uint16 index;
    uint16 count;

    if (hist == NULL || !latency_atomic_load_bool(&hist->initialized))
    {
        /* Ignore samples targeting a NULL or uninitialized histogram */
        return;
    }

    count = hist->bucket_count;

    /*
     * Find the first bounded bucket whose upper bound covers latency_us.
     * If none match, index == count selects the overflow catch-all bucket.
     */
    for (index = 0U; index < count; ++index)
    {
        if (latency_us <= hist->buckets[index])
        {
            break;
        }
    }

    latency_atomic_inc_sat_u32(&hist->counters[index]);
    latency_atomic_inc_sat_u64(&hist->total_samples);
    latency_atomic_max_u64(&hist->max_latency_us, latency_us);
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
int32 CFE_PSP_Latency_GetSnapshot(const CFE_PSP_LatencyHist_t *hist, CFE_PSP_LatencySnapshot_t *snapshot)
{
    uint16 i;
    uint16 count;

    if (hist == NULL || snapshot == NULL)
    {
        /* Invalid instance or destination snapshot pointer */
        return CFE_PSP_INVALID_POINTER;
    }

    if (!latency_atomic_load_bool(&hist->initialized))
    {
        /* Histogram has not been initialized */
        return CFE_PSP_ERROR;
    }

    memset(snapshot, 0, sizeof(*snapshot));
    count                  = hist->bucket_count;
    snapshot->bucket_count = count;

    for (i = 0U; i < count; ++i)
    {
        snapshot->buckets[i] = hist->buckets[i];
    }

    /* Copy all bounded buckets plus the overflow bucket at index count */
    for (i = 0U; i <= count; ++i)
    {
        snapshot->counters[i] = latency_atomic_load_u32(&hist->counters[i]);
    }

    snapshot->total_samples  = latency_atomic_load_u64(&hist->total_samples);
    snapshot->max_latency_us = latency_atomic_load_u64(&hist->max_latency_us);
    return CFE_PSP_SUCCESS;
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
int32 CFE_PSP_Latency_Reset(CFE_PSP_LatencyHist_t *hist)
{
    uint16 i;
    uint16 count;

    if (hist == NULL)
    {
        /* Invalid instance pointer */
        return CFE_PSP_INVALID_POINTER;
    }

    if (!latency_atomic_load_bool(&hist->initialized))
    {
        /* Histogram has not been initialized */
        return CFE_PSP_ERROR;
    }

    /* Clear bounded and overflow counters while preserving bucket thresholds */
    count = hist->bucket_count;
    for (i = 0U; i <= count; ++i)
    {
        latency_atomic_store_u32(&hist->counters[i], 0U);
    }

    latency_atomic_store_u64(&hist->total_samples, 0ULL);
    latency_atomic_store_u64(&hist->max_latency_us, 0ULL);
    return CFE_PSP_SUCCESS;
}
