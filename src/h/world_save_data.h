#ifndef HHC_WORLD_SAVE_DATA_H
#define HHC_WORLD_SAVE_DATA_H

#include "deps/fossil/common/types.h"

#include "deps/fossil/physics/physics_types.h"

#include "player.h"

#define WORLD_SAVE_DATA_VERSION 1

typedef struct hhc_world_save_data      hhc_world_save_data;
typedef struct hhc_world_save_data_v1   hhc_world_save_data_v1;

typedef u64 hhc_world_save_data_version;
enum world_save_data_version_index
{
    WORLD_SAVE_DATA_VERSION_NONE,

    /* first version */
    WORLD_SAVE_DATA_VERSION_1
}; /* world_save_data_version_index */

struct hhc_world_save_data_v1
{
    u64 id;
    u32 type; /* gamemode set at world creation */
    u64 seed;
    u64 create_time; /* world creation time, in milliseconds */
    u64 tick;

    fsl_physics_material physics_material;
    fsl_physics_force gravity;
}; /* hhc_world_save_data_v1 */

struct hhc_world_save_data
{
    hhc_world_save_data_version version; /* struct version */
    hhc_world_save_data_v1 data;
}; /* hhc_world_save_data */

struct hhc_player_save_data
{
    u64 time_world_enter; /* time player entered world, in milliseconds */
    str name[FSL_ID_CAP];
    u64 hash_fnv1a; /* FNV-1a hash of `time_world_enter` and `name` */
    fsl_transform_v3f64 transform;
    v3f64 target;
    angle_f64 roll;
    angle_f64 pitch;
    angle_f64 yaw;
    fsl_physics_material physics_material;
    fsl_physics_force force;
    f64 acceleration_rate;
    fsl_kinematics kn_forces[ENTITY_KINEMATICS_COUNT];
    fsl_kinematics kn;
    fsl_collision_info collision_info;
    f64 health;
    f32 camera_distance;
    hhc_player_camera_mode camera_mode;
    v3i32 ch;
    v3i32 ch_delta;
    block_hit hit;
    v3i64 spawn;
    hhc_container_slot hotbar_slots[CONTAINER_HOTBAR_SLOTS_MAX];
    hhc_container_slot inventory_slots[CONTAINER_INVENTORY_SLOTS_MAX];
    fsl_bounding_box bbox;
    hhc_player_death_reason death;
}; /* hhc_player_save_data */

#endif /* HHC_WORLD_SAVE_DATA_H */
