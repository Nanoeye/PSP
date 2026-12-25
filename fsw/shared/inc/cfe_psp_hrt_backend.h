/************************************************************************
 * Internal Backend Contract between PSP Shared HRT Core and hrt_* Modules
 ************************************************************************/

#ifndef CFE_PSP_HRT_BACKEND_H
#define CFE_PSP_HRT_BACKEND_H

#include "cfe_psp_hrt_api.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct
{
    /** Initialize underlying timer hardware or software timer entry. */
    int32 (*Init)(void);

    /** Optional: stop timer/worker and release backend resources. */
    void (*Deinit)(void);

    /**
     * Program the next trigger deadline (absolute microseconds).
     * Passing 0 disarms the timer (when IntervalMaxUs == 0).
     * Invoked while Lock() is held.
     */
    void (*ScheduleNext)(CFE_PSP_HRT_Time_t deadline_us);

    /** Enter nestable critical section (IRQ disable on ISR backends, recursive lock on thread backends). */
    uintptr_t (*Lock)(void);

    /** Exit critical section with state returned by Lock(). */
    void (*Unlock)(uintptr_t state);

    /** Optional multi-node delayed work queue hooks (implemented by hrt_soft_osal). */
    int32 (*WorkQueueInit)(void);
    int32 (*WorkQueue)(CFE_PSP_HRT_Work_t *work, CFE_PSP_HRT_Worker_t worker, void *arg, uint32 delay_us);
    void  (*WorkCancel)(CFE_PSP_HRT_Work_t *work);

    /** Minimum scheduling lead time in microseconds (e.g. 50 us on STM32/POSIX). */
    uint32 IntervalMinUs;

    /**
     * Maximum scheduling horizon in microseconds:
     * - 50000 us on 16-bit STM32 timers (prevents counter wrap without base_time update)
     * - 50000000 us on POSIX / hrt_soft_osal (matches PX4 POSIX HRT_INTERVAL_MAX)
     * - 0 to disarm timer completely when callout queue is empty (matches Zephyr k_timer_stop)
     */
    uint32 IntervalMaxUs;

    /**
     * True if TimerCallback executes in hardware/kernel ISR context (unlocks IRQs around callout);
     * False if TimerCallback executes in thread context with a recursive lock (holds lock across callout,
     * matching PX4 POSIX drv_hrt.cpp).
     */
    bool IsIsrContext;
} CFE_PSP_HRT_Backend_t;

/**
 * @brief Register the active platform HRT backend.
 */
int32 CFE_PSP_HRT_RegisterBackend(const CFE_PSP_HRT_Backend_t *backend);

/**
 * @brief Execute one HRT timer tick using an arrival timestamp captured at ISR/wakeup entry.
 *
 * Updates the Per-Tick wakeup latency histogram (for active scheduled deadlines) and
 * Per-Callout dispatch latency histogram, invokes all expired callouts, and reschedules
 * the next deadline.
 */
void CFE_PSP_HRT_TimerCallbackAt(CFE_PSP_HRT_Time_t actual_us);

/**
 * @brief Convenience wrapper that samples CFE_PSP_GetAbsoluteTime() at entry and invokes
 *        CFE_PSP_HRT_TimerCallbackAt().
 */
void CFE_PSP_HRT_TimerCallback(void);

#ifdef __cplusplus
}
#endif

#endif /* CFE_PSP_HRT_BACKEND_H */
