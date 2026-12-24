#include "deps/fossil/common/feature_macros.h"
#include "deps/fossil/common/session.h"
#include "deps/fossil/common/limits.h"

#include "deps/fossil/assets/assets.h"
#include "deps/fossil/file_io/file_io.h"
#include "deps/fossil/logger/logger.h"
#include "deps/fossil/math/math.h"
#include "deps/fossil/memory/memory.h"
#include "deps/fossil/physics/transform.h"
#include "deps/fossil/serialization/serialization.h"
#include "deps/fossil/string/string.h"
#include "deps/fossil/time/time.h"

#include "chunking/chunking.h"
#include "gui/gui.h"
#include "gui/gui_menus.h"
#include "settings/settings.h"
#include "terrain/terrain.h"

#include "h/config_internal.h"
#include "h/common.h"
#include "h/diagnostics.h"
#include "h/dir.h"
#include "h/main.h"
#include "h/world.h"
#include "h/time_info.h"
#include "h/serialization/serialization.h"

#include <stdio.h>
#include <string.h>
#include <inttypes.h>

/**
 *  @brief get world play time.
 *
 *  @internal
 *
 *  @param time_curr game session time, in milliseconds.
 *
 *  @return time played in world unpaused.
 */
static hhc_time_info world_play_time_get(u64 time_curr);

/**
 *  @brief initialize world directory and save to disk.
 *
 *  @internal
 *
 *  @return non-zero on failure and @ref *GAME_ERR is set accordingly.
 */
static u32 world_init(const str *name);

/**
 *  @brief respond to world-load request.
 *
 *  @internal
 *
 *  - loads world data requested if world exists, and creates new world if not.
 *  - registers player requested by @ref request_world_load().
 *
 *  @return non-zero on failure and @ref *GAME_ERR is set accordingly.
 */
static u32 world_load_request_respond(void);

/**
 *  @internal
 */
static u32 world_idle_func(void);

/**
 *  @internal
 */
static u32 world_load_func(void);

/**
 *  @internal
 */
static u32 world_generate_mandatory_chunks_func(void);

/**
 *  @internal
 */
static u32 world_save_func(void);

/**
 *  @internal
 */
static u32 world_enter_func(void);

/**
 *  @internal
 */
static u32 world_update_func(void);

/**
 *  @internal
 */
static u32 world_exit_func(void);

/**
 *  @brief serialize world state to disk.
 *
 *  @internal
 *
 *  @param path path to world save file.
 *
 *  @return non-zero on failure and @ref *GAME_ERR is set accordingly.
 */
static u32 world_state_serialize(const str *path);

/**
 *  @brief deserialize world state from disk.
 *
 *  @internal
 *
 *  @param path path to world save file.
 *
 *  @return non-zero on failure and @ref *GAME_ERR is set accordingly.
 */
static u32 world_state_deserialize(const str *path);

/**
 *  @internal
 */
static u32 (*world_status_func[STATUS_WORLD_COUNT])(void) =
{
    world_idle_func,
    world_load_func,
    world_generate_mandatory_chunks_func,
    world_save_func,
    world_enter_func,
    world_update_func,
    world_exit_func
};

hhc_world_info world_curr = {0};
u64 world_state_serialize_interval = WORLD_STATE_SERIALIZE_INTERVAL;

struct /* world_core */
{
    struct /* request */
    {
        struct /* world_load */
        {
            b8 requested;
            u64 seed;
            str name[FSL_ID_CAP];
            hhc_player *player;
        } world_load;

        b8 world_exit;
    } request;

    /* chunks generated required for the world to load, this is an accumulator */
    u32 chunks_mandatory;
    hhc_terrain_shaper_context terrain_shaper_context;
} world_core = {0};

