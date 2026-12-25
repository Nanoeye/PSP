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

#include "coveragetest-psp-pc-rtems.h"

#include "psp.h"

extern uint32 PSP_WatchdogValue;

/* Placeholder coverage test */
void Test_PSP_WatchdogInit(void)
{
    PSP_WatchdogInit();
}

/* Placeholder coverage test */
void Test_PSP_WatchdogEnable(void)
{
    PSP_WatchdogEnable();
}

/* Placeholder coverage test */
void Test_PSP_WatchdogDisable(void)
{
    PSP_WatchdogDisable();
}

/* Placeholder coverage test */
void Test_PSP_WatchdogService(void)
{
    PSP_WatchdogService();
}

void Test_PSP_WatchdogGet(void)
{
    UtAssert_INT32_EQ(PSP_WatchdogGet(), PSP_WatchdogValue);
}

void Test_PSP_WatchdogSet(void)
{
    uint32 WatchdogValueToSet = 42;

    PSP_WatchdogSet(WatchdogValueToSet);
    UtAssert_INT32_EQ(PSP_WatchdogValue, WatchdogValueToSet);
}
