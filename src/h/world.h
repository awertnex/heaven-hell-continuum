#ifndef HHC_WORLD_H
#define HHC_WORLD_H

#include "deps/fossil/common/types.h"

#include "time_info.h"
#include "serialization/file_format_world_state.h"

#include "player.h"

#define WORLD_TICK_SPEED        20.0

#define WORLD_DRAG_AIR          0.2
#define WORLD_DRAG_WATER        2.0

#define WORLD_STATE_SERIALIZE_INTERVAL (FSL_SEC2NSEC * 5) /* every 5 seconds, in nanoseconds */
#define DAY_TIME_INITIALIZATION_PREFERENCE_MIN (FSL_SEC2MSEC * 7000 / WORLD_TICK_SPEED)
#define DAY_TIME_INITIALIZATION_PREFERENCE_MAX (FSL_SEC2MSEC * 17000 / WORLD_TICK_SPEED)

enum world_status
{
    STATUS_WORLD_IDLE,
    STATUS_WORLD_LOADING,
    STATUS_WORLD_GENERATING_MANDATORY_CHUNKS,
    STATUS_WORLD_SAVING,
    STATUS_WORLD_ENTERING,
    STATUS_WORLD_UPDATE,
    STATUS_WORLD_EXITING,
    STATUS_WORLD_COUNT
}; /* world_status */

struct world_info
{
    struct world_state state;
    enum world_status status;
    str name[FSL_ID_CAP];
    str path[FSL_PATH_CAP];
    struct time_info time; /* time played in world unpaused, in milliseconds */
    u64 time_open; /* time world was opened in current game session, in milliseconds */
    u64 tick_start;
    u64 tick;
    u64 hour;
    u64 minute;
    u64 days;
    struct player *player;
}; /* world_info */

/**
 *  @brief info of current world loaded.
 *
 *  @remark declared internally in @ref world.c.
 */
extern struct world_info world_curr;

/**
 *  @brief send a world-load request.
 *
 *  @param name world name to load, if world doesn't exist, the world can be
 *  created at request response time.
 *
 *  @param seed world seed requested, if world doesn't exist, this seed will be
 *  considered.
 *
 *  @param player player to request registry to enter the world.
 *
 *  @remark if `seed` is 0, a random seed will be generated.
 */
void request_world_load(const str *name, u64 seed, struct player *player);

/**
 *  @brief send a world-exit request.
 *
 *  sends a request to unregister player from the world and exit to title menu.
 */
void request_world_exit(void);

/**
 *  @brief send a chunk-dump notification to the world module.
 */
void world_notify_chunk_dump(void);

/**
 *  @brief update world state.
 *
 *  listens and responds to world requests and updates world accordingly.
 */
void world_update(void);

#endif /* HHC_WORLD_H */
