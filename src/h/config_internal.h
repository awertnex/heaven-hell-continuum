#ifndef HHC_CONFIG_INTERNAL_H
#define HHC_CONFIG_INTERNAL_H

/* ---- section: main ------------------------------------------------------- */

/**
 *  @brief exit the game using the keyboard key 'Q'.
 */
#define MODE_INTERNAL_FAST_QUIT                     0

#define MODE_INTERNAL_SKIP_TITLE_MENU               0
#define MODE_INTERNAL_PRINT_MENU_STACK              0

/* ---- section: cheats ----------------------------------------------------- */

#define MODE_INTERNAL_COLLIDE                       1
#define MODE_INTERNAL_DIE                           1
#define MODE_INTERNAL_TIME_TICK                     1
#define MODE_INTERNAL_DAY_TIME_INITIALIZATION       1

/* ---- section: chunking --------------------------------------------------- */

#define MODE_INTERNAL_LOAD_CHUNKS                   1
#define MODE_INTERNAL_EXPORT_CHUNKS                 0
#define MODE_INTERNAL_IMPORT_CHUNKS                 0

/**
 *  @brief optimization to skip generating previously generated blocks in an
 *  incompletely generated chunk.
 */
#define MODE_INTERNAL_CHUNK_GENERATE_CHEAP_CHECK    1

/**
 *  @brief optimization to skip generating a chunk in the first stage of terrain
 *  generation, only works for height-based terrain (2D).
 *
 *  if a Z-layer is fully air in the first stage, terrain generation will skip
 *  to the next stage.
 */
#define MODE_INTERNAL_CHUNK_GENERATE_SKIP_AIR_LAYER 0

/**
 *  @brief optimization to skip checking neighboring chunks when getting block
 *  neighbors when a block isn't near its chunk edge.
 */
#define MODE_INTERNAL_BLOCK_NEIGHBORS_CHEAP_GET     1

/* ---- section: release preferences ---------------------------------------- */

#ifdef HHC_RELEASE_BUILD
#   undef MODE_INTERNAL_FAST_QUIT
#   define MODE_INTERNAL_FAST_QUIT 0
#   undef MODE_INTERNAL_SKIP_TITLE_MENU
#   define MODE_INTERNAL_SKIP_TITLE_MENU 0
#   undef MODE_INTERNAL_PRINT_MENU_STACK
#   define MODE_INTERNAL_PRINT_MENU_STACK 0
#   undef MODE_INTERNAL_COLLIDE
#   define MODE_INTERNAL_COLLIDE 1
#   undef MODE_INTERNAL_DIE
#   define MODE_INTERNAL_DIE 1
#   undef MODE_INTERNAL_TIME_TICK
#   define MODE_INTERNAL_TIME_TICK 1
#   undef MODE_INTERNAL_DAY_TIME_INITIALIZATION
#   define MODE_INTERNAL_DAY_TIME_INITIALIZATION 1
#   undef MODE_INTERNAL_LOAD_CHUNKS
#   define MODE_INTERNAL_LOAD_CHUNKS 1
#   undef MODE_INTERNAL_EXPORT_CHUNKS
#   define MODE_INTERNAL_EXPORT_CHUNKS 1
#   undef MODE_INTERNAL_IMPORT_CHUNKS
#   define MODE_INTERNAL_IMPORT_CHUNKS 1
#   undef MODE_INTERNAL_CHUNK_GENERATE_CHEAP_CHECK
#   define MODE_INTERNAL_CHUNK_GENERATE_CHEAP_CHECK 1
#   undef MODE_INTERNAL_CHUNK_GENERATE_SKIP_AIR_LAYER
#   define MODE_INTERNAL_CHUNK_GENERATE_SKIP_AIR_LAYER 1
#   undef MODE_INTERNAL_BLOCK_NEIGHBORS_CHEAP_GET
#   define MODE_INTERNAL_BLOCK_NEIGHBORS_CHEAP_GET 1
#endif /* HHC_RELEASE_BUILD */

#endif /* HHC_CONFIG_INTERNAL_H */