static hhc_time_info world_play_time_get(u64 time_curr)
{
    hhc_time_info info = {0};
    static b8 pause_last = FALSE;
    static u64 pause_start = 0;
    static u64 pause_time = 0;

    if (core.flag.paused && !pause_last)
    {
        pause_last = TRUE;
        pause_start = time_curr;
    }

    if (!core.flag.paused && pause_last)
    {
        pause_last = FALSE;
        pause_time += time_curr - pause_start;
        pause_start = 0;
    }

    info.time = time_curr - pause_time;
    if (core.flag.paused)
        info.time -= time_curr - pause_start;

    info.hours = (((u64)(info.time * FSL_MSEC2SEC) / 60) % 60) / 60;
    info.minutes = ((u64)(info.time * FSL_MSEC2SEC) / 60) % 60;
    info.seconds = (u64)(info.time * FSL_MSEC2SEC) % 60;
    info.milliseconds = info.time % 1000;
    snprintf(info.str_time, FSL_TIME_STRING_MAX,
            "%03"PRIu64":%02"PRIu64":%02"PRIu64":%03"PRIu64"",
            info.hours,
            info.minutes,
            info.seconds,
            info.milliseconds);

    return info;
}

static u32 world_init(const str *name)
{
    str string[FSL_PATH_CAP] = {0};
    u32 i = 0;

    if (fsl_dir_is_exists(FSL_SESSION.bin_root, TRUE) != FSL_ERR_SUCCESS)
    {
        LOGERROR(HHC_ERR_WORLD_CREATION_FAIL,
                FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
                fsl_logger_stringf("Failed to Create World '%s', Root Directory Not Found", name));
        return *GAME_ERR;
    }

    if (fsl_dir_is_exists(GAME_DIR_NAME_WORLDS, TRUE) != FSL_ERR_SUCCESS)
    {
        LOGERROR(HHC_ERR_WORLD_CREATION_FAIL,
                FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
                fsl_logger_stringf("Failed to Create World '%s', World Directory Not Found", name));
        return *GAME_ERR;
    }

    snprintf(string, FSL_PATH_CAP, GAME_DIR_NAME_WORLDS"%s", name);
    fsl_slash_check(string);
    fsl_slash_posix(string);

    if (fsl_dir_is_exists(string, FALSE) == FSL_ERR_SUCCESS)
    {
        snprintf(world_curr.path, FSL_PATH_CAP, "%s", string);
        *GAME_ERR = HHC_ERR_WORLD_EXISTS;
        return *GAME_ERR;
    }

    fsl_dir_make(string);
    snprintf(world_curr.path, FSL_PATH_CAP, "%s", string);

    LOGDEBUG(FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
            fsl_logger_stringf("Creating World Directories '%s'..", world_curr.path));

    for (i = 0; i < DIR_WORLD_COUNT; ++i)
    {
        snprintf(string, FSL_PATH_CAP, "%s%s", world_curr.path, DIR_WORLD[i]);
        fsl_dir_make(string);
        if (*GAME_ERR != FSL_ERR_SUCCESS && *GAME_ERR != FSL_ERR_DIR_EXISTS)
            return *GAME_ERR;
    }

    LOGDEBUG(FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
            fsl_logger_stringf("World Created '%s'", name));

    *GAME_ERR = FSL_ERR_SUCCESS;
    return *GAME_ERR;
}

void request_world_load(const str *name, u64 seed, hhc_player *player)
{
    if (core.flag.world_loaded)
        return;

    if (!name)
    {
        LOGERROR(FSL_ERR_POINTER_NULL,
                FSL_FLAG_LOG_NO_VERBOSE,
                "Failed to Request World Load, No Name Provided");
        return;
    }

    if (!player)
    {
        LOGERROR(FSL_ERR_POINTER_NULL,
                FSL_FLAG_LOG_NO_VERBOSE,
                "Failed to Request World Load, No Player Provided");
        return;
    }

    world_core.request.world_load.requested = TRUE;
    world_core.request.world_load.seed = seed;
    world_core.request.world_load.player = player;
    snprintf(world_core.request.world_load.name, FSL_ID_CAP, "%s", name);
}

void request_world_exit(void)
{
    world_core.request.world_exit = TRUE;
}

void world_notify_chunk_dump(void)
{
    world_core.chunks_mandatory = 0;
}

