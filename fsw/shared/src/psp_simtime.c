/************************************************************************
 * Virtual Simulation Time Implementation
 * for cFE Platform Support Package (PSP)
 ************************************************************************/

/*
**  Purpose:  Implements the single PSP-owned virtual simulation clock used
**            by hrt_lockstep and common/lockstep_scheduler without introducing
**            any reverse dependency from PSP to common.
*/

/******************************************************************************
 Include Files
 ******************************************************************************/

#include "psp_simtime_api.h"

#include <stddef.h>

/******************************************************************************
 Internal Data
 ******************************************************************************/

static volatile uint64                       g_psp_simtime_us     = 0ULL;
static volatile PSP_SimTime_NotifyCallback_t g_psp_simtime_notify = NULL;

/******************************************************************************
 INTERNAL FUNCTION DEFINITIONS
 ******************************************************************************/

/*--------------------------------------------------------------------------------------*/
/*
 * Local helper: atomically read the current 64-bit virtual timestamp.
 */
static uint64 PSP_SimTime_Load64(void)
{
#if defined(__GCC_HAVE_SYNC_COMPARE_AND_SWAP_8)
    return __atomic_load_n(&g_psp_simtime_us, __ATOMIC_ACQUIRE);
#else
    return g_psp_simtime_us;
#endif
}

/*--------------------------------------------------------------------------------------*/
/*
 * Local helper: atomically load the registered notify callback pointer.
 */
static PSP_SimTime_NotifyCallback_t PSP_SimTime_LoadNotify(void)
{
    return __atomic_load_n(&g_psp_simtime_notify, __ATOMIC_ACQUIRE);
}

/******************************************************************************
 EXTERNAL FUNCTION DEFINITIONS
 ******************************************************************************/

/*--------------------------------------------------------------------------------------*/
/*
 * Implemented per public API
 */
uint64 PSP_SimTime_Get(void)
{
    return PSP_SimTime_Load64();
}

/*--------------------------------------------------------------------------------------*/
/*
 * Implemented per public API
 */
int32 PSP_SimTime_AdvanceTo(uint64 time_us)
{
    PSP_SimTime_NotifyCallback_t notify;

#if defined(__GCC_HAVE_SYNC_COMPARE_AND_SWAP_8)
    uint64 current = __atomic_load_n(&g_psp_simtime_us, __ATOMIC_ACQUIRE);

    while (true)
    {
        if (time_us < current)
        {
            return PSP_ERROR;
        }

        if (__atomic_compare_exchange_n(&g_psp_simtime_us,
                                        &current,
                                        time_us,
                                        false,
                                        __ATOMIC_RELEASE,
                                        __ATOMIC_ACQUIRE))
        {
            break;
        }
    }
#else
    if (time_us < g_psp_simtime_us)
    {
        return PSP_ERROR;
    }

    g_psp_simtime_us = time_us;
#endif

    notify = PSP_SimTime_LoadNotify();
    if (notify != NULL)
    {
        notify(time_us);
    }

    return PSP_SUCCESS;
}

/*--------------------------------------------------------------------------------------*/
/*
 * Implemented per public API
 */
void PSP_SimTime_Reset(void)
{
#if defined(__GCC_HAVE_SYNC_COMPARE_AND_SWAP_8)
    __atomic_store_n(&g_psp_simtime_us, 0ULL, __ATOMIC_RELEASE);
#else
    g_psp_simtime_us = 0ULL;
#endif
}

/*--------------------------------------------------------------------------------------*/
/*
 * Implemented per public API
 */
int32 PSP_SimTime_RegisterNotify(PSP_SimTime_NotifyCallback_t callback)
{
    __atomic_store_n(&g_psp_simtime_notify, callback, __ATOMIC_RELEASE);
    return PSP_SUCCESS;
}
