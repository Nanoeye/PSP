/************************************************************************
 * Virtual Simulation Time Public API
 * for cFE Platform Support Package (PSP)
 ************************************************************************/

/*
**  Purpose:  This file declares the PSP virtual simulation time service
**            used in lockstep mode. It holds a single monotonic microsecond
**            clock decoupled from the host CLOCK_MONOTONIC timebase so
**            PSP_GetTime() and PSP_GetAbsoluteTime() retain host semantics.
*/

#ifndef PSP_SIMTIME_API_H
#define PSP_SIMTIME_API_H

/******************************************************************************
 INCLUDE FILES
 ******************************************************************************/

#include "common_types.h"
#include "psp_error.h"

#ifdef __cplusplus
extern "C" {
#endif

/******************************************************************************
 TYPE DEFINITIONS
 ******************************************************************************/

/**
 * @brief Callback invoked after virtual simulation time is updated
 *
 * Used by the hrt_lockstep backend to dispatch expired callouts when
 * PSP_SimTime_AdvanceTo() advances simulation time. Must be registered
 * during initialization and must not re-enter PSP_SimTime_AdvanceTo().
 *
 * @param[in] time_us New absolute virtual simulation time in microseconds
 */
typedef void (*PSP_SimTime_NotifyCallback_t)(uint64 time_us);

/******************************************************************************
 FUNCTION PROTOTYPES
 ******************************************************************************/

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Reads the current virtual simulation time in microseconds
 *
 * Initial value is zero until the first call to PSP_SimTime_AdvanceTo().
 *
 * @return Current virtual simulation time in microseconds
 */
uint64 PSP_SimTime_Get(void);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Advances the virtual simulation time to @p time_us
 *
 * Allows repeated calls with the same timestamp (no-op advance) and rejects
 * backward jumps (@p time_us < current time). Invokes the registered notify
 * callback (if any) after publishing the new timestamp.
 *
 * @param[in] time_us Target absolute virtual simulation time in microseconds
 *
 * @return Execution status
 * @retval #PSP_SUCCESS if the timestamp was accepted and published
 * @retval #PSP_ERROR   if @p time_us is earlier than the current virtual time
 */
int32 PSP_SimTime_AdvanceTo(uint64 time_us);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Resets the virtual simulation time back to zero
 *
 * Intended for test isolation and controlled simulation restart only.
 */
void PSP_SimTime_Reset(void);

/*--------------------------------------------------------------------------------------*/
/**
 * @brief Registers or clears the callback invoked on virtual time advancement
 *
 * Passing NULL unregisters the current callback.
 *
 * @param[in] callback Notification callback function pointer (may be NULL)
 *
 * @return Execution status
 * @retval #PSP_SUCCESS on success
 */
int32 PSP_SimTime_RegisterNotify(PSP_SimTime_NotifyCallback_t callback);

#ifdef __cplusplus
}
#endif

#endif /* PSP_SIMTIME_API_H */
