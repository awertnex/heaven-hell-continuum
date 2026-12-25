#include "deps/fossil/logger/logger.h"
#include "deps/fossil/memory/memory.h"

#include "../h/diagnostics.h"

#include "terrain.h"

hhc_terrain_free_func terrain_free_func = NULL;

u32 terrain_spec_init(hhc_terrain_noise_spec *spec, u64 terrain_noise_count,
        u64 biome_count)
{
    if (spec->initialized)
        terrain_spec_free(spec);

    if (
            fsl_mem_alloc((void*)&spec->amp, terrain_noise_count * sizeof(f64),
                "terrain_spec_init().spec->amp") != FSL_ERR_SUCCESS ||
            fsl_mem_alloc((void*)&spec->freq, terrain_noise_count * sizeof(f64),
                "terrain_spec_init().spec->freq") != FSL_ERR_SUCCESS ||
            fsl_mem_alloc((void*)&spec->offset, terrain_noise_count * sizeof(f64),
                "terrain_spec_init().spec->offset") != FSL_ERR_SUCCESS ||
            fsl_mem_alloc((void*)&spec->biome, biome_count * sizeof(hhc_biome),
                "terrain_spec_init().spec->biome") != FSL_ERR_SUCCESS)
        goto cleanup;

    spec->noise_count = terrain_noise_count;
    spec->biome_count = biome_count;
    spec->initialized = TRUE;

    *GAME_ERR = FSL_ERR_SUCCESS;
    return *GAME_ERR;

cleanup:

    terrain_spec_free(spec);
    return *GAME_ERR;
}

void terrain_spec_set(hhc_terrain_noise_spec *spec, u64 noise_index,
        f64 amp, f64 freq, f64 post_offset)
{
    spec->amp[noise_index] = amp;
    spec->freq[noise_index] = freq;
    spec->offset[noise_index] = post_offset;
}

void terrain_spec_free(hhc_terrain_noise_spec *spec)
{
    hhc_terrain_noise_spec nospec = {0};

    if (!spec->initialized)
        return;

    fsl_mem_free((void*)&spec->amp, spec->noise_count * sizeof(f64),
            "terrain_spec_init().spec->amp");
    fsl_mem_free((void*)&spec->freq, spec->noise_count * sizeof(f64),
            "terrain_spec_init().spec->freq");
    fsl_mem_free((void*)&spec->offset, spec->noise_count * sizeof(f64),
            "terrain_spec_init().spec->offset");
    fsl_mem_free((void*)&spec->biome, spec->biome_count * sizeof(hhc_biome),
            "terrain_spec_init().spec->biome");

    *spec = nospec;
}

u32 terrain_shaper_context_init(hhc_terrain_shaper_context *ctx, u64 seed,
        hhc_terrain_free_func free_func, u32 count)
{
    if (ctx->initialized)
        terrain_shaper_context_free(ctx);

    if (fsl_mem_map((void*)&ctx->shaper, count * sizeof(hhc_terrain_shaper),
                "terrain_shaper_context_init().ctx->shaper") != FSL_ERR_SUCCESS)
        return *GAME_ERR;

    ctx->count = count;
    ctx->cursor = 0;
    ctx->seed = seed;
    terrain_free_func = free_func;
    ctx->initialized = TRUE;

    *GAME_ERR = FSL_ERR_SUCCESS;
    return *GAME_ERR;
}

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
        f64 map_margin_x, f64 map_margin_y, f64 map_margin_z)
{
    if (!ctx->initialized)
    {
        LOGERROR(HHC_ERR_TERRAIN_SHAPER_CONTEXT_NOT_INITIALIZED, FSL_FLAG_LOG_NO_VERBOSE,
                "Failed to Push Terrain Shaper Context, Initialize Shaper Context First");
        return *GAME_ERR;
    }

    if (ctx->cursor >= ctx->count)
    {
        LOGERROR(FSL_ERR_BUFFER_FULL, FSL_FLAG_LOG_NO_VERBOSE,
                "Failed to Push Terrain Shaper Context, Buffer Full");
        return *GAME_ERR;
    }

    ctx->shaper[ctx->cursor].noise_count = terrain_noise_count;
    ctx->shaper[ctx->cursor].spec = spec;
    ctx->shaper[ctx->cursor].sampler_noise_axis_update_func[0] = sampler_noise_axis_update_x_func;
    ctx->shaper[ctx->cursor].sampler_noise_axis_update_func[1] = sampler_noise_axis_update_y_func;
    ctx->shaper[ctx->cursor].sampler_noise_axis_update_func[2] = sampler_noise_axis_update_z_func;
    ctx->shaper[ctx->cursor].sampler_noise_bake_func = sampler_noise_bake_func;
    ctx->shaper[ctx->cursor].terrain_shape_func = terrain_shape_func;

    if (fsl_torus_sampler_init(&ctx->shaper[ctx->cursor].ts,
                terrain_noise_count, noise_sample_count,
                map_radius_x, map_radius_y, map_radius_z,
                map_diameter_x, map_diameter_y, map_diameter_z,
                map_margin_x, map_margin_y, map_margin_z) != FSL_ERR_SUCCESS)
        return *GAME_ERR;

    ++ctx->cursor;

    *GAME_ERR = FSL_ERR_SUCCESS;
    return *GAME_ERR;
}

void terrain_shaper_context_free(hhc_terrain_shaper_context *ctx)
{
    u32 i = 0;

    if (!ctx->initialized)
        return;

    for (; i < ctx->cursor; ++i)
        fsl_torus_sampler_free(&ctx->shaper[i].ts);

    fsl_mem_unmap((void*)&ctx->shaper, ctx->count * sizeof(hhc_terrain_shaper),
            "terrain_shaper_context_free().ctx->shaper");

    ctx->count = 0;
    ctx->cursor = 0;
    ctx->initialized = FALSE;
    terrain_free_func = NULL;
}

chunk_work_cost sampler_noise_axis_update_none_func(fsl_torus_sampler_context *ctx, u8 axis)
{
    (void)ctx;
    (void)axis;
    return 0;
}
