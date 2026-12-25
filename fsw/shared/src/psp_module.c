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
 * Header file for modular PSP code
 */

#include <stdio.h>
#include <string.h>
#include "osapi.h"

#include "psp_module.h"

/**
 ** \brief CFE PSP Module Base and Index
 **
 ** When using an OSAL that also supports "opaque object ids", choose values here
 ** that will fit in with the OSAL object ID values and not overlap anything.
 */
#ifdef OS_OBJECT_TYPE_USER
#define PSP_MODULE_BASE       ((OS_OBJECT_TYPE_USER + 0x100) << OS_OBJECT_TYPE_SHIFT)
#define PSP_MODULE_INDEX_MASK OS_OBJECT_INDEX_MASK
#else
#define PSP_MODULE_BASE       0x01100000
#define PSP_MODULE_INDEX_MASK 0xFFFF
#endif

/**
 ** \brief Based ID for Modules
 **
 ** \par Description:
 ** Internal/base modules typically should not be the subject
 ** of a call to PSP_Module_FindByName or GetAPI,
 ** so they are assigned IDs at the END of the space,
 ** this makes them unique but they are otherwise not used
 */
#define PSP_INTERNAL_MODULE_BASE ((PSP_MODULE_BASE | PSP_MODULE_INDEX_MASK) & ~PSP_MODULE_STD_MASK)

/**
 ** \brief Reserve the last 256 entries for base modules
 */
#define PSP_MODULE_STD_MASK 0xFF

/*
 * Internal/base modules typically should not be the subject
 * of a call to PSP_Module_FindByName or GetAPI,
 * so they are assigned IDs at the END of the space,
 * this makes them unique but they are otherwise not used
 *
 * Reserve the last 256 entries for base modules
 */
#define PSP_INTERNAL_MODULE_BASE ((PSP_MODULE_BASE | PSP_MODULE_INDEX_MASK) & ~PSP_MODULE_STD_MASK)

/**
 * \brief Lists of all modules linked into PSP
 */
PSP_ModuleListGlobal_t PSP_MODULE_LIST_GLOBAL;

/***************************************************
 *
 * Helper function to initialize a list of modules (not externally called)
 * Returns the number of modules initialized
 */
void PSP_ModuleInitList(PSP_ModuleListWrapper_t *WrapPtr, uint32 BaseId, CFE_StaticModuleLoadEntry_t *ListPtr)
{
    CFE_StaticModuleLoadEntry_t *Entry;
    PSP_ModuleApi_t         *ApiPtr;
    uint32                       ModuleCount;
    uint32                       ModuleId;

    /*
     * Call the init function for all statically linked modules
     */
    Entry       = ListPtr;
    ModuleCount = 0;
    if (Entry != NULL)
    {
        while (Entry->Name != NULL)
        {
            ApiPtr   = (PSP_ModuleApi_t *)Entry->Api;
            ModuleId = BaseId + ModuleCount;
            if ((uint32)ApiPtr->ModuleType != PSP_MODULE_TYPE_INVALID && ApiPtr->Init != NULL)
            {
                printf("PSP: initializing module \'%s\' with ID %08lx\n", Entry->Name, (unsigned long)ModuleId);
                (*ApiPtr->Init)(ModuleId);
            }
            ++Entry;
            ++ModuleCount;
        }
    }

    WrapPtr->BasePtr = ListPtr;
    WrapPtr->ListLen = ModuleCount;
    WrapPtr->BaseId  = BaseId;

    return;
}

/**********************************************************
 *
 * Function: PSP_ModuleInit
 *
 * Description: See function declaration for info
 *
 *********************************************************/
void PSP_ModuleInit(void)
{
    /* First initialize the fixed set of modules for this PSP */
    PSP_ModuleInitList(&PSP_MODULE_LIST_GLOBAL.Std, PSP_INTERNAL_MODULE_BASE, PSP_BASE_MODULE_LIST);

    /* Then initialize any user-selected extension modules */
    PSP_ModuleInitList(&PSP_MODULE_LIST_GLOBAL.Ext, PSP_MODULE_BASE, GLOBAL_CONFIGDATA.PspModuleList);
}

/**********************************************************
 *
 * Function: PSP_Module_LookupTableEntry
 *
 * Description: See function declaration for info
 *
 *********************************************************/
PSP_ModuleApi_t *PSP_Module_LookupTableEntry(const PSP_ModuleListWrapper_t *WrapPtr, uint32 Index)
{
    if (Index >= WrapPtr->ListLen)
    {
        return NULL;
    }

    return (PSP_ModuleApi_t *)WrapPtr->BasePtr[Index].Api;
}

/**********************************************************
 *
 * Function: PSP_Module_GetAPIEntry
 *
 * Description: See function declaration for info
 *
 *********************************************************/
int32 PSP_Module_GetAPIEntry(uint32 PspModuleId, PSP_ModuleApi_t **API)
{
    int32  Result;
    uint32 LocalId;

    Result = PSP_INVALID_MODULE_ID;

    /* Last 256 enteries are for standard modules */
    if ((PspModuleId & ~PSP_MODULE_STD_MASK) == PSP_MODULE_LIST_GLOBAL.Std.BaseId)
    {
        LocalId = PspModuleId & PSP_MODULE_STD_MASK;
        *API    = PSP_Module_LookupTableEntry(&PSP_MODULE_LIST_GLOBAL.Std, LocalId);
    }
    else if ((PspModuleId & ~PSP_MODULE_INDEX_MASK) == PSP_MODULE_LIST_GLOBAL.Ext.BaseId)
    {
        LocalId = PspModuleId & PSP_MODULE_INDEX_MASK;
        *API    = PSP_Module_LookupTableEntry(&PSP_MODULE_LIST_GLOBAL.Ext, LocalId);
    }
    else
    {
        *API = NULL;
    }

    if (*API != NULL)
    {
        Result = PSP_SUCCESS;
    }

    return Result;
}

/**********************************************************
 *
 * Function: PSP_Module_SearchNameInList
 *
 * Description: See function declaration for info
 *
 *********************************************************/
uint32 PSP_Module_SearchNameInList(const PSP_ModuleListWrapper_t *WrapPtr, const char *ModuleName)
{
    CFE_StaticModuleLoadEntry_t *Entry;
    uint32                       ResultId;
    size_t                       i;

    Entry    = WrapPtr->BasePtr;
    ResultId = 0;
    i        = 0;

    while (i < WrapPtr->ListLen)
    {
        if (strcmp(Entry->Name, ModuleName) == 0)
        {
            ResultId = WrapPtr->BaseId | (i & PSP_MODULE_INDEX_MASK);
            break;
        }

        ++Entry;
        ++i;
    }

    return ResultId;
}

/**********************************************************
 *
 * Function: PSP_Module_FindByName
 *
 * Description: See function declaration for info
 *
 *********************************************************/
int32 PSP_Module_FindByName(const char *ModuleName, uint32 *PspModuleId)
{
    int32  Result;
    uint32 CheckId;

    /* Check global list */
    CheckId = PSP_Module_SearchNameInList(&PSP_MODULE_LIST_GLOBAL.Ext, ModuleName);
    if (CheckId == 0)
    {
        CheckId = PSP_Module_SearchNameInList(&PSP_MODULE_LIST_GLOBAL.Std, ModuleName);
    }

    if (CheckId != 0)
    {
        Result = PSP_SUCCESS;
    }
    else
    {
        Result = PSP_INVALID_MODULE_NAME;
    }

    *PspModuleId = CheckId;

    return Result;
}
