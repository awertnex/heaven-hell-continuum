#define FSL_MATH_INCLUDE_ALL
#include "deps/fossil/math/math.h"

#include "deps/fossil/plugins/fsl_native/big_num_separator/big_num_separator.h"

#include "chunk_work.h"

#include <stdio.h>
#include <string.h>

static str str_receipt_item_name[CHUNK_RECEIPT_ITEM_COUNT][FSL_ID_CAP] =
{
    "Generate",
    "Mesh",
    "Light",
    "AO",
    "Import",
    "Export",

    "Visits",
    "Services",
    "Subtotal",
    "Priority",
    "Total"
};

/**
 *  @brief polish receipt after being processed in printed form.
 *
 *  @internal
 */
static void chunk_work_receipt_present_internal(struct chunk_receipt_printed *receipt,
        u64 len_name_best, u64 len_value_best);

void chunk_work_receipt_evaluate(struct chunk_receipt *receipt, u32 chunk_cpi)
{
    u32 i = 0;
    f32 distance_multiplier = fsl_sqrt_f32(chunk_cpi) * CHUNK_WORK_PAYCUT;

    receipt->cost[CHUNK_RECEIPT_ITEM_SUBTOTAL] = 0;

    for (; i < CHUNK_RECEIPT_ITEM_WORK_COUNT; ++i)
        receipt->cost[CHUNK_RECEIPT_ITEM_SUBTOTAL] += receipt->cost[i];

    receipt->priority_rate = (((f64)receipt->cost[CHUNK_RECEIPT_ITEM_SUBTOTAL] *
                distance_multiplier) /
            (f64)receipt->cost[CHUNK_RECEIPT_ITEM_SUBTOTAL]) * 100.0 - 100.0;

    receipt->cost[CHUNK_RECEIPT_ITEM_TOTAL] = receipt->cost[CHUNK_RECEIPT_ITEM_SUBTOTAL] *
        distance_multiplier;
    receipt->total = receipt->cost[CHUNK_RECEIPT_ITEM_TOTAL];
}

void chunk_work_receipt_print(const struct chunk_receipt *src,
	struct chunk_receipt_printed *dst)
{
    u32 i = 0;
    u64 len_name = 0;
    u64 len_name_best = 0;
    u64 len_value = 0;
    u64 len_value_best = 0;
    i32 receipt_item_value_len[CHUNK_RECEIPT_ITEM_COUNT] = {0};

    for (i = 0; i < CHUNK_RECEIPT_ITEM_COUNT; ++i)
        receipt_item_value_len[i] = snprintf(dst->cost[i], FSL_ID_CAP, "$%s",
                fsl_big_num_separator_i64(src->cost[i]));

    receipt_item_value_len[CHUNK_RECEIPT_ITEM_PRIORITY] =
        snprintf(dst->cost[CHUNK_RECEIPT_ITEM_PRIORITY], FSL_ID_CAP,
            "%.2f%%", src->priority_rate);
    receipt_item_value_len[CHUNK_RECEIPT_ITEM_VISITS] =
        snprintf(dst->cost[CHUNK_RECEIPT_ITEM_VISITS], FSL_ID_CAP,
            "%s", fsl_big_num_separator_i64(src->cost[CHUNK_RECEIPT_ITEM_VISITS]));
    receipt_item_value_len[CHUNK_RECEIPT_ITEM_SERVICES] =
        snprintf(dst->cost[CHUNK_RECEIPT_ITEM_SERVICES], FSL_ID_CAP,
            "%s", fsl_big_num_separator_i64(src->cost[CHUNK_RECEIPT_ITEM_SERVICES]));

    for (i = 0; i < CHUNK_RECEIPT_ITEM_COUNT; ++i)
    {
        len_name = strlen(str_receipt_item_name[i]);
        len_value = receipt_item_value_len[i];
        if (len_name > len_name_best)
            len_name_best = len_name;
        if (len_value > len_value_best)
            len_value_best = len_value;
    }

    chunk_work_receipt_present_internal(dst, len_name_best, len_value_best);
}

static void chunk_work_receipt_present_internal(struct chunk_receipt_printed *receipt,
        u64 len_name_best, u64 len_value_best)
{
    str str_header[2][16] = {"Chunk", "Receipt"};
    str str_separator[3][CHUNK_RECEIPT_LINE_CAP] = {0};
    str str_items[CHUNK_RECEIPT_ITEM_COUNT][CHUNK_RECEIPT_LINE_CAP] = {0};
    u64 i = 0;
    u64 len[3] = {0};
    u64 line_padding = 5;
    u64 line_len = len_name_best + len_value_best + line_padding;
    u64 header_padding = 3;
    u64 corner_padding_min = 2;
    u64 corner_padding = 0;
    i32 cursor = 0;
    u32 is_odd = line_len & 1;

    len[0] = strlen(str_header[0]);
    len[1] = strlen(str_header[1]);
    len[2] = len[0] + len[1] + header_padding + !is_odd;

    if (line_len < len[2] + corner_padding_min * 2)
        line_len = len[2] + corner_padding_min * 2;

    is_odd = line_len & 1;
    corner_padding = (u64)ceil((f64)(line_len - len[2]) / 2.0);

    memset(str_separator[0], '=', line_len);
    memset(str_separator[1], '-', line_len);
    memset(str_separator[2], '=', line_len);

    cursor = snprintf(str_separator[0] + corner_padding, len[2], " %s %*s ",
            str_header[0], (int)(len[1] + !is_odd), str_header[1]);
    cursor = strlen(str_separator[0]);
    str_separator[0][cursor] = ' ';

    for (i = 0; i < CHUNK_RECEIPT_ITEM_COUNT; ++i)
    {
        memset(str_items[i], ' ', line_len);
        snprintf(str_items[i], len_name_best + 1, "%s", str_receipt_item_name[i]);
        cursor = strlen(str_items[i]);
        str_items[i][cursor] = ' ';
        snprintf(str_items[i] + len_name_best, CHUNK_RECEIPT_LINE_CAP - len_name_best,
                "%*s%*s", (int)line_padding, " ", (int)len_value_best, receipt->cost[i]);
    }

    snprintf(receipt->printed, CHUNK_RECEIPT_CAP,
            "%s\n"

            "%s\n"
            "%s\n"
            "%s\n"
            "%s\n"
            "%s\n"
            "%s\n"
            "%s\n\n"

            "%s\n"
            "%s\n"
            "%s\n\n"

            "%s\n"
            "%s\n"
            "%s\n\n"

            "%s\n"
            "%s",
            str_separator[0],
            str_items[CHUNK_RECEIPT_ITEM_GENERATE],
            str_items[CHUNK_RECEIPT_ITEM_MESH],
            str_items[CHUNK_RECEIPT_ITEM_LIGHT],
            str_items[CHUNK_RECEIPT_ITEM_AO],
            str_items[CHUNK_RECEIPT_ITEM_IMPORT],
            str_items[CHUNK_RECEIPT_ITEM_EXPORT],
            str_separator[1],
            str_items[CHUNK_RECEIPT_ITEM_VISITS],
            str_items[CHUNK_RECEIPT_ITEM_SERVICES],
            str_separator[1],
            str_items[CHUNK_RECEIPT_ITEM_SUBTOTAL],
            str_items[CHUNK_RECEIPT_ITEM_PRIORITY],
            str_separator[1],
            str_items[CHUNK_RECEIPT_ITEM_TOTAL],
            str_separator[2]);
}
