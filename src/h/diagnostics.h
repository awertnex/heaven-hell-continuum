#ifndef HHC_DIAGNOSTICS_H
#define HHC_DIAGNOSTICS_H

#include "deps/fossil/common/diagnostics.h"
#include "deps/fossil/common/types.h"

#define HHC_ERR_WORLD_EXISTS        513
#define HHC_ERR_WORLD_CREATION_FAIL 514
#define HHC_ERR_STATE_FORMAT_UNKNOWN 515
#define HHC_ERR_STATE_VERSION_UNKNOWN 516
#define HHC_ERR_STATE_FORMAT_CORRUPT 517
#define HHC_ERR_NO_WORLD_PLAYER     518
#define HHC_ERR_TERRAIN_SHAPER_CONTEXT_NOT_INITIALIZED 519

/**
 *  @brief global pointer to error variable.
 *
 *  @remark declared and initialized internally in @ref main.c.
 */
extern u32 *const GAME_ERR;

#endif /* HHC_DIAGNOSTICS_H */
