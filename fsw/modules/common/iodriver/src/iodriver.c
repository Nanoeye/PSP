/*
 *  Copyright (c) 2015, United States government as represented by the
 *  administrator of the National Aeronautics Space Administration.
 *  All rights reserved. This software was created at NASA Glenn
 *  Research Center pursuant to government contracts.
 */

/**
 * \file
 *
 * Generic abstraction API for on-board devices.  This is the implementation
 * of functions declared in iodriver_base.h
 */

#include "psp_module.h"
#include "iodriver_base.h"
#include "iodriver_impl.h"

#define PSP_IODRIVER_LOCK_TABLE_SIZE 7

PSP_MODULE_DECLARE_SIMPLE(iodriver);

static osal_id_t PSP_IODriver_Mutex_Table[PSP_IODRIVER_LOCK_TABLE_SIZE];

const PSP_IODriver_API_t PSP_IODriver_DEFAULT_API = { .DeviceCommand = NULL, .DeviceMutex = NULL };

void iodriver_Init(uint32 PspModuleId)
{
    uint32 i;
    char   TempName[OS_MAX_PATH_LEN];

    for (i = 0; i < PSP_IODRIVER_LOCK_TABLE_SIZE; ++i)
    {
        snprintf(TempName, sizeof(TempName), "DriverMutex-%02u", (unsigned int)(i + 1));
        OS_MutSemCreate(&PSP_IODriver_Mutex_Table[i], TempName, 0);
    }
}

PSP_IODriver_API_t *PSP_IODriver_GetAPI(uint32 PspModuleId)
{
    int32                   Result;
    PSP_ModuleApi_t    *API;
    PSP_IODriver_API_t *PSP_IODriver_API;

    Result = PSP_Module_GetAPIEntry(PspModuleId, &API);
    if (Result == PSP_SUCCESS && API->ModuleType == PSP_MODULE_TYPE_DEVICEDRIVER)
    {
        PSP_IODriver_API = (const PSP_IODriver_API_t *)API->ExtendedApi;
    }
    else
    {
        PSP_IODriver_API = &PSP_IODriver_DEFAULT_API;
    }

    return PSP_IODriver_API;
}

/**
 * Based on a board type and instance, determine which mutex needs to be acquired.
 * Allows some degree of parallelization by (most likely) not blocking requests to a different boards
 * that come in concurrently, but also ensuring that requests to the _same_ board will be serialized.
 * The computation here seemed to produce a decent-enough spread across the mutex table without
 * overlaps (at least with the current set of hardware)
 */
osal_id_t PSP_IODriver_GetMutex(uint32 PspModuleId, int32 DeviceHash)
{
    uint32    LookupId;
    osal_id_t ResultId;

    if (DeviceHash < 0)
    {
        /* No locking required */
        ResultId = OS_OBJECT_ID_UNDEFINED;
    }
    else
    {
        LookupId = (uint32)DeviceHash;
        if (PspModuleId != 0)
        {
            LookupId ^= PspModuleId;
        }
        ResultId = PSP_IODriver_Mutex_Table[LookupId % PSP_IODRIVER_LOCK_TABLE_SIZE];
    }

    return ResultId;
}

int32 PSP_IODriver_HashMutex(int32 StartHash, int32 Datum)
{
    Datum *= 0x10AB;
    return ((StartHash + Datum) & 0x7FFFFFFF);
}

int32 PSP_IODriver_Command(const PSP_IODriver_Location_t *Location,
                               uint32                             CommandCode,
                               PSP_IODriver_Arg_t             Arg)
{
    int32                   Result;
    osal_id_t               MutexId;
    PSP_IODriver_API_t *API;

    API = PSP_IODriver_GetAPI(Location->PspModuleId);
    if (API->DeviceCommand != NULL)
    {
        if (API->DeviceMutex != NULL)
        {
            MutexId = PSP_IODriver_GetMutex(
                Location->PspModuleId,
                API->DeviceMutex(CommandCode, Location->SubsystemId, Location->SubchannelId, Arg));
        }
        else
        {
            MutexId = OS_OBJECT_ID_UNDEFINED;
        }
        if (OS_ObjectIdDefined(MutexId))
        {
            OS_MutSemTake(MutexId);
        }
        Result = API->DeviceCommand(CommandCode, Location->SubsystemId, Location->SubchannelId, Arg);
        if (OS_ObjectIdDefined(MutexId))
        {
            OS_MutSemGive(MutexId);
        }
    }
    else
    {
        /* No command function defined - this is a driver implementation error */
        Result = PSP_ERROR_NOT_IMPLEMENTED;
    }

    return Result;
}

int32 PSP_IODriver_FindByName(const char *DriverName, uint32 *PspModuleId)
{
    int32                Result;
    PSP_ModuleApi_t *API;

    Result = PSP_Module_FindByName(DriverName, PspModuleId);
    if (Result == PSP_SUCCESS)
    {
        /*
         * Check that the module is actually registered as a device driver,
         * if not then return PSP_INVALID_MODULE_NAME instead of SUCCESS
         */
        Result = PSP_Module_GetAPIEntry(*PspModuleId, &API);
        if (Result == PSP_SUCCESS && API->ModuleType != PSP_MODULE_TYPE_DEVICEDRIVER)
        {
            Result = PSP_INVALID_MODULE_NAME;
        }
    }

    return Result;
}