static u32 world_load_request_respond(void)
{
    str str_temp[FSL_PATH_CAP] = {0};
    hhc_world_info *world = &world_curr;
    u64 seed = world_core.request.world_load.seed;
    str name[FSL_ID_CAP] = {0};

    snprintf(name, FSL_ID_CAP, "%s", world_core.request.world_load.name);
    world_curr.player = world_core.request.world_load.player;

    world_core.request.world_load.requested = FALSE;
    world_core.request.world_load.seed = 0;
    memset(world_core.request.world_load.name, 0, FSL_ID_CAP);
    world_core.request.world_load.player = NULL;

    world_init(name);
    if (*GAME_ERR != FSL_ERR_SUCCESS && *GAME_ERR != HHC_ERR_WORLD_EXISTS)
        goto cleanup;

    if (fsl_dir_is_exists(FSL_SESSION.bin_root, TRUE) != FSL_ERR_SUCCESS)
    {
        LOGERROR(HHC_ERR_WORLD_CREATION_FAIL,
                FSL_FLAG_LOG_NO_VERBOSE,
                fsl_logger_stringf("Failed to Load World '%s', Root Directory Not Found", name));
        goto cleanup;
    }

    if (fsl_dir_is_exists(GAME_DIR_NAME_WORLDS, TRUE) != FSL_ERR_SUCCESS)
    {
        LOGERROR(HHC_ERR_WORLD_CREATION_FAIL,
                FSL_FLAG_LOG_NO_VERBOSE,
                fsl_logger_stringf("Failed to Load World '%s', Directory '"GAME_DIR_NAME_WORLDS"' Not Found", name));
        goto cleanup;
    }

    snprintf(str_temp, FSL_PATH_CAP, GAME_DIR_NAME_WORLDS"%s", name);
    if (fsl_dir_is_exists(str_temp, TRUE) != FSL_ERR_SUCCESS)
    {
        LOGERROR(HHC_ERR_WORLD_CREATION_FAIL,
                FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
                fsl_logger_stringf("Failed to Load World '%s', World Not Found", name));
        goto cleanup;
    }

    snprintf(world->path, FSL_PATH_CAP, "%s", str_temp);
    fsl_slash_check(world->path);
    fsl_slash_posix(world->path);

    snprintf(str_temp, FSL_PATH_CAP, GAME_DIR_NAME_WORLDS"%s/"GAME_FILE_NAME_WORLD_STATE, name);
    snprintf(world->name, FSL_ID_CAP, "%s", name);

    if (fsl_file_is_exists(str_temp, FALSE) != FSL_ERR_SUCCESS)
    {
        world->state.create_time = fsl_time_raw_msec_get();

        if (!seed)
            seed = fsl_rand_u64(world->state.create_time);

        world->state.seed = seed;
#if MODE_INTERNAL_DAY_TIME_INITIALIZATION
        world->state.time = DAY_TIME_INITIALIZATION_PREFERENCE_MIN +
            seed % (u64)(DAY_TIME_INITIALIZATION_PREFERENCE_MAX -
                DAY_TIME_INITIALIZATION_PREFERENCE_MIN);
#else
        world->state.time = seed % (u64)(FSL_SEC2MSEC * SET_DAY_TICKS_MAX / WORLD_TICK_SPEED);
#endif /* MODE_INTERNAL_DAY_TIME_INITIALIZATION */
#if MODE_INTERNAL_TIME_TICK
        world->time = world_play_time_get(render->time * FSL_USEC2SEC -
                world->time_open + world->state.time);
#else
        world->time = world_play_time_get(world->state.time);
#endif /* MODE_INTERNAL_TIME_TICK */
        world->state.physics_material = fsl_physics_material_init(0.0, 0.0, 0.0,
                WORLD_DRAG_AIR, WORLD_DRAG_AIR, WORLD_DRAG_AIR, 0.0);
        world->state.gravity.z = -FSL_GRAVITY;

        if (world_state_serialize(str_temp) != FSL_ERR_SUCCESS)
            goto cleanup;
    }

    if (world_state_deserialize(str_temp) != FSL_ERR_SUCCESS)
        goto cleanup;

    terrain_init();

    *GAME_ERR = FSL_ERR_SUCCESS;
    return *GAME_ERR;

cleanup:

    memset(world->name, 0, FSL_ID_CAP);
    memset(world->path, 0, FSL_PATH_CAP);
    world_curr.player = NULL;
    return *GAME_ERR;
}

