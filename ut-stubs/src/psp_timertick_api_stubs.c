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
 * Auto-Generated stub implementations for functions defined in psp_timertick_api header
 */

#include "psp_timertick_api.h"
#include "utgenstub.h"

void UT_DefaultHandler_PSP_GetTime(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_PSP_GetTimerLow32Rollover(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_PSP_GetTimerTicksPerSecond(void *, UT_EntryKey_t, const UT_StubContext_t *);
void UT_DefaultHandler_PSP_Get_Timebase(void *, UT_EntryKey_t, const UT_StubContext_t *);

/*
 * ----------------------------------------------------
 * Generated stub function for PSP_GetTime()
 * ----------------------------------------------------
 */
void PSP_GetTime(OS_time_t *LocalTime)
{
    UT_GenStub_AddParam(PSP_GetTime, OS_time_t *, LocalTime);

    UT_GenStub_Execute(PSP_GetTime, Basic, UT_DefaultHandler_PSP_GetTime);
}

/*
 * ----------------------------------------------------
 * Generated stub function for PSP_GetTimerLow32Rollover()
 * ----------------------------------------------------
 */
uint32 PSP_GetTimerLow32Rollover(void)
{
    UT_GenStub_SetupReturnBuffer(PSP_GetTimerLow32Rollover, uint32);

    UT_GenStub_Execute(PSP_GetTimerLow32Rollover, Basic, UT_DefaultHandler_PSP_GetTimerLow32Rollover);

    return UT_GenStub_GetReturnValue(PSP_GetTimerLow32Rollover, uint32);
}

/*
 * ----------------------------------------------------
 * Generated stub function for PSP_GetTimerTicksPerSecond()
 * ----------------------------------------------------
 */
uint32 PSP_GetTimerTicksPerSecond(void)
{
    UT_GenStub_SetupReturnBuffer(PSP_GetTimerTicksPerSecond, uint32);

    UT_GenStub_Execute(PSP_GetTimerTicksPerSecond, Basic, UT_DefaultHandler_PSP_GetTimerTicksPerSecond);

    return UT_GenStub_GetReturnValue(PSP_GetTimerTicksPerSecond, uint32);
}

/*
 * ----------------------------------------------------
 * Generated stub function for PSP_Get_Timebase()
 * ----------------------------------------------------
 */
void PSP_Get_Timebase(uint32 *Tbu, uint32 *Tbl)
{
    UT_GenStub_AddParam(PSP_Get_Timebase, uint32 *, Tbu);
    UT_GenStub_AddParam(PSP_Get_Timebase, uint32 *, Tbl);

    UT_GenStub_Execute(PSP_Get_Timebase, Basic, UT_DefaultHandler_PSP_Get_Timebase);
}
