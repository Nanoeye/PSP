/************************************************************************
 * High-Resolution Timer (HRT) & HRT Delayed Work Queue Public API
 * for cFE Platform Support Package (PSP)
 *
 * Use cfe_psp_timertick_api.h for platform timestamps and elapsed time.
 * Use cfe_psp_latency_api.h for generic latency histogram structures.
 ************************************************************************/

#ifndef CFE_PSP_HRT_API_H
#define CFE_PSP_HRT_API_H

#include "common_types.h"
#include "cfe_psp_error.h"
#include "cfe_psp_latency_api.h"

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Monotonic timestamp in microseconds */
typedef uint64 CFE_PSP_HRT_Time_t;

/** @brief HRT callout callback prototype */
typedef void (*CFE_PSP_HRT_Callout_t)(void *arg);

/**
 * @brief Intrusive singly-linked HRT callout record (equivalent to PX4 struct hrt_call).
 *
 * Caller allocates and owns this structure; do not modify its fields directly
 * while queued.
 */
typedef struct CFE_PSP_HRT_Call
{
    struct CFE_PSP_HRT_Call *next;
    CFE_PSP_HRT_Time_t       deadline;
    CFE_PSP_HRT_Time_t       period;
    CFE_PSP_HRT_Callout_t    callout;
    void                    *arg;
} CFE_PSP_HRT_Call_t;

/** @brief Delayed work callback prototype (equivalent to PX4 worker_t) */
typedef void (*CFE_PSP_HRT_Worker_t)(void *arg);

/**
 * @brief Intrusive doubly-linked delayed work entry (equivalent to PX4 struct work_s).
 *
 * Managed by CFE_PSP_HRT_WorkQueue() / CFE_PSP_HRT_WorkCancel().
 */
typedef struct CFE_PSP_HRT_Work
{
    struct CFE_PSP_HRT_Work *flink;
    struct CFE_PSP_HRT_Work *blink;
    CFE_PSP_HRT_Worker_t     worker;
    void                    *arg;
    uint64                   qtime;
    uint32                   delay;
} CFE_PSP_HRT_Work_t;

/** @brief HRT latency histogram source selector */
typedef enum
{
    CFE_PSP_HRT_LATENCY_TICK    = 0, /**< Timer wakeup jitter (actual_us - scheduled baseline) */
    CFE_PSP_HRT_LATENCY_CALLOUT = 1  /**< Per-callout dispatch latency (now - entry->deadline at dequeue) */
} CFE_PSP_HRT_LatencySource_t;

/* ==========================================================================
 * Core HRT Lifecycle & Timekeeping
 * ========================================================================== */

/**
 * @brief Initialize the HRT subsystem (and automatically initialize its work queue if provided).
 *
 * Idempotent: safe to call after CFE_PSP_HRT_WorkQueueInit() or standalone.
 */
int32 CFE_PSP_HRT_Init(void);

/**
 * @brief Stop and release HRT backend and worker resources.
 */
int32 CFE_PSP_HRT_Deinit(void);

/**
 * @brief Store current absolute time in an interrupt-safe fashion.
 */
void CFE_PSP_HRT_StoreAbsoluteTime(volatile CFE_PSP_HRT_Time_t *time);

/* ==========================================================================
 * HRT Callout Scheduling
 * ========================================================================== */

/**
 * @brief Initialize a callout entry structure to zero/idle state.
 */
void CFE_PSP_HRT_CallInit(CFE_PSP_HRT_Call_t *entry);

/**
 * @brief Schedule a one-shot callout after @p delay_us microseconds.
 *
 * If @p callout is NULL, can be polled as a timeout via CFE_PSP_HRT_Called().
 */
void CFE_PSP_HRT_CallAfter(CFE_PSP_HRT_Call_t   *entry,
                           CFE_PSP_HRT_Time_t    delay_us,
                           CFE_PSP_HRT_Callout_t callout,
                           void                 *arg);

/**
 * @brief Schedule a periodic callout after @p delay_us, repeating every @p interval_us.
 *
 * Intervals are timed between scheduled deadlines (no cumulative drift).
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
 * @brief Delay a periodic callout from within its callback to now + @p delay_us.
 */
void CFE_PSP_HRT_CallDelay(CFE_PSP_HRT_Call_t *entry, CFE_PSP_HRT_Time_t delay_us);

/**
 * @brief Remove an entry from the callout list and stop periodic repetition.
 */
void CFE_PSP_HRT_Cancel(CFE_PSP_HRT_Call_t *entry);

/**
 * @brief Return true if the entry has fired (or was never entered); false while pending/repeating.
 */
bool CFE_PSP_HRT_Called(CFE_PSP_HRT_Call_t *entry);

/* ==========================================================================
 * HRT Multi-Node Microsecond Delayed Work Queue (PX4 hrt_queue / hrt_thread / hrt_work_cancel)
 * ========================================================================== */

/**
 * @brief Initialize the high-priority HRT worker queue (wkr_hrt).
 *
 * Idempotent: may be called before CFE_PSP_HRT_Init() or triggered automatically by it.
 */
