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
 *  @file feature_macros.h
 *
 *  @brief define system header feature macros.
 */

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused"

#ifndef FSL_FEATURE_MACROS_H
#define FSL_FEATURE_MACROS_H

#include "platform.h"

#if FSL_PLATFORM_LINUX && !defined(_GNU_SOURCE)
#   define _GNU_SOURCE
#endif

#endif /* FSL_FEATURE_MACROS_H */

#pragma GCC diagnostic pop /* ignored "-Wunused" */
