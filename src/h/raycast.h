#ifndef HHC_RAYCAST_H
#define HHC_RAYCAST_H

#include "deps/fossil/common/types.h"

#include "deps/fossil/math/vector.h"

struct block_hit {
	v3i64 pos;
	v3f64 normal;
	u16 *block;
	b8 hit;
}; /* block_hit */

struct block_interaction {
	b8 action;
	b8 consume_permit;
	u16 *block;
	u16 *block_last;
	f64 health;
}; /* block_interaction */

#endif /* HHC_RAYCAST_H */