int32 CFE_PSP_HRT_WorkQueueInit(void);

/**
 * @brief Enqueue delayed work to execute on the wkr_hrt thread after @p delay_us microseconds.
 */
int32 CFE_PSP_HRT_WorkQueue(CFE_PSP_HRT_Work_t  *work,
                            CFE_PSP_HRT_Worker_t worker,
                            void                *arg,
                            uint32               delay_us);

/**
 * @brief Cancel previously queued delayed work on wkr_hrt.
 */
void CFE_PSP_HRT_WorkCancel(CFE_PSP_HRT_Work_t *work);

/* ==========================================================================
 * Dual Latency Histogram Diagnostics (Per-Tick & Per-Callout)
 * ========================================================================== */

/**
 * @brief Capture a consistent point-in-time snapshot of the selected HRT latency histogram.
 */
int32 CFE_PSP_HRT_GetLatencySnapshot(CFE_PSP_HRT_LatencySource_t source,
                                     CFE_PSP_LatencySnapshot_t  *snapshot);

/**
 * @brief Reset the selected HRT latency histogram counters, total_samples, and max_latency_us.
 */
int32 CFE_PSP_HRT_ResetLatency(CFE_PSP_HRT_LatencySource_t source);

/**
 * @brief Reset both Per-Tick and Per-Callout HRT latency histograms atomically under HRT lock.
 */
int32 CFE_PSP_HRT_ResetAllLatency(void);

/* ==========================================================================
 * Optional PX4 Compatibility Aliases (enable via CFE_PSP_HRT_ENABLE_PX4_ALIASES)
 * ========================================================================== */
#ifdef CFE_PSP_HRT_ENABLE_PX4_ALIASES

typedef CFE_PSP_HRT_Time_t    hrt_abstime;
typedef CFE_PSP_HRT_Callout_t hrt_callout;
typedef CFE_PSP_HRT_Call_t   *hrt_call_t;
typedef CFE_PSP_HRT_Worker_t  worker_t;

#define hrt_call CFE_PSP_HRT_Call
#define work_s   CFE_PSP_HRT_Work

static inline void hrt_init(void)
{
    (void)CFE_PSP_HRT_Init();
}

static inline void hrt_store_absolute_time(volatile hrt_abstime *t)
{
    CFE_PSP_HRT_StoreAbsoluteTime(t);
}

static inline void hrt_call_init(struct CFE_PSP_HRT_Call *entry)
{
    CFE_PSP_HRT_CallInit(entry);
}

static inline void hrt_call_after(struct CFE_PSP_HRT_Call *entry, hrt_abstime delay, hrt_callout callout, void *arg)
{
    CFE_PSP_HRT_CallAfter(entry, delay, callout, arg);
}

static inline void hrt_call_every(struct CFE_PSP_HRT_Call *entry,
                                  hrt_abstime              delay,
                                  hrt_abstime              interval,
                                  hrt_callout              callout,
                                  void                    *arg)
{
    CFE_PSP_HRT_CallEvery(entry, delay, interval, callout, arg);
}

static inline void hrt_call_at(struct CFE_PSP_HRT_Call *entry, hrt_abstime calltime, hrt_callout callout, void *arg)
{
    CFE_PSP_HRT_CallAt(entry, calltime, callout, arg);
}

static inline void hrt_call_delay(struct CFE_PSP_HRT_Call *entry, hrt_abstime delay)
{
    CFE_PSP_HRT_CallDelay(entry, delay);
}

static inline bool hrt_called(struct CFE_PSP_HRT_Call *entry)
{
    return CFE_PSP_HRT_Called(entry);
}

static inline void hrt_cancel(struct CFE_PSP_HRT_Call *entry)
{
    CFE_PSP_HRT_Cancel(entry);
}

static inline void hrt_work_queue_init(void)
{
    (void)CFE_PSP_HRT_WorkQueueInit();
}

static inline int hrt_work_queue(struct CFE_PSP_HRT_Work *work, worker_t worker, void *arg, uint32 usdelay)
{
    return (CFE_PSP_HRT_WorkQueue(work, worker, arg, usdelay) == CFE_PSP_SUCCESS) ? 0 : -1;
}

static inline void hrt_work_cancel(struct CFE_PSP_HRT_Work *work)
{
    CFE_PSP_HRT_WorkCancel(work);
}

#endif /* CFE_PSP_HRT_ENABLE_PX4_ALIASES */

#ifdef __cplusplus
} /* extern "C" */

namespace time_literals
{

constexpr CFE_PSP_HRT_Time_t operator""_s(unsigned long long seconds)
{
    return CFE_PSP_HRT_Time_t(seconds * 1000000ULL);
}

constexpr CFE_PSP_HRT_Time_t operator""_ms(unsigned long long milliseconds)
{
    return CFE_PSP_HRT_Time_t(milliseconds * 1000ULL);
}

constexpr CFE_PSP_HRT_Time_t operator""_us(unsigned long long microseconds)
{
    return CFE_PSP_HRT_Time_t(microseconds);
}

} /* namespace time_literals */
#endif /* __cplusplus */

#endif /* CFE_PSP_HRT_API_H */
