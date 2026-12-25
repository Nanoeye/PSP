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
 * A PSP module to satisfy the "EEPROM" API on systems which
 * do not have an EEPROM or otherwise cannot access it.
 *
 * All functions return PSP_ERR_NOT_IMPLEMENTED
 */

#include "psp.h"
#include "psp_module.h"

PSP_MODULE_DECLARE_SIMPLE(eeprom_notimpl);

void eeprom_notimpl_Init(uint32 PspModuleId)
{
    /* Inform the user that this module is in use */
    printf("PSP: EEPROM access not implemented\n");
}

int32 PSP_EepromWrite32(cpuaddr MemoryAddress, uint32 uint32Value)
{
    return PSP_ERROR_NOT_IMPLEMENTED;
}

int32 PSP_EepromWrite16(cpuaddr MemoryAddress, uint16 uint16Value)
{
    return PSP_ERROR_NOT_IMPLEMENTED;
}

int32 PSP_EepromWrite8(cpuaddr MemoryAddress, uint8 ByteValue)
{
    return PSP_ERROR_NOT_IMPLEMENTED;
}

int32 PSP_EepromWriteEnable(uint32 Bank)
{
    return PSP_ERROR_NOT_IMPLEMENTED;
}

int32 PSP_EepromWriteDisable(uint32 Bank)
{
    return PSP_ERROR_NOT_IMPLEMENTED;
}

int32 PSP_EepromPowerUp(uint32 Bank)
{
    return PSP_ERROR_NOT_IMPLEMENTED;
}

int32 PSP_EepromPowerDown(uint32 Bank)
{
    return PSP_ERROR_NOT_IMPLEMENTED;
}
