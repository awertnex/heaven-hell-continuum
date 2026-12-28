#ifndef HHC_CHUNKING_SHARED_H
#define HHC_CHUNKING_SHARED_H

#include "deps/fossil/math/vector.h"

struct chunk_delta {
	v3i32 pos;
	v3i32 last;
}; /* chunk_delta */

void chunk_delta_update(v3f64 pos, struct chunk_delta *delta);

#endif /* HHC_CHUNKING_SHARED_H */
