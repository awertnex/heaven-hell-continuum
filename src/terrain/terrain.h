#ifndef HHC_TERRAIN_H
#define HHC_TERRAIN_H

#include "deps/fossil/common/types.h"
#include "deps/fossil/plugins/fsl_native/torus_noise/torus_noise.h"

#include "../chunking/chunk_work.h"

#include "../h/assets.h"

#include "biome.h"

/**
 *  @brief terrain noise specification and preferences for a single terrain
 *  shaper.
 */
struct terrain_noise_spec {
	u64 noise_count;
	u64 biome_count;
	f64 *amp; /* noise amplitude buffer */
	f64 *freq; /* noise frequency buffer */
	f64 *offset; /* offset added to noise after baking */
	struct biome *biome; /* biome preference buffer */
	b8 initialized;
}; /* terrain_noise_spec */

/**
 *  @brief final terrain sample info.
 */
struct terrain_sample {
	enum biome_index biome;
	enum block_id block_id;
	f64 value;
}; /* terrain_sample */

struct terrain_shaper_context;

/**
 *  @return TRUE if work was done, FALSE for decoy function.
 */
typedef b8 hhc_sampler_noise_axis_update_func(struct fsl_torus_sampler_context *ctx, u8 axis,
	struct terrain_shaper_context *ctx_shaper);

/**
 *  @brief finalize all noise maps in context to prepare for terrain shaping.
 *
 *  @remark use quintic interpolation internally.
 */
typedef void hhc_sampler_noise_bake_func(struct fsl_torus_sampler_context *ctx,
	struct terrain_shaper_context *ctx_shaper);

/**
 *  @brief terrain shaping function.
 */
typedef chunk_work_cost hhc_terrain_shape_func(struct terrain_sample *terrain,
	struct fsl_torus_sampler_context *ctx,
	struct terrain_shaper_context *ctx_shaper);

typedef void hhc_terrain_free_func(void);

/**
 *  @brief a single terrain shaper, one pass in terrain generation, can hold
 *  multiple noise evaluations.
 */
struct terrain_shaper {
	u32 noise_count;
	struct fsl_torus_sampler ts;
	struct terrain_noise_spec *spec;
	hhc_sampler_noise_axis_update_func *axis_update_func[3];
	hhc_sampler_noise_bake_func *noise_bake_func;
	hhc_terrain_shape_func *shape_func;
}; /* terrain_shaper */

/**
 *  @brief a terrain shaper context, holds all shapers for a complete terrain.
 */
struct terrain_shaper_context {
	u32 count; /* number of shaper slots allocated */
	u32 cursor; /* number of shapers pushed */
	u32 curr; /* index of current shaper being evaluated */
	u64 seed;
	struct fsl_torus_sampler_context ts_ctx;
	struct terrain_shaper *shaper;
	hhc_terrain_free_func *free_func;
	b8 initialized;
}; /* terrain_shaper_context */

/**
 *  @brief initialize terrain settings and resources.
 *
 *  @note defined by the user.
 *
 *  @return non-zero on failure and @ref *GAME_ERR is set accordingly.
 */
u32 terrain_init_func(u64 seed);

/**
 *  @brief free terrain resources.
 */
extern hhc_terrain_free_func *terrain_free_func;

/**
 *  @brief allocate resources for a terrain specification's buffers.
 *
 *  @return non-zero on failure and @ref *GAME_ERR is set accordingly.
 */
u32 terrain_spec_init(struct terrain_noise_spec *spec, u64 terrain_noise_count,
	u64 biome_count);

/**
 *  @brief set parameter preferences for a terrain noise within a terrain spec.
 */
void terrain_spec_set(struct terrain_noise_spec *spec, u64 noise_index,
	f64 amp, f64 freq, f64 post_offset);

void terrain_spec_free(struct terrain_noise_spec *spec);

/**
 *  @return non-zero on failure and @ref *GAME_ERR is set accordingly.
 */
u32 terrain_shaper_context_init(struct terrain_shaper_context *ctx, u64 seed,
	hhc_terrain_free_func free_func, u32 count);

/**
 *  @return non-zero on failure and @ref *GAME_ERR is set accordingly.
 */
u32 terrain_shaper_context_push(struct terrain_shaper_context *ctx,
	hhc_sampler_noise_axis_update_func axis_update_x_func,
	hhc_sampler_noise_axis_update_func axis_update_y_func,
	hhc_sampler_noise_axis_update_func axis_update_z_func,
	hhc_sampler_noise_bake_func noise_bake_func,
	hhc_terrain_shape_func shape_func,
	struct terrain_noise_spec *spec,
	u64 shaper_noise_count, u64 noise_sample_count,
	f64 map_radius_x, f64 map_radius_y, f64 map_radius_z,
	f64 map_diameter_x, f64 map_diameter_y, f64 map_diameter_z,
	f64 map_margin_x, f64 map_margin_y, f64 map_margin_z);

void terrain_shaper_context_free(struct terrain_shaper_context *ctx);

/**
 *  @brief decoy function for terrain shaping.
 *
 *  @return FALSE.
 */
hhc_sampler_noise_axis_update_func sampler_noise_axis_update_none_func;

#endif /* HHC_TERRAIN_H */
