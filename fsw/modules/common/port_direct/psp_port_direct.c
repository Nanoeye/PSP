/************************************************************************
 * NASA Docket No. GSC-19,200-1, and identified as "cFS Draco"
 *
 * Copyright (c) 2023 United States Government as represented by the
 * Administrator of the National Aeronautics and Space Administration.
 * All Rights Reserved.
 *
 * Licensed under the Apache License, Version 2.0 (the "License"); you may
 * not use this file except in compliance with the License. You may obtain
 * a copy of the License at http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 ************************************************************************/

/**
 * \file
 *
 * A PSP module to satisfy the "PORT" API on systems which
 * can access I/O ports directly via memory mapped addresses.
 */

#include "psp.h"
#include "psp_module.h"

PSP_MODULE_DECLARE_SIMPLE(port_direct);

void port_direct_Init(uint32 PspModuleId)
{
    /* Inform the user that this module is in use */
    printf("PSP: Using DIRECT memory mapped PORT implementation\n");
}

/*
** global memory
*/

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
int32 PSP_PortRead8(cpuaddr PortAddress, uint8 *ByteValue)
{
    int32 iReturnValue = PSP_SUCCESS;

    /* Null check */
    if (ByteValue == NULL)
    {
        iReturnValue = PSP_INVALID_POINTER;
    }
    /* Port Address check */
    else if (PortAddress == 0x00000000)
    {
        iReturnValue = PSP_INVALID_MEM_ADDR;
    }
    else
    {
        (*ByteValue) = (uint8) * ((uint8 *)PortAddress);
        iReturnValue = PSP_SUCCESS;
    }

    return iReturnValue;
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
int32 PSP_PortWrite8(cpuaddr PortAddress, uint8 ByteValue)
{
    int32 iReturnValue = PSP_INVALID_MEM_ADDR;

    /* Address check */
    if (PortAddress != 0x00000000)
    {
        *((uint8 *)PortAddress) = ByteValue;
        iReturnValue            = PSP_SUCCESS;
    }

    return iReturnValue;
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
int32 PSP_PortRead16(cpuaddr PortAddress, uint16 *uint16Value)
{
    int32 iReturnValue = PSP_SUCCESS;

    /* NULL check */
    if (uint16Value == NULL)
    {
        iReturnValue = PSP_INVALID_POINTER;
    }
    /* Port Address check */
    else if (PortAddress == 0x00000000)
    {
        iReturnValue = PSP_INVALID_MEM_ADDR;
    }
    /* check 16 bit alignment  , check the 1st lsb */
    else if (PortAddress & 0x00000001)
    {
        iReturnValue = PSP_ERROR_ADDRESS_MISALIGNED;
    }
    else
    {
        (*uint16Value) = *((uint16 *)PortAddress);
    }

    return iReturnValue;
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
int32 PSP_PortWrite16(cpuaddr PortAddress, uint16 uint16Value)
{
    int32 iReturnValue = PSP_SUCCESS;

    /* Address check */
    if (PortAddress == 0x00000000)
    {
        iReturnValue = PSP_INVALID_MEM_ADDR;
    }
    /* check 16 bit alignment  , check the 1st lsb */
    else if (PortAddress & 0x00000001)
    {
        iReturnValue = PSP_ERROR_ADDRESS_MISALIGNED;
    }
    else
    {
        *((uint16 *)PortAddress) = uint16Value;
    }

    return iReturnValue;
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
int32 PSP_PortRead32(cpuaddr PortAddress, uint32 *uint32Value)
{
    int32 iReturnValue = PSP_SUCCESS;

    /* NULL check */
    if (uint32Value == NULL)
    {
        iReturnValue = PSP_INVALID_POINTER;
    }
    /* Port Address check */
    else if (PortAddress == 0x00000000)
    {
        iReturnValue = PSP_INVALID_MEM_ADDR;
    }
    /* check 32 bit alignment  */
    else if (PortAddress & 0x00000003)
    {
        iReturnValue = PSP_ERROR_ADDRESS_MISALIGNED;
    }
    else
    {
        (*uint32Value) = *((uint32 *)PortAddress);
    }

    return iReturnValue;
}

/*----------------------------------------------------------------
 *
 * Implemented per public API
 * See description in header file for argument/return detail
 *
 *-----------------------------------------------------------------*/
int32 PSP_PortWrite32(cpuaddr PortAddress, uint32 uint32Value)
{
    int32 iReturnValue = PSP_SUCCESS;

    /* Address check */
    if (PortAddress == 0x00000000)
    {
        iReturnValue = PSP_INVALID_MEM_ADDR;
    }
    /* check 32 bit alignment  */
    else if (PortAddress & 0x00000003)
    {
        iReturnValue = PSP_ERROR_ADDRESS_MISALIGNED;
    }
    else
    {
        *((uint32 *)PortAddress) = uint32Value;
    }

    return iReturnValue;
}
