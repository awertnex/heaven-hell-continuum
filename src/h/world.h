#ifndef HHC_WORLD_H
#define HHC_WORLD_H

#include "deps/fossil/common/types.h"

#include "serialization/file_format_world_state.h"

#include "player.h"

#define WORLD_TICK_SPEED        20.0

#define WORLD_DRAG_AIR          0.2
#define WORLD_DRAG_WATER        2.0

#define WORLD_STATE_SERIALIZE_INTERVAL (FSL_SEC2NSEC * 5) /* every 5 seconds, in nanoseconds */

typedef struct hhc_world_info
{
    hhc_world_state state;
    str name[FSL_ID_CAP];
    str path[FSL_PATH_CAP];
    u64 tick_start;
    u64 hour;
    u64 minute;
    u64 days;
} hhc_world_info;

/**
 *  @brief info of current world loaded.
 *
 *  @remark declared internally in @ref world.c.
 */
extern hhc_world_info world_curr;

/**
 *  @brief initialize, create and load world.
 *
 *  @remark if `seed` is 0, a random seed will be generated.
 *
 *  @return non-zero on failure and @ref *GAME_ERR is set accordingly.
 */
u32 world_init(str *name, u64 seed, hhc_player *p);

/**
 *  @brief initialize world directory structure.
 *
 *  create world directories needed on disk.
 *
 *  @remark called automatically from @ref world_init().
 *
 *  @return non-zero on failure and @ref *GAME_ERR is set accordingly.
 */
u32 world_dir_init(const str *world_name);

/**
 *  @brief load world and initialize files if not present.
 *
 *  loads world data into memory if present and generate and write to disk if
 *  not.
 *
 *  @param seed if file 'seed.txt' not present, it will be created and `seed`
 *  will be written to it.
 *
 *  @remark if `seed` is 0, a random seed will be generated.
 *
 *  @return non-zero on failure and @ref *GAME_ERR is set accordingly.
 */
u32 world_load(hhc_world_info *world, const str *world_name, u64 seed);

/**
 *  @brief serialize world state to disk.
 *
 *  @param path path to world's directory.
 *
 *  @return non-zero on failure and @ref *GAME_ERR is set accordingly.
 */
u32 world_state_serialize(hhc_world_info *world, str *file_path);

/**
 *  @brief deserialize world state from disk.
 *
 *  @param path path to world's directory.
 *
 *  @return non-zero on failure and @ref *GAME_ERR is set accordingly.
 */
u32 world_state_deserialize(hhc_world_info *world, str *file_path);

void world_exit(void);

void world_update(hhc_player *p);

#endif /* HHC_WORLD_H */
