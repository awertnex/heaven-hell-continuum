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

/**
 *  @brief finalize all noise maps in context to prepare for terrain shaping.
 *
 *  @remark use quintic interpolation internally.
 *
 *  @return non-zero on failure and @ref *GAME_ERR is set accordingly.
 */
typedef chunk_work_cost (*hhc_sampler_noise_bake_func)(fsl_torus_sampler_context *ctx);

/**
 *  @brief terrain shaping function.
 */
typedef chunk_work_cost (*hhc_terrain_shape_func)(hhc_terrain_sample *terrain, fsl_torus_sampler_context *ctx);

typedef void (*hhc_terrain_free_func)(void);

typedef struct hhc_terrain_shaper
{
    u32 noise_count;
    fsl_torus_sampler ts;
    hhc_terrain_noise_spec *spec;
    hhc_sampler_noise_axis_update_func sampler_noise_axis_update_func[3];
    hhc_sampler_noise_bake_func sampler_noise_bake_func;
    hhc_terrain_shape_func terrain_shape_func;
} hhc_terrain_shaper;

typedef struct hhc_terrain_shaper_context
{
    u32 count;
    u32 cursor;
    fsl_torus_sampler_context ts_ctx;
    hhc_terrain_shaper *shaper;
    hhc_terrain_free_func free_func;
    b8 initialized;
} hhc_terrain_shaper_context;

/**
 *  @brief initialize terrain settings and resources.
 *
 *  @note defined by the user.
 *
 *  @return non-zero on failure and @ref *GAME_ERR is set accordingly.
 */
u32 terrain_init_func(void);

/**
 *  @brief free terrain resources.
 */
extern hhc_terrain_free_func terrain_free_func;

/**
 *  @brief set internal parameter preferences for a given terrain noise type.
 */
void terrain_spec_set(hhc_terrain_noise_spec *spec,
        hhc_terrain_noise_index noise_index, f64 amp, f64 freq, f64 post_offset);

/**
 *  @return non-zero on failure and @ref *GAME_ERR is set accordingly.
 */
u32 terrain_shaper_context_init(hhc_terrain_shaper_context *ctx,
        hhc_terrain_free_func free_func, u32 count);

/**
 *  @return non-zero on failure and @ref *GAME_ERR is set accordingly.
 */
u32 terrain_shaper_context_push(hhc_terrain_shaper_context *ctx,
        hhc_sampler_noise_axis_update_func sampler_noise_axis_update_x_func,
        hhc_sampler_noise_axis_update_func sampler_noise_axis_update_y_func,
        hhc_sampler_noise_axis_update_func sampler_noise_axis_update_z_func,
        hhc_sampler_noise_bake_func sampler_noise_bake_func,
        hhc_terrain_shape_func terrain_shape_func,
        hhc_terrain_noise_spec *spec,
        u64 terrain_noise_count, u64 noise_sample_count,
        f64 map_radius_x, f64 map_radius_y, f64 map_radius_z,
        f64 map_diameter_x, f64 map_diameter_y, f64 map_diameter_z,
        f64 map_margin_x, f64 map_margin_y, f64 map_margin_z);

void terrain_shaper_context_free(hhc_terrain_shaper_context *ctx);

/**
 *  @brief decoy function for terrain shaping.
 */
chunk_work_cost sampler_noise_axis_update_none_func(fsl_torus_sampler_context *ctx, u8 axis);

#endif /* HHC_TERRAIN_H */