void world_update(void)
{
    world_status_func[world_curr.status]();
}

static u32 world_idle_func(void)
{
    if (world_core.request.world_load.requested)
    {
        if (world_load_request_respond() != FSL_ERR_SUCCESS)
            return *GAME_ERR;
        world_curr.status = STATUS_WORLD_LOADING;
    }
    return *GAME_ERR;
}

static u32 world_load_func(void)
{
    if (core.flag.world_loaded)
        goto cleanup;

    if (player_state_deserialize(&world_curr) != FSL_ERR_SUCCESS)
    {
        world_curr.player->state.time_world_enter = fsl_time_raw_msec_get();
        player_state_serialize(&world_curr);
    }

    if (chunking_init(&world_curr.player->state.ch_delta,
            TERRAIN_NOISE_COUNT + BIOME_NOISE_COUNT, 8) != FSL_ERR_SUCCESS)
        goto fail;

    if (terrain_shaper_context_init(&world_core.terrain_shaper_context, 1) != FSL_ERR_SUCCESS)
        goto fail;

    world_core.terrain_shaper_context.shaper[0].sampler_noise_axis_update_func[0] =
        sampler_noise_axis_update_2d;
    world_core.terrain_shaper_context.shaper[0].sampler_noise_axis_update_func[1] =
        sampler_noise_axis_update_2d;
    world_core.terrain_shaper_context.shaper[0].sampler_noise_axis_update_func[2] =
        sampler_noise_axis_update_2d;
    world_core.terrain_shaper_context.shaper[0].sampler_noise_bake_func =
        sampler_noise_bake;
    world_core.terrain_shaper_context.shaper[0].terrain_shape_func = terrain_shape;

    chunking_terrain_shaper_context_attach(&world_core.terrain_shaper_context);

    gui_graphs_bake();
    gui_request_menu_open(MENU_ID_WORLD_LOAD, FALSE);
    gui_menu_world_load_label_status_text_string_set("Loading World ...");

    LOGDEBUG(FSL_FLAG_LOG_NO_VERBOSE,
            fsl_logger_stringf("World Loaded '%s'", world_curr.name));

cleanup:

    world_curr.status = STATUS_WORLD_LOADING + 1;
    return *GAME_ERR;

fail:

    chunking_free();
    world_curr.status = STATUS_WORLD_EXITING;
    return *GAME_ERR;
}

static u32 world_generate_mandatory_chunks_func(void)
{
    u32 limit = 0;
    i32 percentage = 0;

    /* player camera shouldn't move when a menu is open,
     * so we pass this to the camera function.
     */
    b8 should_the_mouse_move_the_fucking_3d_camera = /* TODO: please make UI context management */
        !core.flag.super_debug;

    if (!MODE_INTERNAL_LOAD_CHUNKS)
        goto cleanup;

    limit = fsl_clamp_u64(chunk_order.len[settings.render_distance], 0, chunk_order.len[8]);

    if (world_core.chunks_mandatory >= limit)
        goto cleanup;

    settings.frame_budget = CHUNK_WORK_BUDGET_CRITICAL;
    world_core.chunks_mandatory += chunking_update(world_curr.player->state.ch,
            &world_curr.player->state.ch_delta, world_curr.player->hit);
    percentage = (i32)(((f32)world_core.chunks_mandatory / limit) * 100.0f);

    player_camera_movement_update(world_curr.player, render->mouse_delta,
            should_the_mouse_move_the_fucking_3d_camera);
    fsl_projection_perspective_update(world_curr.player->camera_ui,
            &world_curr.player->camera_ui.projection);

    gui_menu_world_load_label_status_text_string_set(fsl_stringf("Generating Mandatory Chunks [%d%%]", percentage));

    return *GAME_ERR;

cleanup:

    core.flag.hud = TRUE;
    core.flag.world_loaded = TRUE;
    settings.frame_budget = CHUNK_WORK_BUDGET_DEFAULT;
    world_curr.status = STATUS_WORLD_GENERATING_MANDATORY_CHUNKS + 1;
    return *GAME_ERR;
}

