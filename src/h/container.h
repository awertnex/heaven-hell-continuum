#ifndef HHC_CONTAINER_H
#define HHC_CONTAINER_H

#include "deps/fossil/common/types.h"

#define CONTAINER_ROW_MAX 10
#define CONTAINER_INVENTORY_MAX (CONTAINER_ROW_MAX * 5)
#define CONTAINER_INVENTORY_HOTBAR_OFFSET (CONTAINER_INVENTORY_MAX - CONTAINER_ROW_MAX)

struct container_slot {
    u32 id;
    u32 count;
    void *data;
}; /* container_slot */

#endif /* HHC_CONTAINER_H */
