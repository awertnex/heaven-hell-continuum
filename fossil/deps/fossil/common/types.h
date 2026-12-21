/**
 *  Copyright 2026 Lily Awertnex
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

/**
 *  @file types.h
 *
 *  @brief engine's data types.
 */

#ifndef FSL_TYPES_H
#define FSL_TYPES_H

#include "platform.h"

#include "../debug/debug_static_assert.h"

#include <float.h>

#if FSL_PLATFORM_WIN
typedef unsigned long long fsl_u64;
typedef signed long long fsl_i64;
#elif FSL_PLATFORM_LINUX
typedef unsigned long fsl_u64;
typedef signed long fsl_i64;
#endif /* FSL_PLATFORM */

#ifndef NULL
#   define NULL ((void*)0)
#endif /* NULL */

#ifndef TRUE
#   define TRUE 1
#endif /* TRUE */

#ifndef FALSE
#   define FALSE 0
#endif /* FALSE */

/* ---- data types ---------------------------------------------------------- */

typedef unsigned char       u8;
typedef unsigned short      u16;
typedef unsigned int        u32;
typedef fsl_u64             u64;
typedef signed char         i8;
typedef signed short        i16;
typedef signed int          i32;
typedef fsl_i64             i64;
typedef float               f32;
typedef double              f64;
typedef char                str;
typedef u8                  b8;
typedef u32                 b32;

FSL_STATIC_ASSERT(sizeof(u8) == 1, expected_u8_to_be_1_byte);
FSL_STATIC_ASSERT(sizeof(u16) == 2, expected_u16_to_be_2_bytes);
FSL_STATIC_ASSERT(sizeof(u32) == 4, expected_u32_to_be_4_bytes);
FSL_STATIC_ASSERT(sizeof(u64) == 8, expected_u64_to_be_8_bytes);
FSL_STATIC_ASSERT(sizeof(i8) == 1, expected_i8_to_be_1_byte);
FSL_STATIC_ASSERT(sizeof(i16) == 2, expected_i16_to_be_2_bytes);
FSL_STATIC_ASSERT(sizeof(i32) == 4, expected_i32_to_be_4_bytes);
FSL_STATIC_ASSERT(sizeof(i64) == 8, expected_i64_to_be_8_bytes);
FSL_STATIC_ASSERT(sizeof(f32) == 4, expected_f32_to_be_4_bytes);
FSL_STATIC_ASSERT(sizeof(f64) == 8, expected_f64_to_be_8_bytes);
FSL_STATIC_ASSERT(sizeof(b8) == 1, expected_b8_to_be_1_byte);
FSL_STATIC_ASSERT(sizeof(b32) == 4, expected_b32_to_be_4_bytes);

/*  ensure 'IEEE 754' floating point standard */
FSL_STATIC_ASSERT(FLT_RADIX == 2, expected_f32_to_be_binary);
FSL_STATIC_ASSERT(FLT_MANT_DIG == 24, expected_f64_to_be_binary32);
FSL_STATIC_ASSERT(DBL_MANT_DIG == 53, dexpected_f64_to_be_binary64);
FSL_STATIC_ASSERT(DBL_MAX_EXP == 1024, expected_f64_to_be_binary64);

typedef enum fsl_data_type
{
    FSL_DATA_TYPE_U8,
    FSL_DATA_TYPE_U16,
    FSL_DATA_TYPE_U32,
    FSL_DATA_TYPE_U64,
    FSL_DATA_TYPE_I8,
    FSL_DATA_TYPE_I16,
    FSL_DATA_TYPE_I32,
    FSL_DATA_TYPE_I64,
    FSL_DATA_TYPE_F32,
    FSL_DATA_TYPE_F64
} fsl_data_type;

/**
 *  @brief usually size of each index in an array, or total bytes for a single datum.
 */
typedef u64         fsl_size;

/**
 *  @brief usually number of indices in an array, or total bytes for a single datum.
 */
typedef u64         fsl_len;

/**
 *  @brief raw data capacity, in bytes.
 */
typedef u64         fsl_cap;

/**
 *  @brief relative or absolute file system path.
 */
typedef str         fsl_fs_path;

typedef struct fsl_array
{
    u64 cursor;     /* current usage, in bytes */
    fsl_cap cap;    /* current capacity of `buf`, in bytes */
    void *buf;      /* raw data */
} fsl_array;

typedef struct fsl_buf
{
    void **i;       /* members of `buf` */
    void *buf;      /* raw data */
    fsl_size size;  /* size of each member, in bytes */
    fsl_len memb;   /* number of `i` members */
    u64 cursor;     /* for iteration, optional */
    b8 loaded;
} fsl_buf;

typedef struct fsl_key_value
{
    b8 loaded;
    void **key;     /* members of `buf_key` */
    void **val;     /* members of `buf_val` */
    void *buf_key;  /* raw data */
    void *buf_val;  /* raw data */
    fsl_len memb;   /* number of members */
    u64 size_key;   /* size of each key, in bytes */
    u64 size_val;   /* size of each val, in bytes */
} fsl_key_value;

#endif /* FSL_TYPES_H */