static u32 world_save_func(void)
{
    if (core.flag.world_entered)
    {
        world_state_serialize(fsl_stringf(GAME_DIR_NAME_WORLDS"%s/"GAME_FILE_NAME_WORLD_STATE,
                    world_curr.name));
        player_state_serialize(&world_curr);
    }

    if (world_core.request.world_exit)
        world_curr.status = STATUS_WORLD_EXITING;
    else
        world_curr.status = STATUS_WORLD_SAVING + 1;
    return *GAME_ERR;
}

static u32 world_enter_func(void)
{
    if (!core.flag.world_entered)
    {
        core.flag.world_entered = TRUE;
        gui_request_menu_open(MENU_ID_NONE, TRUE);
    }

    world_curr.time_open = render->time * FSL_USEC2SEC;

    LOGDEBUG(FSL_FLAG_LOG_NO_VERBOSE,
            fsl_logger_stringf("%s Entered the World", world_curr.player->state.name));

    world_curr.status = STATUS_WORLD_ENTERING + 1;
    return *GAME_ERR;
}

static u32 world_update_func(void)
{
    /* player camera shouldn't move when a menu is open,
     * so we pass this to the camera function.
     */
    b8 should_the_mouse_move_the_fucking_3d_camera = /* TODO: please make UI context management */
        !gui_menu_id_get() && !core.flag.super_debug;

    if (world_core.request.world_exit)
    {
        world_curr.status = STATUS_WORLD_SAVING;
        return *GAME_ERR;
    }

#if MODE_INTERNAL_TIME_TICK
    world_curr.time = world_play_time_get(render->time * FSL_USEC2SEC -
            world_curr.time_open + world_curr.state.time);
#else
    world_curr.time = world_play_time_get(world_curr.state.time);
#endif /* MODE_INTERNAL_TIME_TICK */
    world_curr.tick = (u64)((f64)world_curr.time.time * FSL_MSEC2SEC * WORLD_TICK_SPEED);
    world_curr.hour = (world_curr.tick % SET_DAY_TICKS_MAX) / 1000;
    world_curr.minute = ((world_curr.tick * 60) / 1000) % 60;
    world_curr.days = world_curr.tick / SET_DAY_TICKS_MAX;

    player_update(world_curr.player, time_delta_get());
    player_camera_movement_update(world_curr.player,
            render->mouse_delta, should_the_mouse_move_the_fucking_3d_camera);

    if (MODE_INTERNAL_LOAD_CHUNKS)
        world_core.chunks_mandatory += chunking_update(world_curr.player->state.ch,
                &world_curr.player->state.ch_delta,
                world_curr.player->hit);
    player_target_update(world_curr.player);

    fsl_projection_perspective_update(world_curr.player->camera_hud,
            &world_curr.player->camera_hud.projection);
    fsl_projection_perspective_update(world_curr.player->camera_ui,
            &world_curr.player->camera_ui.projection);

    if (fsl_on_time_interval(&world_state_serialize_interval,
                WORLD_STATE_SERIALIZE_INTERVAL, render->time))
    {
        world_state_serialize(fsl_stringf("%s"GAME_FILE_NAME_WORLD_STATE, world_curr.path));
        player_state_serialize(&world_curr);
    }

    return *GAME_ERR;
}

static u32 world_exit_func(void)
{
    hhc_world_info noworld = {0};

    world_core.request.world_exit = FALSE;

    core.flag.world_loaded = FALSE;
    core.flag.world_entered = FALSE;

    core.debug.trans_blocks = FALSE;
    core.debug.chunk_bounds = FALSE;
    core.debug.chunk_gizmo = FALSE;
    core.debug.chunk_gizmo_legend = FALSE;
    core.debug.chunk_scheduler_visualizer = FALSE;
    terrain_shaper_context_free(&world_core.terrain_shaper_context);

    gui_request_menu_open(MENU_ID_TITLE, TRUE);
    world_curr.status = STATUS_WORLD_IDLE;
    LOGDEBUG(FSL_FLAG_LOG_NO_VERBOSE,
            fsl_logger_stringf("World Exited '%s', Time Played [%s]", world_curr.name, world_curr.time.str_time));

    world_curr = noworld;
    return *GAME_ERR;
}

