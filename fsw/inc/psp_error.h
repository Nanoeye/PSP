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

#ifndef PSP_ERROR_H
#define PSP_ERROR_H

/**
 * \file
 * \brief cFE PSP Error header
 */

#include "common_types.h"

/**
 * \brief PSP Status type for readability and potentially type safety
 */
typedef int32 PSP_Status_t;

/**
 * \brief PSP Status macro for literal
 */
#define PSP_STATUS_C(X) ((PSP_Status_t)(X))

/**
 * \brief PSP Status converted to string length limit
 *
 * Used for sizing PSP_StatusString_t intended for use in printing PSP_Status_t values
 * Sized for %ld (LONG_MIN) including NULL
 */
#define PSP_STATUS_STRING_LENGTH 12

/**
 * @brief For the @ref PSP_StatusToString() function, to ensure
 * everyone is making an array of the same length.
 */
typedef char PSP_StatusString_t[PSP_STATUS_STRING_LENGTH];

/**
 * @brief Convert status to a string
 *
 * @param[in] status Status value to convert
 * @param[out] status_string Buffer to store status converted to string
 *
 * @return Passed in string pointer
 */
char *PSP_StatusToString(PSP_Status_t status, PSP_StatusString_t *status_string);

/*
 * Error and return codes
 */
#define PSP_SUCCESS                  (PSP_STATUS_C(0))
#define PSP_ERROR                    (PSP_STATUS_C(-1))
#define PSP_INVALID_POINTER          (PSP_STATUS_C(-2))
#define PSP_ERROR_ADDRESS_MISALIGNED (PSP_STATUS_C(-3))
#define PSP_ERROR_TIMEOUT            (PSP_STATUS_C(-4))
#define PSP_INVALID_INT_NUM          (PSP_STATUS_C(-5))
#define PSP_INVALID_MEM_ADDR         (PSP_STATUS_C(-21))
#define PSP_INVALID_MEM_TYPE         (PSP_STATUS_C(-22))
#define PSP_INVALID_MEM_RANGE        (PSP_STATUS_C(-23))
#define PSP_INVALID_MEM_WORDSIZE     (PSP_STATUS_C(-24))
#define PSP_INVALID_MEM_SIZE         (PSP_STATUS_C(-25))
#define PSP_INVALID_MEM_ATTR         (PSP_STATUS_C(-26))
#define PSP_ERROR_NOT_IMPLEMENTED    (PSP_STATUS_C(-27))
#define PSP_INVALID_MODULE_NAME      (PSP_STATUS_C(-28))
#define PSP_INVALID_MODULE_ID        (PSP_STATUS_C(-29))
#define PSP_NO_EXCEPTION_DATA        (PSP_STATUS_C(-30))

#endif /* PSP_ERROR_H */
