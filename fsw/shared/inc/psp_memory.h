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
**  Author:  A. Cudmore
**
**  Purpose:  This file contains PSP support routine internal prototypes
**            and typedefs. The routines and typedefs are intended for
**            the local PSP routines only.
**
**  Modification History:
**
*/

#ifndef PSP_MEMORY_H
#define PSP_MEMORY_H

/*
** Include Files
*/

#include "common_types.h"
#include "psp_config.h"
#include "psp_exceptionstorage_types.h"

/**
** \brief Memory Table Type
*/
typedef struct
{
    uint32  MemoryType;
    size_t  WordSize;
    cpuaddr StartAddr;
    size_t  Size;
    uint32  Attributes;
} PSP_MemTable_t;

/**
** \brief Memory Block Type
*/
typedef struct
{
    void  *BlockPtr;
    size_t BlockSize;
} PSP_MemoryBlock_t;

/**
** \brief Reserved Memory Map
*/
typedef struct
{
    PSP_ReservedMemoryBootRecord_t *BootPtr;
    PSP_ExceptionStorage_t         *ExceptionStoragePtr;

    PSP_MemoryBlock_t ResetMemory;
    PSP_MemoryBlock_t VolatileDiskMemory;
    PSP_MemoryBlock_t CDSMemory;
    PSP_MemoryBlock_t UserReservedMemory;

    /**
     * \brief The system memory table
     *
     * This is the table used for PSP_MemRangeGet/Set and related ops
     * that allow CFE applications to query the general system memory map.
     */
    PSP_MemTable_t SysMemoryTable[PSP_MEM_TABLE_SIZE];
} PSP_ReservedMemoryMap_t;

/**
 * \brief Initialize the PSP_ReservedMemoryMap global object
 *
 * This must be called by the startup code before the map is accessed.
 */
void PSP_SetupReservedMemoryMap(void);

/*
 * PSP_InitProcessorReservedMemory initializes all of the memory in the
 * BSP that is preserved on a processor reset. The memory includes the
 * Critical Data Store, the ES Reset Area, the Volatile Disk Memory, and
 * the User Reserved Memory.
 *
 * This initializes based on the reset type.  Typically, the information
 * is preserved on a processor reset, and cleared/reinitialized on a power-on
 * reset.
 */
int32 PSP_InitProcessorReservedMemory(uint32 RestartType);

/**
 * \brief Unlink the memory segments within the PSP_ReservedMemoryMap global object
 *
 * This function is only relevant on systems where the objects are implemented
 * as kernel shared memory segments.  The segments will be marked for deletion
 * but the local maps remain usable until the process ends.
 */
void PSP_DeleteProcessorReservedMemory(void);

/*
** External variables
*/

/*
** Map to the reserved memory area(s)
** Contains a pointer to each of the separate memory blocks
*/
extern PSP_ReservedMemoryMap_t PSP_ReservedMemoryMap;

#endif
