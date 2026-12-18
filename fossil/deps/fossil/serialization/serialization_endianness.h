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
 *  @file serialization_endianness.h
 *
 *  @brief endianness conversion macros.
 */

#ifndef FSL_SERIALIZATION_ENDIANNESS_H
#define FSL_SERIALIZATION_ENDIANNESS_H

#include "../common/platform.h"

#if FSL_PLATFORM_WIN
#   if defined(_M_IX86) || defined(_M_X64) || defined(_M_ARM) || defined(_M_ARM64)
#       define FSL_LITTLE_ENDIAN 1
#   else
#       error "Unknown CPU Endianness"
#   endif

#   define fsl_bswap_16(x) \
    ((((x) & 0x00ff) << 0x08) | \
     ((x) >> 0x08))
#   define fsl_bswap_32(x) \
    ((((x) & 0x000000ffu) << 0x18) | \
     (((x) & 0x0000ff00u) << 0x08) | \
     (((x) & 0x00ff0000u) >> 0x08) | \
     ((x) >> 0x18))
#   define fsl_bswap_64(x) \
    ((((x) & 0x00000000000000ffull) << 0x38) | \
     (((x) & 0x000000000000ff00ull) << 0x28) | \
     (((x) & 0x0000000000ff0000ull) << 0x18) | \
     (((x) & 0x00000000ff000000ull) << 0x08) | \
     (((x) & 0x000000ff00000000ull) >> 0x08) | \
     (((x) & 0x0000ff0000000000ull) >> 0x18) | \
     (((x) & 0x00ff000000000000ull) >> 0x28) | \
     ((x) >> 0x38))

#elif FSL_PLATFORM_LINUX
#   if defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
#       define FSL_LITTLE_ENDIAN 1
#   elif defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
#       define FSL_BIG_ENDIAN 1
#   else
#       error "Unknown CPU Endianness"
#   endif

#   define fsl_bswap_16(x) \
    ((((x) & 0x00ff) << 0x08) | \
     ((x) >> 0x08))
#   define fsl_bswap_32(x) \
    ((((x) & 0x000000ffu) << 0x18) | \
     (((x) & 0x0000ff00u) << 0x08) | \
     (((x) & 0x00ff0000u) >> 0x08) | \
     ((x) >> 0x18))
#   define fsl_bswap_64(x) \
    ((((x) & 0x00000000000000fful) << 0x38) | \
     (((x) & 0x000000000000ff00ul) << 0x28) | \
     (((x) & 0x0000000000ff0000ul) << 0x18) | \
     (((x) & 0x00000000ff000000ul) << 0x08) | \
     (((x) & 0x000000ff00000000ul) >> 0x08) | \
     (((x) & 0x0000ff0000000000ul) >> 0x18) | \
     (((x) & 0x00ff000000000000ul) >> 0x28) | \
     ((x) >> 0x38))

#endif /* FSL_PLATFORM_ENDIANNESS */

#define fsl_htobe8(x) (x)
#define fsl_htole8(x) (x)
#define fsl_be8toh(x) (x)
#define fsl_le8toh(x) (x)

#if FSL_LITTLE_ENDIAN
#   define fsl_htobe16(x) fsl_bswap_16(x)
#   define fsl_htole16(x) (x)
#   define fsl_be16toh(x) fsl_bswap_16(x)
#   define fsl_le16toh(x) (x)

#   define fsl_htobe32(x) fsl_bswap_32(x)
#   define fsl_htole32(x) (x)
#   define fsl_be32toh(x) fsl_bswap_32(x)
#   define fsl_le32toh(x) (x)

#   define fsl_htobe64(x) fsl_bswap_64(x)
#   define fsl_htole64(x) (x)
#   define fsl_be64toh(x) fsl_bswap_64(x)
#   define fsl_le64toh(x) (x)
#elif FSL_BIG_ENDIAN
#   define fsl_htobe16(x) (x)
#   define fsl_htole16(x) fsl_bswap_16(x)
#   define fsl_be16toh(x) (x)
#   define fsl_le16toh(x) fsl_bswap_16(x)

#   define fsl_htobe32(x) (x)
#   define fsl_htole32(x) fsl_bswap_32(x)
#   define fsl_be32toh(x) (x)
#   define fsl_le32toh(x) fsl_bswap_32(x)

#   define fsl_htobe64(x) (x)
#   define fsl_htole64(x) fsl_bswap_64(x)
#   define fsl_be64toh(x) (x)
#   define fsl_le64toh(x) fsl_bswap_64(x)
#endif /* FSL_ENDIAN */

#endif /* FSL_SERIALIZATION_ENDIANNESS_H */