static u32 world_state_serialize(const str *path)
{
    hhc_format_head head = {0};
    hhc_world_info *world = &world_curr;
    u64 file_len_pos = 0;
    u64 hash_pos = 0;
    u8 *data = NULL;
    u64 cursor = 0;
    u32 err_cache = 0;

    head.magic = WORLD_STATE_MAGIC;
    head.version = WORLD_STATE_VERSION;

    if (fsl_mem_alloc((void*)&data, sizeof(hhc_world_state) + sizeof(hhc_format_head),
                "world_state_serialize().data") != FSL_ERR_SUCCESS)
        return *GAME_ERR;

    head.mtime = fsl_time_raw_msec_get();
    cursor += fsl_write_be_u32(data + cursor, head.magic);
    cursor += fsl_write_be_u32(data + cursor, head.version);
    cursor += fsl_write_be_u64(data + cursor, head.mtime);
    file_len_pos = cursor;
    cursor += 8;
    hash_pos = cursor;
    cursor += 8;

    cursor += fsl_write_be_u64(data + cursor, world->state.id);
    cursor += fsl_write_be_u32(data + cursor, world->state.type);
    cursor += fsl_write_be_u64(data + cursor, world->state.seed);
    cursor += fsl_write_be_u64(data + cursor, world->state.create_time);
    cursor += fsl_write_be_u64(data + cursor, world->time.time);
    cursor += fsl_write_be_f64(data + cursor, world->state.physics_material.friction.x);
    cursor += fsl_write_be_f64(data + cursor, world->state.physics_material.friction.y);
    cursor += fsl_write_be_f64(data + cursor, world->state.physics_material.friction.z);
    cursor += fsl_write_be_f64(data + cursor, world->state.physics_material.drag.x);
    cursor += fsl_write_be_f64(data + cursor, world->state.physics_material.drag.y);
    cursor += fsl_write_be_f64(data + cursor, world->state.physics_material.drag.z);
    cursor += fsl_write_be_f64(data + cursor, world->state.physics_material.bounciness);
    cursor += fsl_write_be_f64(data + cursor, world->state.gravity.x);
    cursor += fsl_write_be_f64(data + cursor, world->state.gravity.y);
    cursor += fsl_write_be_f64(data + cursor, world->state.gravity.z);

    fsl_write_be_u64(data + file_len_pos, cursor);
    head.hash = fsl_hash_fnv1a_u64(data, HHC_FORMAT_HEAD_HASH_LEN);
    fsl_write_be_u64(data + hash_pos, head.hash);

    if (fsl_file_write(path, cursor, data, FALSE, FALSE) != FSL_ERR_SUCCESS)
        goto cleanup;

    LOGTRACE(FSL_FLAG_LOG_NO_VERBOSE,
            fsl_logger_stringf("World State Serialized '%s"GAME_FILE_NAME_WORLD_STATE"'", world->path));

    fsl_mem_free((void*)&data, cursor, "world_state_serialize().data");
    *GAME_ERR = FSL_ERR_SUCCESS;
    return *GAME_ERR;

cleanup:

    err_cache = *GAME_ERR;
    fsl_mem_free((void*)&data, cursor, "world_state_serialize().data");
    *GAME_ERR = err_cache;
    return err_cache;
}

