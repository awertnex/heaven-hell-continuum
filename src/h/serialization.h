#ifndef HHC_SERIALIZATION_H
#define HHC_SERIALIZATION_H

#include "deps/fossil/common/types.h"

#include "deps/fossil/physics/physics_types.h"

#include "player.h"

#define HHC_FORMAT_HEAD_HASH_LEN 24 /* in bytes */
#define WORLD_STATE_MAGIC 0xfb02a1cc
#define PLAYER_STATE_MAGIC 0xfb02a1cd

typedef struct hhc_format_head
{
    u32 magic;      /* format identifying magic number */
    u32 version;    /* format version */
    u64 mtime;      /* file modification time, in milliseconds */
    u64 file_len;   /* length of entire file, including head, in bytes */
    u64 hash;       /* FNV-1a hash of `magic`, `version` and `mtime` */
} hhc_format_head;

/* ---- section: world save data -------------------------------------------- */

/* file format is in big-endian byte order */
typedef struct hhc_world_state      hhc_world_state;
typedef struct hhc_world_state_v1   hhc_world_state_v1;

enum world_state_version_index
{
    WORLD_STATE_VERSION_NONE,

    /* first version */
    WORLD_STATE_VERSION_1,

    WORLD_STATE_VERSION = WORLD_STATE_VERSION_1
}; /* world_state_version_index */

struct hhc_world_state_v1
{
    u64 id;
    u32 type; /* gamemode set at world creation */
    u64 seed;
    u64 create_time; /* world creation time, in milliseconds */
    u64 tick;

    fsl_physics_material physics_material;
    fsl_physics_force gravity;
}; /* hhc_world_state_v1 */

struct hhc_world_state
{
    hhc_format_head head;
    hhc_world_state_v1 data;
}; /* hhc_world_state */

/* ---- section: player save data ------------------------------------------- */

/* file format is in big-endian byte order */
typedef struct hhc_player_state     hhc_player_state;
typedef struct hhc_player_state_v1  hhc_player_state_v1;

enum player_state_version_index
{
    PLAYER_STATE_VERSION_NONE,

    /* first version */
    PLAYER_STATE_VERSION_1,

    PLAYER_STATE_VERSION = PLAYER_STATE_VERSION_1
}; /* player_state_version_index */

struct hhc_player_state_v1
{
    u64 time_world_enter; /* time player entered world, in milliseconds */
    str name[FSL_ID_CAP];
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
}; /* hhc_player_state_v1 */

struct hhc_player_state
{
    hhc_format_head head;
    hhc_player_state_v1 data;
}; /* hhc_player_state */

#endif /* HHC_SERIALIZATION_H */
