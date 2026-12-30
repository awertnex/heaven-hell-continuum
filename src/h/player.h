#ifndef HHC_PLAYER_H
#define HHC_PLAYER_H

#include "deps/fossil/assets/mesh/mesh.h"
#include "deps/fossil/math/vector.h"
#include "deps/fossil/physics/collision.h"
#include "deps/fossil/physics/physics_types.h"

#include "../chunking/chunking_shared.h"

#include "raycast.h"
#include "serialization/file_format_player_state.h"

#define PLAYER_REACH_DISTANCE_MAX		5.0

#define PLAYER_EYE_HEIGHT			1.55
#define PLAYER_JUMP_HEIGHT			1.5
#define PLAYER_ACCELERATION_SNEAK		0.6
#define PLAYER_ACCELERATION_WALK		1.4
#define PLAYER_ACCELERATION_SPRINT		2.2
#define PLAYER_ACCELERATION_FLY			5.0
#define PLAYER_ACCELERATION_FLY_FAST		16.0
#define PLAYER_ACCELERATION_MAX			20.0
#define PLAYER_DRAG_DEFAULT			40.0
#define PLAYER_DRAG_FLY_NATURAL			5.0
#define PLAYER_DRAG_FLYING			20.0
#define PLAYER_DRAG_FLYING_V			30.0
#define PLAYER_FRICTION_DEFAULT			0.0
#define PLAYER_HEALTH_DEFAULT			100.0
#define PLAYER_STRENGTH_DEFAULT			10.0
#define PLAYER_COLLISION_DAMAGE_THRESHOLD	15.0
#define PLAYER_DEATH_STRING_CAP			64

/* ---- strings: death ------------------------------------------------------ */

#define DEATH_STRING_COLLISION_WALL_0		"died by headbutting a wall"
#define DEATH_STRING_COLLISION_WALL_1		"rammed a wall at high speed"
#define DEATH_STRING_COLLISION_WALL_2		"splat on a wall"
#define DEATH_STRING_COLLISION_WALL_COUNT	3

#define DEATH_STRING_COLLISION_FLOOR_0		"jumped off a cliff"
#define DEATH_STRING_COLLISION_FLOOR_1		"fell to their death"
#define DEATH_STRING_COLLISION_FLOOR_2		"splat on the ground"
#define DEATH_STRING_COLLISION_FLOOR_COUNT	3

#define DEATH_STRING_COLLISION_CEILING_0	"cracked their skull at a ceiling"
#define DEATH_STRING_COLLISION_CEILING_1	"flew into a ceiling"
#define DEATH_STRING_COLLISION_CEILING_2	"splat on a ceiling"
#define DEATH_STRING_COLLISION_CEILING_COUNT	3

enum player_flag {
	FLAG_PLAYER_CAN_JUMP =		1 << 0,
	FLAG_PLAYER_SNEAKING =		1 << 1,
	FLAG_PLAYER_SPRINTING =		1 << 2,
	FLAG_PLAYER_FLYING =		1 << 3,
	FLAG_PLAYER_SWIMMING =		1 << 4,
	FLAG_PLAYER_HUNGRY =		1 << 5,
	FLAG_PLAYER_DEAD =		1 << 6,
	FLAG_PLAYER_ZOOMER =		1 << 7,
	FLAG_PLAYER_CINEMATIC_MOTION =	1 << 8,
	FLAG_PLAYER_FLASHLIGHT =	1 << 9,

	FLAG_PLAYER_OVERFLOW_X =	1 << 10,
	FLAG_PLAYER_OVERFLOW_Y =	1 << 11,
	FLAG_PLAYER_OVERFLOW_Z =	1 << 12,

	/**
	 *  @brief positive overflow direction flags.
	 *
	 *  @remark default is 0 for negative overflow (underflow).
	 */
	FLAG_PLAYER_OVERFLOW_PX =	1 << 13,
	FLAG_PLAYER_OVERFLOW_PY =	1 << 14,
	FLAG_PLAYER_OVERFLOW_PZ =	1 << 15
}; /* player_flag */

enum player_camera_mode {
	PLAYER_CAMERA_MODE_1ST_PERSON,
	PLAYER_CAMERA_MODE_3RD_PERSON,
	PLAYER_CAMERA_MODE_3RD_PERSON_FRONT,
	PLAYER_CAMERA_MODE_STALKER,
	PLAYER_CAMERA_MODE_SPECTATOR,
	PLAYER_CAMERA_MODE_COUNT
}; /* player_camera_mode */

enum player_death_reason {
	PLAYER_DEATH_REASON_NONE,
	PLAYER_DEATH_REASON_COLLISION_WALL,
	PLAYER_DEATH_REASON_COLLISION_FLOOR,
	PLAYER_DEATH_REASON_COLLISION_CEILING,
	PLAYER_DEATH_REASON_COUNT
}; /* player_death_reason */

enum entity_kinematics {
	ENTITY_KINEMATICS_CONTROL,
	ENTITY_KINEMATICS_CONTROL_FLY,
	ENTITY_KINEMATICS_ENV,
	ENTITY_KINEMATICS_COUNT
}; /* entity_kinematics */

struct player {
	struct player_state state;
	v3f32 size;			/* size (for collision detection) */
	v3f64 target;			/* arm */

	f32 eye_height;			/* eye-level (camera height) */
	struct fsl_mesh mesh;

