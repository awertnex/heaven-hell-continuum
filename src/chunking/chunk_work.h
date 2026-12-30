#ifndef HHC_CHUNK_WORK_H
#define HHC_CHUNK_WORK_H

#include "deps/fossil/common/common_macros.h"
#include "deps/fossil/common/limits.h"
#include "deps/fossil/common/platform.h"
#include "deps/fossil/common/types.h"

#include "deps/fossil/math/vector.h"

#define CHUNK_WORK_BUDGET_DEFAULT	FSL_CONCAT(3000000000, FSL_SUFFIX_U64)
#define CHUNK_WORK_BUDGET_CRITICAL	FSL_CONCAT(6000000000, FSL_SUFFIX_U64)
#define CHUNK_WORK_PAYCUT 1.4
#define CHUNK_RECEIPT_LINE_CAP 48
#define CHUNK_RECEIPT_CAP (CHUNK_RECEIPT_LINE_CAP * 32)

typedef i64 chunk_work_budget;
typedef i64 chunk_work_cost;

enum chunk_receipt_item {
	CHUNK_RECEIPT_ITEM_ID,

	CHUNK_RECEIPT_ITEM_WORK_FIRST,
	CHUNK_RECEIPT_ITEM_GENERATE = CHUNK_RECEIPT_ITEM_WORK_FIRST,
	CHUNK_RECEIPT_ITEM_MESH,
	CHUNK_RECEIPT_ITEM_LIGHT,
	CHUNK_RECEIPT_ITEM_AO,
	CHUNK_RECEIPT_ITEM_IMPORT,
	CHUNK_RECEIPT_ITEM_EXPORT,

	CHUNK_RECEIPT_ITEM_WORK_MAX,
	CHUNK_RECEIPT_ITEM_WORK_COUNT = CHUNK_RECEIPT_ITEM_WORK_MAX,

	CHUNK_RECEIPT_ITEM_VISITS = CHUNK_RECEIPT_ITEM_WORK_MAX,
	CHUNK_RECEIPT_ITEM_SERVICES,
	CHUNK_RECEIPT_ITEM_SUBTOTAL,
	CHUNK_RECEIPT_ITEM_PRIORITY, /* 'subtotal' multiplier */
	CHUNK_RECEIPT_ITEM_TOTAL, /* 'subtotal' multiplied by 'priority' */

	CHUNK_RECEIPT_ITEM_COUNT
}; /* chunk_receipt_item */

struct chunk_receipt {
	u64 id; /* chunk ID */
	v3i16 pos; /* chunk position */
	chunk_work_cost cost[CHUNK_RECEIPT_ITEM_COUNT];
	f64 priority_rate; /* 'subtotal' multiplier */
	chunk_work_cost total; /* 'subtotal' multiplied by `priority_rate` */
}; /* chunk_receipt */

struct chunk_receipt_printed {
	char cost[CHUNK_RECEIPT_ITEM_COUNT][FSL_ID_CAP];
	char printed[CHUNK_RECEIPT_CAP];
}; /* chunk_receipt_printed */

/**
 *  @brief cost of work requested by chunks in a @ref struct chunk_scheduler.
 */
enum chunk_work_cost {
	CHUNK_WORK_COST_SCAN = 3,
	CHUNK_WORK_COST_PUSH = 22,
	CHUNK_WORK_COST_POP = 20,
	CHUNK_WORK_COST_IMPORT = 109,
	CHUNK_WORK_COST_EXPORT = 109,
	CHUNK_WORK_COST_CHEAP_CHECK = 128,
	CHUNK_WORK_COST_GENERATE_NOISE = 281,
	CHUNK_WORK_COST_MESH = 3099,
	CHUNK_WORK_COST_LIGHT = 5909,
	CHUNK_WORK_COST_AO = 9032
}; /* chunk_work_cost */

void chunk_work_receipt_evaluate(struct chunk_receipt *receipt, u32 chunk_cpi, u64 chunk_id);

void chunk_work_receipt_print(const struct chunk_receipt *src,
	struct chunk_receipt_printed *dst);

#endif /* HHC_CHUNK_WORK_H */
