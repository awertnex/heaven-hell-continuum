/*
 * file format is in big-endian byte order.
 */

#ifndef HHC_FILE_FORMAT_WORLD_STATE_H
#define HHC_FILE_FORMAT_WORLD_STATE_H

#include "deps/fossil/common/types.h"

#include "deps/fossil/physics/physics_types.h"

#define WORLD_STATE_MAGIC 0xfb02a1cc

enum world_state_version
{
    WORLD_STATE_VERSION_NONE,

    /* first version */
    WORLD_STATE_VERSION_1,
    WORLD_STATE_VERSION_MAX
}; /* world_state_version */

#define WORLD_STATE_VERSION (WORLD_STATE_VERSION_MAX - 1)

struct world_state
{
    u64 id;
    u32 type; /* gamemode set at world creation */
    u64 seed;
    u64 create_time; /* world creation time, in milliseconds */
    u64 time; /* world current time, in milliseconds */

    fsl_physics_material physics_material;
    fsl_physics_force gravity;
}; /* world_state */

struct world_state_format_v1
{
    u64 id;
    u32 type;
    u64 seed;
    u64 create_time;
    u64 time;
    fsl_physics_material physics_material;
    fsl_physics_force gravity;
}; /* world_state_format_v1 */

#endif /* HHC_FILE_FORMAT_WORLD_STATE_H */