	struct fsl_physics_material physics_material;
	struct fsl_physics_material physics_material_fly;
	struct fsl_physics_material physics_material_fly_natural;
	fsl_physics_force force;	/* raw input signal */
	fsl_physics_force force_fly;	/* raw input signal when flying */
	struct fsl_kinematics kn_forces[ENTITY_KINEMATICS_COUNT]; /* forces kinematics */
	f64 acceleration_rate;
	struct fsl_collision_info collision_info;

	struct fsl_camera camera;

	/**
	 *  @brief camera for HUD 3D elements responsive to player movement
	 *  (e.g., 3D gizmo (<F3>), chunk gizmo (<Alt + G>).
	 */
	struct fsl_camera camera_hud;

	/**
	 *  @brief camera for UI elements non-responsive to player movement
	 *  (e.g., items in item slots).
	 */
	struct fsl_camera camera_ui;

	f32 camera_distance;		/* for camera collision detection */
	enum player_camera_mode camera_mode;

	struct block_hit hit;		/* information about the currently targeted block */
	struct block_interaction interaction;
	struct container_slot *hotbar;
	u32 hotbar_index; /* player selected hotbar slot */
	enum player_death_reason death;

	struct chunk_delta chunk; /* current chunk */
}; /* player */

/**
 *  @brief look-up table for @ref str_death_<x> buffer sizes.
 *
 *  @remark read-only, initialized internally in @ref common.c.
 */
extern u32 DEATH_STRINGS_MAX[PLAYER_DEATH_REASON_COUNT];

extern char str_death_collision_wall[DEATH_STRING_COLLISION_WALL_COUNT][PLAYER_DEATH_STRING_CAP];
extern char str_death_collision_floor[DEATH_STRING_COLLISION_FLOOR_COUNT][PLAYER_DEATH_STRING_CAP];
extern char str_death_collision_ceiling[DEATH_STRING_COLLISION_CEILING_COUNT][PLAYER_DEATH_STRING_CAP];

u32 player_init(struct player *player, const char *name);

void player_world_join(struct player *player, const void *world_info_struct);

/**
 *  @brief serialize player state to disk.
 *
 *  @param world_info_struct currently open world player is in's data.
 *
 *  @return non-zero on failure and @ref *GAME_ERR is set accordingly.
 */
u32 player_state_serialize(const void *world_info_struct);

/**
 *  @brief deserialize player state from disk.
 *
 *  @param world_info_struct currently open world player is in's data.
 *
 *  @return non-zero on failure and @ref *GAME_ERR is set accordingly.
 */
u32 player_state_deserialize(const void *world_info_struct);

/**
 *  @brief update everything related to a player.
 *
 *  1. update kinematics and movement permissions based on `player->flag`.
 *  2. update player FOV based on speed and camera zoom.
 *  3. update player collision.
 *
 *  4. wrap player coordinates (teleport to the other side of the world if
 *    they cross a world edge).
 *
 *  5. update player current chunk.
 *  6. make entire chunk buffer dirty if player crosses a chunk boundary.
 */
void player_update(struct player *player, f64 dt);

void player_collision_update(struct player *player, f64 dt);
void player_collision_resolve(struct player *player, struct fsl_collision_info *collision_info,
	u16 block);
void player_bounding_box_update(struct player *player);

/**
 *  @brief make a collision capsule for collision detection.
 *
 *  make a capsule encapsulating `b`, plus a padding of 1 in each direction.
 *  useful for limiting collision checks to only within the capsule.
 *
 *  @param ch current chunk the player is in (named `ch` to avoid symbol clash with @ref chunk).
 *
 *  @remark collision capsule position is in chunk-relative coordinates, not world
 *  coordinates.
 */
struct fsl_bounding_box make_collision_capsule( struct fsl_bounding_box b,
	v3i32 ch, v3f64 velocity);

/**
 *  @brief calculate camera rotations and mechanics based on `player->camera_mode`.
 *
 *  @param use_mouse let mouse delta move the camera, useful for interacting
 *  with UI instead of player.
 */
void player_camera_movement_update(struct player *player, v2f64 mouse_delta, b8 use_mouse);

void player_hotbar_slot_set(struct player *player, u32 slot);
void player_hotbar_slot_advance(struct player *player, i32 delta);
void player_interaction_update(struct player *player);

void player_target_update(struct player *player);

/**
 *  @return TRUE if block has been placed.
 */
b8 player_block_place(struct player *player, struct block_hit hit);

/**
 *  @return TRUE if block has been broken.
 */
b8 player_block_break(struct player *player, struct block_hit hit);

void player_set_pos(struct player *player, f64 x, f64 y, f64 z);
void player_set_block(struct player *player, i64 x, i64 y, i64 z);

/**
 *  @brief set player spawn point.
 */
void player_set_spawn(struct player *player, i64 x, i64 y, i64 z);

/**
 *  @brief re-spawn player.
 *
 *  @param hard `TRUE` will reset all player stats, `FALSE` will only teleport
 *  to spawn.
 */
void player_spawn(struct player *player, b8 hard);

/**
 *  @brief enable/disable flying for a player.
 */
void player_toggle_flying(struct player *player);

/**
 *  @brief enable/disable cinematic motion for a player (only seem while flying).
 */
void player_toggle_cinematic_motion(struct player *player);

void player_kill(struct player *player);

/**
 *  @brief get random string from string buffers in @ref common.c for player death reason.
 *
 *  @return `NULL` on failure.
 */
char *get_death_str(struct player *player);

#endif /* HHC_PLAYER_H */