static u32 world_state_deserialize(const str *path)
{
    hhc_format_head head = {0};
    hhc_world_info *world = &world_curr;
    u8 *data = NULL;
    u64 cursor = 0;
    u64 len = 0;
    u32 err_cache = 0;

    len = fsl_file_contents_get(path, (void*)&data, FALSE);
    if (*GAME_ERR != FSL_ERR_SUCCESS || !data)
        return *GAME_ERR;

    cursor += fsl_read_be_buf_u32(data + cursor, &head.magic, 1);
    cursor += fsl_read_be_buf_u32(data + cursor, &head.version, 1);
    cursor += fsl_read_be_buf_u64(data + cursor, &head.mtime, 1);
    cursor += fsl_read_be_buf_u64(data + cursor, &head.file_len, 1);
    cursor += fsl_read_be_buf_u64(data + cursor, &head.hash, 1);

    if (head.magic != WORLD_STATE_MAGIC)
    {
        LOGERROR(HHC_ERR_STATE_FORMAT_UNKNOWN,
                FSL_FLAG_LOG_NO_VERBOSE,
                fsl_logger_stringf("Failed to Deserialize World State '%s', Format Unknown", world->name));
        goto cleanup;
    }

    if (head.version > WORLD_STATE_VERSION)
    {
        LOGERROR(HHC_ERR_STATE_VERSION_UNKNOWN,
                FSL_FLAG_LOG_NO_VERBOSE,
                fsl_logger_stringf("Failed to Deserialize World State '%s', Format Version Bigger than Current Supported Version", world->name));
        goto cleanup;
    }

    if (head.hash != fsl_hash_fnv1a_u64(data, HHC_FORMAT_HEAD_HASH_LEN))
    {
        LOGERROR(HHC_ERR_STATE_FORMAT_CORRUPT,
                FSL_FLAG_LOG_NO_VERBOSE,
                fsl_logger_stringf("Failed to Deserialize World State '%s', Format Corrupted", world->name));
        goto cleanup;
    }

    switch (head.version)
    {
        case WORLD_STATE_VERSION_1:
            cursor += fsl_read_be_buf_u64(data + cursor, &world->state.id, 1);
            cursor += fsl_read_be_buf_u32(data + cursor, &world->state.type, 1);
            cursor += fsl_read_be_buf_u64(data + cursor, &world->state.seed, 1);
            cursor += fsl_read_be_buf_u64(data + cursor, &world->state.create_time, 1);
            cursor += fsl_read_be_buf_u64(data + cursor, &world->state.time, 1);
            cursor += fsl_read_be_buf_f64(data + cursor, &world->state.physics_material.friction.x, 1);
            cursor += fsl_read_be_buf_f64(data + cursor, &world->state.physics_material.friction.y, 1);
            cursor += fsl_read_be_buf_f64(data + cursor, &world->state.physics_material.friction.z, 1);
            cursor += fsl_read_be_buf_f64(data + cursor, &world->state.physics_material.drag.x, 1);
            cursor += fsl_read_be_buf_f64(data + cursor, &world->state.physics_material.drag.y, 1);
            cursor += fsl_read_be_buf_f64(data + cursor, &world->state.physics_material.drag.z, 1);
            cursor += fsl_read_be_buf_f64(data + cursor, &world->state.physics_material.bounciness, 1);
            cursor += fsl_read_be_buf_f64(data + cursor, &world->state.gravity.x, 1);
            cursor += fsl_read_be_buf_f64(data + cursor, &world->state.gravity.y, 1);
            cursor += fsl_read_be_buf_f64(data + cursor, &world->state.gravity.z, 1);
            break;

        default:
            LOGERROR(FSL_FLAG_LOG_NO_VERBOSE,
                    HHC_ERR_STATE_VERSION_UNKNOWN,
                    fsl_logger_stringf("Failed to Deserialize World State '%s', Format Version Unknown", world->name));
            goto cleanup;
            break;
    }

    LOGTRACE(FSL_FLAG_LOG_NO_VERBOSE,
            fsl_logger_stringf("World State Deserialized '%s"GAME_FILE_NAME_WORLD_STATE"'", world->path));

    fsl_mem_free((void*)&data, len, "world_state_deserialize().data");

    *GAME_ERR = FSL_ERR_SUCCESS;
    return *GAME_ERR;

cleanup:

    err_cache = *GAME_ERR;
    fsl_mem_free((void*)&data, len, "world_state_deserialize().data");
    *GAME_ERR = err_cache;
    return *GAME_ERR;
}
