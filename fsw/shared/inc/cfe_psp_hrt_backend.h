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
    /** Initialize underlying timer hardware or software thread resources. */
    int32 (*Init)(void);

    /** Read monotonic time in microseconds. */
    CFE_PSP_HRT_Time_t (*GetTimeUs)(void);

    /**
     * Program the next trigger deadline (absolute microseconds).
     * Passing 0 disarms the timer. Called while Lock() is held.
     */
    void (*ScheduleNext)(CFE_PSP_HRT_Time_t deadline_us);

    /** Enter nestable critical section (IRQ lock or recursive mutex). */
    uintptr_t (*Lock)(void);

    /** Exit critical section with state returned by Lock(). */
    void (*Unlock)(uintptr_t state);

    /** True if backend invokes CFE_PSP_HRT_TimerCallback() in ISR context. */
    bool IsIsrContext;
} CFE_PSP_HRT_Backend_t;

/**
 * @brief Register the active platform HRT backend.
 *
 * Typically invoked by a PSP module's Init() function (e.g. hrt_soft_osal).
 */
int32 CFE_PSP_HRT_RegisterBackend(const CFE_PSP_HRT_Backend_t *backend);

/**
 * @brief Dispatch all expired callouts and reprogram the next deadline.
 *
 * Called by the backend from its timer ISR or high-priority timer thread.
 */
void CFE_PSP_HRT_TimerCallback(void);

#ifdef __cplusplus
}
#endif

#endif /* CFE_PSP_HRT_BACKEND_H */
