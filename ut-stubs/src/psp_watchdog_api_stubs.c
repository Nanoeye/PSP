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
 * @file
 *
 * Auto-Generated stub implementations for functions defined in psp_watchdog_api header
 */

#include "psp_watchdog_api.h"
#include "utgenstub.h"

void UT_DefaultHandler_PSP_Panic(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_PSP_Restart(void *, UT_EntryKey_t, const UT_StubContext_t *);

/*
 * ----------------------------------------------------
 * Generated stub function for PSP_GetRestartType()
 * ----------------------------------------------------
 */
uint32 PSP_GetRestartType(uint32 *restartSubType)
{
    UT_GenStub_SetupReturnBuffer(PSP_GetRestartType, uint32);

    UT_GenStub_AddParam(PSP_GetRestartType, uint32 *, restartSubType);

    UT_GenStub_Execute(PSP_GetRestartType, Basic, NULL);

    return UT_GenStub_GetReturnValue(PSP_GetRestartType, uint32);
}

/*
 * ----------------------------------------------------
 * Generated stub function for PSP_Panic()
 * ----------------------------------------------------
 */
void PSP_Panic(int32 ErrorCode)
{
    UT_GenStub_AddParam(PSP_Panic, int32, ErrorCode);

    UT_GenStub_Execute(PSP_Panic, Basic, UT_DefaultHandler_PSP_Panic);
}

/*
 * ----------------------------------------------------
 * Generated stub function for PSP_Restart()
 * ----------------------------------------------------
 */
void PSP_Restart(uint32 resetType)
{
    UT_GenStub_AddParam(PSP_Restart, uint32, resetType);

    UT_GenStub_Execute(PSP_Restart, Basic, UT_DefaultHandler_PSP_Restart);
}

/*
 * ----------------------------------------------------
 * Generated stub function for PSP_WatchdogDisable()
 * ----------------------------------------------------
 */
void PSP_WatchdogDisable(void)
{
    UT_GenStub_Execute(PSP_WatchdogDisable, Basic, NULL);
}

/*
 * ----------------------------------------------------
 * Generated stub function for PSP_WatchdogEnable()
 * ----------------------------------------------------
 */
void PSP_WatchdogEnable(void)
{
    UT_GenStub_Execute(PSP_WatchdogEnable, Basic, NULL);
}

/*
 * ----------------------------------------------------
 * Generated stub function for PSP_WatchdogGet()
 * ----------------------------------------------------
 */
uint32 PSP_WatchdogGet(void)
{
    UT_GenStub_SetupReturnBuffer(PSP_WatchdogGet, uint32);

    UT_GenStub_Execute(PSP_WatchdogGet, Basic, NULL);

    return UT_GenStub_GetReturnValue(PSP_WatchdogGet, uint32);
}

/*
 * ----------------------------------------------------
 * Generated stub function for PSP_WatchdogInit()
 * ----------------------------------------------------
 */
void PSP_WatchdogInit(void)
{
    UT_GenStub_Execute(PSP_WatchdogInit, Basic, NULL);
}

/*
 * ----------------------------------------------------
 * Generated stub function for PSP_WatchdogService()
 * ----------------------------------------------------
 */
void PSP_WatchdogService(void)
{
    UT_GenStub_Execute(PSP_WatchdogService, Basic, NULL);
}

/*
 * ----------------------------------------------------
 * Generated stub function for PSP_WatchdogSet()
 * ----------------------------------------------------
 */
void PSP_WatchdogSet(uint32 WatchdogValue)
{
    UT_GenStub_AddParam(PSP_WatchdogSet, uint32, WatchdogValue);

    UT_GenStub_Execute(PSP_WatchdogSet, Basic, NULL);
}
