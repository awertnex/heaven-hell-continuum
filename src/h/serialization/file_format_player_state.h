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

enum player_state_version {
	PLAYER_STATE_VERSION_NONE,

	/* first version */
	PLAYER_STATE_VERSION_1,

	PLAYER_STATE_VERSION_MAX
}; /* player_state_version */

#define PLAYER_STATE_VERSION (PLAYER_STATE_VERSION_MAX - 1)

struct player_state {
	u64 time_world_enter; /* time player entered world, in milliseconds */
	char name[FSL_ID_CAP]; /* in-game name */
	u64 flag; /* @ref enum player_flag */
	struct fsl_transform_v3f64 transform;
	struct angle_f64 roll;
	struct angle_f64 pitch;
	struct angle_f64 yaw;
	struct fsl_kinematics kn; /* final calculated kinematics */
	f64 health;
	f64 strength;
	u32 camera_mode;
	v3i64 spawn; /* spawn point */
	struct container_slot inventory[CONTAINER_INVENTORY_MAX];
	struct fsl_bounding_box bbox;
}; /* player_state */

struct player_state_format_v1 {
	u64 time_world_enter;
	char name[FSL_ID_CAP];
	u64 flag;
	struct fsl_transform_v3f64 transform;
	struct angle_f64 roll;
	struct angle_f64 pitch;
	struct angle_f64 yaw;
	struct fsl_kinematics kn;
	f64 health;
	f64 strength;
	u32 camera_mode;
	v3i64 spawn;
	struct container_slot inventory[CONTAINER_INVENTORY_MAX];
	struct fsl_bounding_box bbox;
}; /* player_state_format_v1 */

#endif /* HHC_FILE_FORMAT_PLAYER_STATE_H */
