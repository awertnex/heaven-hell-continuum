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
 *  @file platform.h
 *
 *  @brief platform detection macros, nothing more.
 */

#ifndef FSL_PLATFORM_H
#define FSL_PLATFORM_H

#if defined(WIN32) || defined(_WIN32) || defined(__CYGWIN__) || defined(__MINGW32__)
#   ifndef _WIN64
#       error "64-bit is Required on Windows"
#   endif /* _WIN64 */
#   define FSL_PLATFORM_WIN 1
#   define FSL_PLATFORM_SUFFIX_U64 llu
#   define FSL_PLATFORM_SUFFIX_I64 ll
#   define FSL_PRIU64 "llu"
#   define FSL_PRID64 "lld"
#   define FSL_PRIX64 "llx"
#elif defined(__linux__) || defined(__linux)
#   define FSL_PLATFORM_LINUX 1
#   define FSL_PLATFORM_SUFFIX_U64 lu
#   define FSL_PLATFORM_SUFFIX_I64 l
#   define FSL_PRIU64 "lu"
#   define FSL_PRID64 "ld"
#   define FSL_PRIX64 "lx"
#else
#   error "Unknown Platform"
#endif /* FSL_PLATFORM */

#endif /* FSL_PLATFORM_H */
