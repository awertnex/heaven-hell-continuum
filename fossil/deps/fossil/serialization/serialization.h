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
 *  @file serialization.h
 *
 *  @brief write data to and read data from buffers in an explicit byte-order or
 *  ignoring byte-order.
 */

#ifndef FSL_SERIALIZATION_H
#define FSL_SERIALIZATION_H

#include "../common/api.h"
#include "../common/types.h"

/**
 *  @brief write an unsigned 8-bit integer into a buffer.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_data_u8(void *dst, u8 src);

/**
 *  @brief write a signed 8-bit integer into a buffer.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_data_i8(void *dst, i8 src);

/**
 *  @brief write an unsigned 16-bit integer into a buffer.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_data_u16(void *dst, u16 src);

/**
 *  @brief write a signed 16-bit integer into a buffer.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_data_i16(void *dst, i16 src);

/**
 *  @brief write an unsigned 32-bit integer into a buffer.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_data_u32(void *dst, u32 src);

/**
 *  @brief write a signed 32-bit integer into a buffer.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_data_i32(void *dst, i32 src);

/**
 *  @brief write a 32-bit float into a buffer.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_data_f32(void *dst, f32 src);

/**
 *  @brief write an unsigned 64-bit integer into a buffer.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_data_u64(void *dst, u64 src);

/**
 *  @brief write a signed 64-bit integer into a buffer.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_data_i64(void *dst, i64 src);

/**
 *  @brief write a 64-bit float into a buffer.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_data_f64(void *dst, f64 src);

/**
 *  @brief write an unsigned 8-bit integer buffer into a buffer.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_data_buf_u8(void *dst, const void *src, u64 len);

/**
 *  @brief write a signed 8-bit integer buffer into a buffer.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_data_buf_i8(void *dst, const void *src, u64 len);

/**
 *  @brief write an unsigned 16-bit integer buffer into a buffer.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_data_buf_u16(void *dst, const void *src, u64 len);

/**
 *  @brief write a signed 16-bit integer buffer into a buffer.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_data_buf_i16(void *dst, const void *src, u64 len);

/**
 *  @brief write an unsigned 32-bit integer buffer into a buffer.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_data_buf_u32(void *dst, const void *src, u64 len);

/**
 *  @brief write a signed 32-bit integer buffer into a buffer.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_data_buf_i32(void *dst, const void *src, u64 len);

/**
 *  @brief write a 32-bit float buffer into a buffer.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_data_buf_f32(void *dst, const void *src, u64 len);

/**
 *  @brief write an unsigned 64-bit integer buffer into a buffer.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_data_buf_u64(void *dst, const void *src, u64 len);

/**
 *  @brief write a signed 64-bit integer buffer into a buffer.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_data_buf_i64(void *dst, const void *src, u64 len);

/**
 *  @brief write a 64-bit float buffer into a buffer.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_data_buf_f64(void *dst, const void *src, u64 len);

/**
 *  @brief write an unsigned 8-bit integer into a buffer, in little-endian
 *  byte-order.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_le_u8(void *dst, u8 src);

/**
 *  @brief write a signed 8-bit integer into a buffer, in little-endian
 *  byte-order.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_le_i8(void *dst, i8 src);

/**
 *  @brief write an unsigned 16-bit integer into a buffer, in little-endian
 *  byte-order.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_le_u16(void *dst, u16 src);

/**
 *  @brief write a signed 16-bit integer into a buffer, in little-endian
 *  byte-order.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_le_i16(void *dst, i16 src);

/**
 *  @brief write an unsigned 32-bit integer into a buffer, in little-endian
 *  byte-order.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_le_u32(void *dst, u32 src);

/**
 *  @brief write a signed 32-bit integer into a buffer, in little-endian
 *  byte-order.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_le_i32(void *dst, i32 src);

/**
 *  @brief write a 32-bit float into a buffer, in little-endian byte-order.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_le_f32(void *dst, f32 src);

/**
 *  @brief write an unsigned 64-bit integer into a buffer, in little-endian
 *  byte-order.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_le_u64(void *dst, u64 src);

/**
 *  @brief write a signed 64-bit integer into a buffer, in little-endian
 *  byte-order.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_le_i64(void *dst, i64 src);

/**
 *  @brief write a 64-bit float into a buffer, in little-endian byte-order.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_le_f64(void *dst, f64 src);

/**
 *  @brief write an unsigned 8-bit integer buffer into a buffer, in
 *  little-endian byte-order.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_le_buf_u8(void *dst, const void *src, u64 len);

/**
 *  @brief write a signed 8-bit integer buffer into a buffer, in little-endian
 *  byte-order.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_le_buf_i8(void *dst, const void *src, u64 len);

/**
 *  @brief write an unsigned 16-bit integer buffer into a buffer, in
 *  little-endian byte-order.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_le_buf_u16(void *dst, const void *src, u64 len);

/**
 *  @brief write a signed 16-bit integer buffer into a buffer, in little-endian
 *  byte-order.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_le_buf_i16(void *dst, const void *src, u64 len);

/**
 *  @brief write an unsigned 32-bit integer buffer into a buffer, in
 *  little-endian byte-order.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_le_buf_u32(void *dst, const void *src, u64 len);

/**
 *  @brief write a signed 32-bit integer buffer into a buffer, in little-endian
 *  byte-order.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_le_buf_i32(void *dst, const void *src, u64 len);

/**
 *  @brief write a 32-bit float buffer into a buffer, in little-endian
 *  byte-order.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_le_buf_f32(void *dst, const void *src, u64 len);

/**
 *  @brief write an unsigned 64-bit integer buffer into a buffer, in
 *  little-endian byte-order.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_le_buf_u64(void *dst, const void *src, u64 len);

/**
 *  @brief write a signed 64-bit integer buffer into a buffer, in little-endian
 *  byte-order.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_le_buf_i64(void *dst, const void *src, u64 len);

/**
 *  @brief write a 64-bit float buffer into a buffer, in little-endian
 *  byte-order.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_le_buf_f64(void *dst, const void *src, u64 len);

/**
 *  @brief write an unsigned 8-bit integer into a buffer, in big-endian
 *  byte-order.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_be_u8(void *dst, u8 src);

/**
 *  @brief write a signed 8-bit integer into a buffer, in big-endian byte-order.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_be_i8(void *dst, i8 src);

/**
 *  @brief write an unsigned 16-bit integer into a buffer, in big-endian
 *  byte-order.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_be_u16(void *dst, u16 src);

/**
 *  @brief write a signed 16-bit integer into a buffer, in big-endian
 *  byte-order.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_be_i16(void *dst, i16 src);

/**
 *  @brief write an unsigned 32-bit integer into a buffer, in big-endian
 *  byte-order.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_be_u32(void *dst, u32 src);

/**
 *  @brief write a signed 32-bit integer into a buffer, in big-endian
 *  byte-order.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_be_i32(void *dst, i32 src);

/**
 *  @brief write a 32-bit float into a buffer, in big-endian byte-order.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_be_f32(void *dst, f32 src);

/**
 *  @brief write an unsigned 64-bit integer into a buffer, in big-endian
 *  byte-order.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_be_u64(void *dst, u64 src);

/**
 *  @brief write a signed 64-bit integer into a buffer, in big-endian
 *  byte-order.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_be_i64(void *dst, i64 src);

/**
 *  @brief write a 64-bit float into a buffer, in big-endian byte-order.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_be_f64(void *dst, f64 src);

/**
 *  @brief write an unsigned 8-bit integer buffer into a buffer, in big-endian
 *  byte-order.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_be_buf_u8(void *dst, const void *src, u64 len);

/**
 *  @brief write a signed 8-bit integer buffer into a buffer, in big-endian
 *  byte-order.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_be_buf_i8(void *dst, const void *src, u64 len);

/**
 *  @brief write an unsigned 16-bit integer buffer into a buffer, in big-endian
 *  byte-order.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_be_buf_u16(void *dst, const void *src, u64 len);

/**
 *  @brief write a signed 16-bit integer buffer into a buffer, in big-endian
 *  byte-order.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_be_buf_i16(void *dst, const void *src, u64 len);

/**
 *  @brief write an unsigned 32-bit integer buffer into a buffer, in big-endian
 *  byte-order.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_be_buf_u32(void *dst, const void *src, u64 len);

/**
 *  @brief write a signed 32-bit integer buffer into a buffer, in big-endian
 *  byte-order.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_be_buf_i32(void *dst, const void *src, u64 len);

/**
 *  @brief write a 32-bit float buffer into a buffer, in big-endian byte-order.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_be_buf_f32(void *dst, const void *src, u64 len);

/**
 *  @brief write an unsigned 64-bit integer buffer into a buffer, in big-endian
 *  byte-order.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_be_buf_u64(void *dst, const void *src, u64 len);

/**
 *  @brief write a signed 64-bit integer buffer into a buffer, in big-endian
 *  byte-order.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_be_buf_i64(void *dst, const void *src, u64 len);

/**
 *  @brief write a 64-bit float buffer into a buffer, in big-endian byte-order.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_write_be_buf_f64(void *dst, const void *src, u64 len);

/**
 *  @brief read an unsigned 8-bit integer buffer into a buffer.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_read_data_buf_u8(const void *src, void *dst, u64 len);

/**
 *  @brief read a signed 8-bit integer buffer into a buffer.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_read_data_buf_i8(const void *src, void *dst, u64 len);

/**
 *  @brief read an unsigned 16-bit integer buffer into a buffer.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_read_data_buf_u16(const void *src, void *dst, u64 len);

/**
 *  @brief read a signed 16-bit integer buffer into a buffer.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_read_data_buf_i16(const void *src, void *dst, u64 len);

/**
 *  @brief read an unsigned 32-bit integer buffer into a buffer.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_read_data_buf_u32(const void *src, void *dst, u64 len);

/**
 *  @brief read a signed 32-bit integer buffer into a buffer.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_read_data_buf_i32(const void *src, void *dst, u64 len);

/**
 *  @brief read a 32-bit float buffer into a buffer.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_read_data_buf_f32(const void *src, void *dst, u64 len);

/**
 *  @brief read an unsigned 64-bit integer buffer into a buffer.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_read_data_buf_u64(const void *src, void *dst, u64 len);

/**
 *  @brief read a signed 64-bit integer buffer into a buffer.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_read_data_buf_i64(const void *src, void *dst, u64 len);

/**
 *  @brief read a 64-bit float buffer into a buffer.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_read_data_buf_f64(const void *src, void *dst, u64 len);

/**
 *  @brief read an unsigned 8-bit integer buffer into a buffer, in little-endian
 *  byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_read_le_buf_u8(const void *src, void *dst, u64 len);

/**
 *  @brief read a signed 8-bit integer buffer into a buffer, in little-endian
 *  byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_read_le_buf_i8(const void *src, void *dst, u64 len);

/**
 *  @brief read an unsigned 16-bit integer buffer into a buffer, in
 *  little-endian byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_read_le_buf_u16(const void *src, void *dst, u64 len);

/**
 *  @brief read a signed 16-bit integer buffer into a buffer, in little-endian
 *  byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_read_le_buf_i16(const void *src, void *dst, u64 len);

/**
 *  @brief read an unsigned 32-bit integer buffer into a buffer, in
 *  little-endian byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_read_le_buf_u32(const void *src, void *dst, u64 len);

/**
 *  @brief read a signed 32-bit integer buffer into a buffer, in little-endian
 *  byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_read_le_buf_i32(const void *src, void *dst, u64 len);

/**
 *  @brief read a 32-bit float buffer into a buffer, in little-endian
 *  byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_read_le_buf_f32(const void *src, void *dst, u64 len);

/**
 *  @brief read an unsigned 64-bit integer buffer into a buffer, in
 *  little-endian byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_read_le_buf_u64(const void *src, void *dst, u64 len);

/**
 *  @brief read a signed 64-bit integer buffer into a buffer, in little-endian
 *  byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_read_le_buf_i64(const void *src, void *dst, u64 len);

/**
 *  @brief read a 64-bit float buffer into a buffer, in little-endian
 *  byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_read_le_buf_f64(const void *src, void *dst, u64 len);

/**
 *  @brief read an unsigned 8-bit integer buffer into a buffer, in big-endian
 *  byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_read_be_buf_u8(const void *src, void *dst, u64 len);

/**
 *  @brief read a signed 8-bit integer buffer into a buffer, in big-endian
 *  byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_read_be_buf_i8(const void *src, void *dst, u64 len);

/**
 *  @brief read an unsigned 16-bit integer buffer into a buffer, in big-endian
 *  byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_read_be_buf_u16(const void *src, void *dst, u64 len);

/**
 *  @brief read a signed 16-bit integer buffer into a buffer, in big-endian
 *  byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_read_be_buf_i16(const void *src, void *dst, u64 len);

/**
 *  @brief read an unsigned 32-bit integer buffer into a buffer, in big-endian
 *  byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_read_be_buf_u32(const void *src, void *dst, u64 len);

/**
 *  @brief read a signed 32-bit integer buffer into a buffer, in big-endian
 *  byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_read_be_buf_i32(const void *src, void *dst, u64 len);

/**
 *  @brief read a 32-bit float buffer into a buffer, in big-endian byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_read_be_buf_f32(const void *src, void *dst, u64 len);

/**
 *  @brief read an unsigned 64-bit integer buffer into a buffer, in big-endian
 *  byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_read_be_buf_u64(const void *src, void *dst, u64 len);

/**
 *  @brief read a signed 64-bit integer buffer into a buffer, in big-endian
 *  byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_read_be_buf_i64(const void *src, void *dst, u64 len);

/**
 *  @brief read a 64-bit float buffer into a buffer, in big-endian byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_read_be_buf_f64(const void *src, void *dst, u64 len);

#endif /* FSL_SERIALIZATION_H */
