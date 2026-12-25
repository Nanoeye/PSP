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

/*
 *
 *    Copyright (c) 2020, United States government as represented by the
 *    administrator of the National Aeronautics Space Administration.
 *    All rights reserved. This software was created at NASA Goddard
 *    Space Flight Center pursuant to government contracts.
 *
 *    This is governed by the NASA Open Source Agreement and may be used,
 *    distributed and modified only according to the terms of that agreement.
 *
 */

/**
 * \file
 * \ingroup  vxworks
 */

#include "utassert.h"
#include "utstubs.h"

#include "ut-adaptor-memrange.h"
#include "psp_memrange_api.h"

void Test_PSP_MemValidateRange(void)
{
    /* Test Case For:
     * int32 PSP_MemValidateRange(cpuaddr Address, size_t Size, uint32 MemoryType)
     */
    UT_ClearMemRangeTable();

    UtAssert_INT32_EQ(PSP_MemValidateRange(0, 32, 0), PSP_INVALID_MEM_TYPE);
    UtAssert_INT32_EQ(PSP_MemValidateRange(-1, 32, PSP_MEM_RAM), PSP_INVALID_MEM_RANGE);
    UtAssert_INT32_EQ(PSP_MemValidateRange(0, 32, PSP_MEM_RAM), PSP_INVALID_MEM_ADDR);
    UtAssert_INT32_EQ(PSP_MemValidateRange(0, 32, PSP_MEM_EEPROM), PSP_INVALID_MEM_ADDR);
    UtAssert_INT32_EQ(PSP_MemValidateRange(0, 32, PSP_MEM_ANY), PSP_INVALID_MEM_ADDR);

    UT_SetupMemRangeTable(1, PSP_MEM_RAM, 0, 0x1000, 4);
    UT_SetupMemRangeTable(2, PSP_MEM_INVALID, 0x1000, 0x1000, 4);
    UT_SetupMemRangeTable(3, PSP_MEM_EEPROM, 0x2000, 0x1000, 4);
    UtAssert_INT32_EQ(PSP_MemValidateRange(0, 0x100, PSP_MEM_RAM), PSP_SUCCESS);
    UtAssert_INT32_EQ(PSP_MemValidateRange(0x100, 0x100, PSP_MEM_ANY), PSP_SUCCESS);
    UtAssert_INT32_EQ(PSP_MemValidateRange(0x200, 0x100, PSP_MEM_EEPROM), PSP_INVALID_MEM_ADDR);
    UtAssert_INT32_EQ(PSP_MemValidateRange(0x2000, 0x100, PSP_MEM_RAM), PSP_INVALID_MEM_ADDR);
    UtAssert_INT32_EQ(PSP_MemValidateRange(0x2000, 0x100, PSP_MEM_EEPROM), PSP_SUCCESS);
    UtAssert_INT32_EQ(PSP_MemValidateRange(0x1000, 0x100, PSP_MEM_RAM), PSP_INVALID_MEM_ADDR);

    /* Validate a range that crosses from one region into another */
    UtAssert_INT32_EQ(PSP_MemValidateRange(0x800, 0x1000, PSP_MEM_RAM), PSP_INVALID_MEM_ADDR);
}

void Test_PSP_MemRanges(void)
{
    /* Test Case For:
     * uint32 PSP_MemRanges(void)
     */
    UtAssert_UINT32_EQ(PSP_MemRanges(), UT_Get_MemRange_MaxEntries());
}

void Test_PSP_MemRangeSet(void)
{
    /* Test Case For:
     * int32 PSP_MemRangeSet(uint32 RangeNum, uint32 MemoryType, cpuaddr StartAddr, size_t Size, size_t WordSize,
     * uint32 Attributes)
     */
    UT_ClearMemRangeTable();
    UtAssert_INT32_EQ(PSP_MemRangeSet(UINT32_MAX, PSP_MEM_RAM, 0, 32, 1, 0), PSP_INVALID_MEM_RANGE);
    UtAssert_INT32_EQ(PSP_MemRangeSet(0, 0, 0, 32, 1, 0), PSP_INVALID_MEM_TYPE);
    UtAssert_INT32_EQ(PSP_MemRangeSet(0, PSP_MEM_RAM, 0, 32, 1, 0), PSP_INVALID_MEM_ATTR);
    UtAssert_INT32_EQ(PSP_MemRangeSet(0, PSP_MEM_RAM, 0, 32, 2, PSP_MEM_ATTR_READWRITE), PSP_SUCCESS);
    UtAssert_INT32_EQ(PSP_MemRangeSet(0, PSP_MEM_RAM, 0, 32, 4, PSP_MEM_ATTR_READWRITE), PSP_SUCCESS);
    UtAssert_INT32_EQ(PSP_MemRangeSet(0, PSP_MEM_RAM, 0, 32, 8, PSP_MEM_ATTR_READWRITE),
                      PSP_INVALID_MEM_WORDSIZE);

    UtAssert_INT32_EQ(PSP_MemRangeSet(0, PSP_MEM_EEPROM, 32, 32, 4, PSP_MEM_ATTR_WRITE), PSP_SUCCESS);
    UtAssert_INT32_EQ(PSP_MemRangeSet(0, PSP_MEM_EEPROM, 32, 32, 4, PSP_MEM_ATTR_READ), PSP_SUCCESS);
}

void Test_PSP_MemRangeGet(void)
{
    /* Test Case For:
     * int32 PSP_MemRangeGet(uint32 RangeNum, uint32 *MemoryType, cpuaddr *StartAddr, size_t *Size, size_t
     * *WordSize, uint32 *Attributes)
     */
    uint32  MemType;
    cpuaddr StartAddr;
    size_t  MemSize;
    size_t  WordSize;
    uint32  Attribs;

    UT_ClearMemRangeTable();
    UtAssert_INT32_EQ(PSP_MemRangeGet(UINT32_MAX, &MemType, &StartAddr, &MemSize, &WordSize, &Attribs),
                      PSP_INVALID_MEM_RANGE);
    UtAssert_INT32_EQ(PSP_MemRangeGet(0, NULL, &StartAddr, &MemSize, &WordSize, &Attribs), PSP_INVALID_POINTER);
    UtAssert_INT32_EQ(PSP_MemRangeGet(0, &MemType, NULL, &MemSize, &WordSize, &Attribs), PSP_INVALID_POINTER);
    UtAssert_INT32_EQ(PSP_MemRangeGet(0, &MemType, &StartAddr, NULL, &WordSize, &Attribs), PSP_INVALID_POINTER);
    UtAssert_INT32_EQ(PSP_MemRangeGet(0, &MemType, &StartAddr, &MemSize, NULL, &Attribs), PSP_INVALID_POINTER);
    UtAssert_INT32_EQ(PSP_MemRangeGet(0, &MemType, &StartAddr, &MemSize, &WordSize, NULL), PSP_INVALID_POINTER);
    UtAssert_INT32_EQ(PSP_MemRangeGet(0, &MemType, &StartAddr, &MemSize, &WordSize, &Attribs), PSP_SUCCESS);
}
