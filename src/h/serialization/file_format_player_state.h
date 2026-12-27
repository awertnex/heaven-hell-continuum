/*
 * file format is in big-endian byte order.
 */

#ifndef HHC_FILE_FORMAT_PLAYER_STATE_H
#define HHC_FILE_FORMAT_PLAYER_STATE_H

#include "deps/fossil/common/types.h"
#include "deps/fossil/common/limits.h"

#include "deps/fossil/math/trigonometry.h"
#include "deps/fossil/physics/physics_types.h"
#include "deps/fossil/physics/collision.h"

#include "../container.h"

#define PLAYER_STATE_MAGIC 0xfb02a1cd

enum player_state_version
{
    PLAYER_STATE_VERSION_NONE,

    /* first version */
    PLAYER_STATE_VERSION_1,
    PLAYER_STATE_VERSION_MAX
}; /* player_state_version */

#define PLAYER_STATE_VERSION (PLAYER_STATE_VERSION_MAX - 1)

struct player_state
{
    u64 time_world_enter; /* time player entered world, in milliseconds */
    str name[FSL_ID_CAP];           /* in-game name */
    u64 flag;                       /* enum @ref player_flag */
    fsl_transform_v3f64 transform;
    angle_f64 roll;
    angle_f64 pitch;
    angle_f64 yaw;
    fsl_kinematics kn;              /* final calculated kinematics */
    f64 health;
    u32 camera_mode;
    v3i32 ch;                       /* current chunk (named `ch` to avoid symbol clash with @ref chunk) */
    v3i32 ch_delta;                 /* previous chunk (named `ch` to avoid symbol clash with @ref chunk) */
    v3i64 spawn;                    /* spawn point */
    struct container_slot hotbar_slots[CONTAINER_HOTBAR_SLOTS_MAX];
    struct container_slot inventory_slots[CONTAINER_INVENTORY_SLOTS_MAX];
    fsl_bounding_box bbox;
}; /* player_state */

struct player_state_format_v1
{
    u64 time_world_enter;
    str name[FSL_ID_CAP];
    u64 flag;
    fsl_transform_v3f64 transform;
    angle_f64 roll;
    angle_f64 pitch;
    angle_f64 yaw;
    fsl_kinematics kn;
    f64 health;
    u32 camera_mode;
    v3i32 ch;
    v3i32 ch_delta;
    v3i64 spawn;
    struct container_slot hotbar_slots[CONTAINER_HOTBAR_SLOTS_MAX];
    struct container_slot inventory_slots[CONTAINER_INVENTORY_SLOTS_MAX];
    fsl_bounding_box bbox;
}; /* player_state_format_v1 */

#endif /* HHC_FILE_FORMAT_PLAYER_STATE_H */
