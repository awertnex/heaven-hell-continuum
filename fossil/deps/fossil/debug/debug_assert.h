/**
 *  Copyright 2026 Lily Awertnex
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

/**
 *  @file debug_assert.h
 *
 *  @brief runtime assertions and debug break points.
 */

#ifndef FSL_DEBUG_ASSERT_H
#define FSL_DEBUG_ASSERT_H

#include "../common/api.h"
#include "../common/types.h"

/* always define fsl_debug_break() in case it is ever needed outside assertions
 * (i.e fatal log errors) */
#if defined(__has_builtin) && !defined(__ibmxl__)
#   if __has_builtin(__builtin_debugtrap)
#       define fsl_debug_break() __builtin_debugtrap()
#   elif __has_builtin(__debugbreak)
#       define fsl_debug_break() __debugbreak()
#   endif
#endif

/* if not setup, try the old way */
#if !defined(fsl_debug_break)
#   if defined(__clang__) || defined(__gcc__)

/**
 *  brief cause a debug breakpoint to be hit.
 */
#       define fsl_debug_break() __builtin_trap()

#   elif defined(_MSC_VER)
#       include <intrin.h>

/**
 *  @brief cause a debug breakpoint to be hit.
 */
#       define fsl_debug_break() __debugbreak()

#   else
/* fall back to x86/x86_64 */
#       define fsl_debug_break() __asm__("int $3")
#   endif
#endif

#ifdef FSL_DEBUG_DISABLE_ASSERTIONS
#   define FSL_ASSERT(expression)
#   define FSL_ASSERT_MSG(expression, message)
#else /* FSL_DEBUG_DISABLE_ASSERTIONS */
/**
 *  @brief assert expression to be true, and log failure if not.
 *
 *  @param expression expression to be evaluated.
 */
#   define FSL_ASSERT(expression) \
        { \
            if (expression) {} \
            else \
            { \
                assert_log_func(#expression, "", __FILE__, __LINE__); \
                fsl_debug_break(); \
            } \
        }

/**
 *  @brief assert expression to be true, and log failure if not.
 *
 *  allows the user to specify a message to accompany the failure.
 *
 *  @param expression expression to be evaluated.
 *  @param message message to be reported along with the assertion failure.
 */
#   define FSL_ASSERT_MSG(expression, message) \
        { \
            if (expression) {} \
            else \
            { \
                assert_log_func(#expression, message, __FILE__, __LINE__); \
                fsl_debug_break(); \
            } \
        }
#endif /* FSL_DEBUG_DISABLE_ASSERTIONS */

/**
 *  @brief report an assertion failure. note that this is not the assertion
 *  itself, just a reporting of an assertion failure that has already occurred.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param expression expression to be reported.
 *  @param message custom message to be reported, if provided.
 *
 *  @remark @ref fsl_logger_stringf() can be used to create a temporary static
 *  formatted string for the log message.
 */
FSLAPI void assert_log_func(const str *expression, const str *message,
        const str *src_file, u64 line);

#endif /* FSL_DEBUG_ASSERT_H */
