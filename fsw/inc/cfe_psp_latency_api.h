/************************************************************************
 * Standalone Latency Histogram Public API
 * for cFE Platform Support Package (PSP)
 ************************************************************************/

/*
**  Purpose:  This file contains the cFE Platform Support Package (PSP)
**            standalone latency histogram types, constants, and function
**            prototypes.
**            It provides a reusable, statically allocated histogram with
**            zero dynamic memory allocation and no external mutable
**            global counters.
*/

#ifndef CFE_PSP_LATENCY_API_H
#define CFE_PSP_LATENCY_API_H

/******************************************************************************
 INCLUDE FILES
 ******************************************************************************/

#include "common_types.h"
#include "cfe_psp_error.h"

#ifdef __cplusplus
extern "C" {
#endif

/******************************************************************************
 CONSTANTS
 ******************************************************************************/

/** @brief Compile-time maximum bounded buckets per histogram instance */
#ifndef CFE_PSP_LATENCY_MAX_BUCKETS
#define CFE_PSP_LATENCY_MAX_BUCKETS 16U
#endif

/** @brief PX4-compatible default bounded bucket count */
#define CFE_PSP_LATENCY_DEFAULT_BUCKET_COUNT 8U

/** @brief Default bucket upper bounds in microseconds: {1, 2, 5, 10, 20, 50, 100, 1000} */
extern const uint64 CFE_PSP_LatencyDefaultBuckets[CFE_PSP_LATENCY_DEFAULT_BUCKET_COUNT];

/******************************************************************************
 TYPE DEFINITIONS
 ******************************************************************************/

/**
 * @brief Self-contained latency histogram instance (zero dynamic allocation)
 *
 * @note Fields should be treated as private and accessed only through the
 * CFE_PSP_Latency_* APIs.
 */
typedef struct
{
    uint16 bucket_count;
    bool   initialized;
    uint64 buckets[CFE_PSP_LATENCY_MAX_BUCKETS];
    uint32 counters[CFE_PSP_LATENCY_MAX_BUCKETS + 1U];
    uint64 total_samples;
    uint64 max_latency_us;
} CFE_PSP_LatencyHist_t;

/**
 * @brief Read-only latency histogram snapshot
 *
 * Entries counters[0 .. bucket_count - 1] count samples with
 * latency_us <= buckets[i]; counters[bucket_count] is the overflow catch-all
 * bucket for samples greater than buckets[bucket_count - 1].
 */
typedef struct
{
    uint16 bucket_count;
    uint64 buckets[CFE_PSP_LATENCY_MAX_BUCKETS];
    uint32 counters[CFE_PSP_LATENCY_MAX_BUCKETS + 1U];
    uint64 total_samples;
    uint64 max_latency_us;
} CFE_PSP_LatencySnapshot_t;

/******************************************************************************
 FUNCTION PROTOTYPES
 ******************************************************************************/

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Initializes a latency histogram instance with custom bucket thresholds
 *
 * Validates inputs before clearing or updating @p hist so a failed re-init
 * leaves an already-initialized instance intact. Bucket upper bounds must be
 * strictly ascending.
 *
 * @param[out] hist         Pointer to caller-owned histogram instance storage
 * @param[in]  buckets      Pointer to strictly ascending upper bounds in microseconds
 * @param[in]  bucket_count Number of bounded buckets (1 .. CFE_PSP_LATENCY_MAX_BUCKETS)
 *
 * @retval CFE_PSP_SUCCESS         on success
 * @retval CFE_PSP_INVALID_POINTER if @p hist or @p buckets is NULL
 * @retval CFE_PSP_ERROR           if @p bucket_count is out of range or thresholds are not strictly ascending
 */
int32 CFE_PSP_Latency_Init(CFE_PSP_LatencyHist_t *hist, const uint64 *buckets, uint16 bucket_count);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Initializes a latency histogram instance with the default 8+1 microsecond buckets
 *
 * Configures @p hist using CFE_PSP_LatencyDefaultBuckets
 * ({1, 2, 5, 10, 20, 50, 100, 1000} us plus an overflow bucket).
 *
 * @param[out] hist Pointer to caller-owned histogram instance storage
 *
 * @retval CFE_PSP_SUCCESS         on success
 * @retval CFE_PSP_INVALID_POINTER if @p hist is NULL
 */
int32 CFE_PSP_Latency_InitDefault(CFE_PSP_LatencyHist_t *hist);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Records a single latency sample into the histogram
 *
 * Uses saturating uint32 per-bucket counters, a saturating uint64 total sample
 * count, and a monotonic peak latency tracker. Returns immediately without
 * modifying state if @p hist is NULL or not initialized.
 *
 * @note On targets with native 32-bit and 64-bit atomic compare-and-swap
 * support, recording is lock-free and ISR-safe. On targets without native
 * atomic CAS, callers sharing an instance across concurrent contexts must
 * hold an external critical section or lock.
 *
 * @param[in, out] hist       Pointer to an initialized histogram instance
 * @param[in]      latency_us Measured latency sample in microseconds
 */
void CFE_PSP_Latency_Record(CFE_PSP_LatencyHist_t *hist, uint64 latency_us);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Retrieves a snapshot of the histogram configuration and statistics
 *
 * Copies bucket upper bounds, per-bucket counters (including the overflow
 * bucket at index bucket_count), total sample count, and peak latency into
 * @p snapshot.
 *
 * @note When called concurrently with CFE_PSP_Latency_Record() or
 * CFE_PSP_Latency_Reset(), callers that require a single point-in-time
 * consistent view across all fields should serialize access externally.
 *
 * @param[in]  hist     Pointer to an initialized histogram instance
 * @param[out] snapshot Pointer to the destination snapshot structure
 *
 * @retval CFE_PSP_SUCCESS         on success
 * @retval CFE_PSP_INVALID_POINTER if @p hist or @p snapshot is NULL
 * @retval CFE_PSP_ERROR           if @p hist is not initialized
 */
int32 CFE_PSP_Latency_GetSnapshot(const CFE_PSP_LatencyHist_t *hist, CFE_PSP_LatencySnapshot_t *snapshot);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Resets all latency counters and summary statistics to zero
 *
 * Clears all bounded and overflow counters, total_samples, and max_latency_us
 * while preserving the configured bucket thresholds and initialized state.
 *
 * @param[in, out] hist Pointer to an initialized histogram instance
 *
 * @retval CFE_PSP_SUCCESS         on success
 * @retval CFE_PSP_INVALID_POINTER if @p hist is NULL
 * @retval CFE_PSP_ERROR           if @p hist is not initialized
 */
int32 CFE_PSP_Latency_Reset(CFE_PSP_LatencyHist_t *hist);

#ifdef __cplusplus
}
#endif

#endif /* CFE_PSP_LATENCY_API_H */
