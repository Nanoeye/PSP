/*
 *  Copyright (c) 2015, United States government as represented by the
 *  administrator of the National Aeronautics Space Administration.
 *  All rights reserved. This software was created at NASA Glenn
 *  Research Center pursuant to government contracts.
 */

/**
 * \file iodriver_impl.h
 *
 *  Created on: Oct 5, 2015
 *  Created by: joseph.p.hickey@nasa.gov
 *
 */

#ifndef IODRIVER_IMPL_H
#define IODRIVER_IMPL_H

#ifndef _PSP_MODULE_
#error "Do not include this file from outside the PSP"
#endif

#include "psp_module.h"
#include "iodriver_base.h"

/**
 * Macro to declare the global object for an IO device driver
 */
#define PSP_MODULE_DECLARE_IODEVICEDRIVER(name)         \
    static void         name##_Init(uint32 PspModuleId);    \
    PSP_ModuleApi_t PSP_##name##_API = {            \
        .ModuleType     = PSP_MODULE_TYPE_DEVICEDRIVER, \
        .OperationFlags = 0,                                \
        .Init           = name##_Init,                      \
        .ExtendedApi    = &name##_DevApi,                   \
    }

/**
 * Prototype for a basic device command function
 * Implemented as a single API call with an extendible command code for device-specific ops.  This allows
 * a common API to be used while still allowing full freedom to handle many different device types.
 */
typedef int32 (*PSP_IODriver_ApiFunc_t)(uint32                 CommandCode,
                                            uint16                 Instance,
                                            uint16                 SubChannel,
                                            PSP_IODriver_Arg_t arg);

typedef const struct
{
    PSP_IODriver_ApiFunc_t DeviceCommand;
    PSP_IODriver_ApiFunc_t DeviceMutex;
} PSP_IODriver_API_t;

osal_id_t PSP_IODriver_GetMutex(uint32 PspModuleId, int32 DeviceHash);
int32     PSP_IODriver_HashMutex(int32 StartHash, int32 Datum);

#endif /* IODRIVER_IMPL_H */
