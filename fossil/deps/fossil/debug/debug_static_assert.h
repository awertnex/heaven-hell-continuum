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
 *  @file debug_static_assert.h
 *
 *  @brief compile time assertions.
 */

#ifndef FSL_DEBUG_STATIC_ASSERT_H
#define FSL_DEBUG_STATIC_ASSERT_H

/**
 *  @brief static assertion that's always defined.
 */
#define FSL_STATIC_ASSERT(condition, name) \
    typedef char static_assert_##name[(condition) ? 1 : -1]

#ifdef FSL_DEBUG_DISABLE_DEBUG_STATIC_ASSERTIONS
/**
 *  @brief static assertion that can be turned off at compile time.
 */
#   define FSL_DEBUG_STATIC_ASSERT(condition, name)
#else
/**
 *  @brief static assertion that can be turned off at compile time.
 */
#   define FSL_DEBUG_STATIC_ASSERT FSL_STATIC_ASSERT
#endif /* FSL_DEBUG_DISABLE_DEBUG_STATIC_ASSERTIONS */

#endif /* FSL_DEBUG_STATIC_ASSERT_H */
