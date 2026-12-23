/************************************************************************
 * High-Resolution Timer (HRT) Public API for cFE Platform Support Package
 *
 * Provides monotonic microsecond timekeeping, callout scheduling, and
 * latency histogram diagnostics across OS and hardware timer backends.
 ************************************************************************/

#ifndef CFE_PSP_HRT_API_H
#define CFE_PSP_HRT_API_H

#include "common_types.h"
#include "cfe_psp_error.h"

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Number of bounded latency histogram buckets (plus 1 overflow bucket) */
#define CFE_PSP_HRT_LATENCY_BUCKETS 8

/** @brief Monotonic timestamp in microseconds */
typedef uint64 CFE_PSP_HRT_Time_t;

/** @brief Callout callback prototype */
typedef void (*CFE_PSP_HRT_Callout_t)(void *arg);

/**
 * @brief Intrusive singly-linked callout entry.
 *
 * Caller allocates and owns this structure; do not modify its fields
 * while it is queued.
 */
typedef struct CFE_PSP_HRT_Call
{
    struct CFE_PSP_HRT_Call *next;
    CFE_PSP_HRT_Time_t       deadline;
    CFE_PSP_HRT_Time_t       period;
    CFE_PSP_HRT_Callout_t    callout;
    void                    *arg;
} CFE_PSP_HRT_Call_t;

/**
 * @brief Initialize the HRT subsystem using the registered backend.
 *
 * @return CFE_PSP_SUCCESS on success, or a negative CFE_PSP error code.
 */
int32 CFE_PSP_HRT_Init(void);

/**
 * @brief Read current monotonic absolute time in microseconds.
 */
CFE_PSP_HRT_Time_t CFE_PSP_HRT_GetAbsoluteTime(void);

/**
 * @brief Atomically store current absolute time in microseconds.
 */
void CFE_PSP_HRT_StoreAbsoluteTime(volatile CFE_PSP_HRT_Time_t *time);

/**
 * @brief Compute elapsed microseconds since @p then.
 */
CFE_PSP_HRT_Time_t CFE_PSP_HRT_GetElapsedTime(const volatile CFE_PSP_HRT_Time_t *then);

/**
 * @brief Initialize a callout entry structure to zero/idle state.
 */
void CFE_PSP_HRT_CallInit(CFE_PSP_HRT_Call_t *entry);

/**
 * @brief Schedule a one-shot callout after @p delay_us microseconds.
 */
void CFE_PSP_HRT_CallAfter(CFE_PSP_HRT_Call_t   *entry,
                           CFE_PSP_HRT_Time_t    delay_us,
                           CFE_PSP_HRT_Callout_t callout,
                           void                 *arg);

/**
 * @brief Schedule a periodic callout starting after @p delay_us, repeating every @p interval_us.
 */
void CFE_PSP_HRT_CallEvery(CFE_PSP_HRT_Call_t   *entry,
                           CFE_PSP_HRT_Time_t    delay_us,
                           CFE_PSP_HRT_Time_t    interval_us,
                           CFE_PSP_HRT_Callout_t callout,
                           void                 *arg);

/**
 * @brief Schedule a one-shot callout at absolute timestamp @p calltime_us.
 */
void CFE_PSP_HRT_CallAt(CFE_PSP_HRT_Call_t   *entry,
                        CFE_PSP_HRT_Time_t    calltime_us,
                        CFE_PSP_HRT_Callout_t callout,
                        void                 *arg);

/**
 * @brief Reschedule a periodic callout's next deadline from now + @p delay_us.
 */
void CFE_PSP_HRT_CallDelay(CFE_PSP_HRT_Call_t *entry, CFE_PSP_HRT_Time_t delay_us);

/**
 * @brief Cancel a pending or periodic callout entry.
 */
void CFE_PSP_HRT_Cancel(CFE_PSP_HRT_Call_t *entry);

/**
 * @brief Query whether a callout entry has already fired (or was never queued).
 */
bool CFE_PSP_HRT_Called(CFE_PSP_HRT_Call_t *entry);

/**
 * @brief Copy the latency histogram counters.
 *
 * Buckets (us): { 1, 2, 5, 10, 20, 50, 100, 1000, >1000 }.
 */
void CFE_PSP_HRT_GetLatencyCounters(uint32 counts[CFE_PSP_HRT_LATENCY_BUCKETS + 1]);

#ifdef __cplusplus
}
#endif

#endif /* CFE_PSP_HRT_API_H */
