#ifndef HHC_TERRAIN_H
#define HHC_TERRAIN_H

#include "deps/fossil/common/types.h"
#include "deps/fossil/plugins/fsl_native/torus_noise/torus_noise.h"

#include "../chunking/chunk_work.h"

#include "../h/assets.h"

#include "biome.h"

typedef enum hhc_terrain_noise_index
{
    TERRAIN_NOISE_CONTINENTAL,
    TERRAIN_NOISE_REGIONAL,
    TERRAIN_NOISE_LOCAL,
    TERRAIN_NOISE_DETAIL,
    TERRAIN_NOISE_COUNT
} hhc_terrain_noise_index;

typedef struct hhc_terrain_noise_spec
{
    f64 amp[TERRAIN_NOISE_COUNT + BIOME_NOISE_COUNT];
    f64 freq[TERRAIN_NOISE_COUNT + BIOME_NOISE_COUNT];
    f64 post_offset[TERRAIN_NOISE_COUNT + BIOME_NOISE_COUNT];
    hhc_biome biome[BIOME_COUNT];
} hhc_terrain_noise_spec;

typedef struct hhc_terrain_sample
{
    hhc_biome_index biome;
    enum block_id block_id;
    f64 value;
} hhc_terrain_sample;

typedef chunk_work_cost (*hhc_sampler_noise_axis_update_func)(fsl_torus_sampler_context *ctx, u8 axis);
typedef chunk_work_cost (*hhc_sampler_noise_bake_func)(fsl_torus_sampler_context *ctx);
typedef chunk_work_cost (*hhc_terrain_shape_func)(hhc_terrain_sample *terrain, fsl_torus_sampler_context *ctx);

typedef struct hhc_terrain_shaper
{
    hhc_sampler_noise_axis_update_func sampler_noise_axis_update_func[3];
    hhc_sampler_noise_bake_func sampler_noise_bake_func;
    hhc_terrain_shape_func terrain_shape_func;
} hhc_terrain_shaper;

typedef struct hhc_terrain_shaper_context
{
    u32 count;
    u32 cursor;
    hhc_terrain_shaper *shaper;
    b8 initialized;
} hhc_terrain_shaper_context;

/**
 *  @brief initialize default terrain settings and biome parameters.
 */
void terrain_init(void);

/**
 *  @brief set internal parameter preferences for a given terrain noise type.
 */
void terrain_spec_set(hhc_terrain_noise_index noise_index, f64 amp, f64 freq, f64 post_offset);

/**
 *  @return non-zero on failure and @ref *GAME_ERR is set accordingly.
 */
u32 terrain_shaper_context_init(hhc_terrain_shaper_context *ctx, u32 count);

/**
 *  @return non-zero on failure and @ref *GAME_ERR is set accordingly.
 */
u32 terrain_shaper_context_push(hhc_terrain_shaper_context *ctx,
        hhc_sampler_noise_axis_update_func sampler_noise_axis_update_x_func,
        hhc_sampler_noise_axis_update_func sampler_noise_axis_update_y_func,
        hhc_sampler_noise_axis_update_func sampler_noise_axis_update_z_func,
        hhc_sampler_noise_bake_func sampler_noise_bake_func,
        hhc_terrain_shape_func terrain_shape_func);

void terrain_shaper_context_free(hhc_terrain_shaper_context *ctx);

/**
 *  @brief decoy function for terrain shaping.
 */
chunk_work_cost sampler_noise_axis_update_none(fsl_torus_sampler_context *ctx, u8 axis);

/**
 *  @brief update a single axis from each sample of each pre-defined 2D noise,
 *  for as many samples per noise as specified in `ctx`.
 */
chunk_work_cost sampler_noise_axis_update_2d(fsl_torus_sampler_context *ctx, u8 axis);

/**
 *  @brief finalize and bake all pre-defined 2D and 3D noise maps to ready for
 *  terrain generation.
 *
 *  @remark use quintic interpolation internally.
 */
chunk_work_cost sampler_noise_bake(fsl_torus_sampler_context *ctx);

/**
 *  @brief default terrain shaping function.
 */
chunk_work_cost terrain_shape(hhc_terrain_sample *terrain, fsl_torus_sampler_context *ctx);

#endif /* HHC_TERRAIN_H */
