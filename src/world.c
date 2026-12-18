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

#include <stdio.h>
#include <string.h>
#include <math.h>

hhc_world_info world_curr = {0};

u32 world_init(str *name, u64 seed, hhc_player *p)
{
    if (core.flag.world_loaded)
        return *GAME_ERR;

    world_dir_init(name);
    if (*GAME_ERR != FSL_ERR_SUCCESS && *GAME_ERR != HHC_ERR_WORLD_EXISTS)
        return *GAME_ERR;

    if (world_load(&world_curr, name, seed) != FSL_ERR_SUCCESS)
        return *GAME_ERR;

    if (chunking_init(&p->ch_delta) != FSL_ERR_SUCCESS)
        return *GAME_ERR;

    gui_graphs_bake();

    player_set_spawn(p, 8, 8, 8);
    player_spawn(p, TRUE);

    core.flag.hud = TRUE;
    core.flag.world_loaded = TRUE;
    gui_request_menu_open(MENU_ID_NONE);

    *GAME_ERR = FSL_ERR_SUCCESS;
    return *GAME_ERR;
}

u32 world_dir_init(const str *world_name)
{
    str string[FSL_PATH_CAP] = {0};
    u32 i = 0;

    if (!strlen(world_name))
    {
        LOGERROR(FSL_ERR_POINTER_NULL,
                FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
                "World Name Cannot Be Empty");
        return *GAME_ERR;
    }

    if (!strlen(world_name))
    {
        *GAME_ERR = FSL_ERR_POINTER_NULL;
        return *GAME_ERR;
    }

    if (fsl_dir_is_exists(FSL_SESSION.bin_root, TRUE) != FSL_ERR_SUCCESS)
    {
        LOGERROR(HHC_ERR_WORLD_CREATION_FAIL,
                FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
                fsl_logger_stringf("Failed to Create World '%s', Root Directory Not Found", world_name));
        return *GAME_ERR;
    }

    if (fsl_dir_is_exists(GAME_DIR_NAME_WORLDS, TRUE) != FSL_ERR_SUCCESS)
    {
        LOGERROR(HHC_ERR_WORLD_CREATION_FAIL,
                FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
                fsl_logger_stringf("Failed to Create World '%s', World Directory Not Found", world_name));
        return *GAME_ERR;
    }

    snprintf(string, FSL_PATH_CAP, GAME_DIR_NAME_WORLDS"%s", world_name);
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
            fsl_logger_stringf("World Created '%s'", world_name));

    *GAME_ERR = FSL_ERR_SUCCESS;
    return *GAME_ERR;
}

u32 world_load(hhc_world_info *world, const str *world_name, u64 seed)
{
    str str_temp[FSL_PATH_CAP] = {0};

    if (!world_name)
    {
        LOGERROR(FSL_ERR_POINTER_NULL,
                FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
                "Failed to Load World, World Name Empty");
        return *GAME_ERR;
    }

    if (fsl_dir_is_exists(FSL_SESSION.bin_root, TRUE) != FSL_ERR_SUCCESS)
    {
        LOGERROR(HHC_ERR_WORLD_CREATION_FAIL,
                FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
                fsl_logger_stringf("Failed to Load World '%s', Root Directory Not Found", world_name));
        return *GAME_ERR;
    }

    if (fsl_dir_is_exists(GAME_DIR_NAME_WORLDS, TRUE) != FSL_ERR_SUCCESS)
    {
        LOGERROR(HHC_ERR_WORLD_CREATION_FAIL,
                FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
                fsl_logger_stringf("Failed to Load World '%s', Directory '"GAME_DIR_NAME_WORLDS"' Not Found", world_name));
        return *GAME_ERR;
    }

    snprintf(str_temp, FSL_PATH_CAP, GAME_DIR_NAME_WORLDS"%s", world_name);
    if (fsl_dir_is_exists(str_temp, TRUE) != FSL_ERR_SUCCESS)
    {
        LOGERROR(HHC_ERR_WORLD_CREATION_FAIL,
                FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
                fsl_logger_stringf("Failed to Load World '%s', World Not Found", world_name));
        return *GAME_ERR;
    }

    snprintf(str_temp, FSL_PATH_CAP, GAME_DIR_NAME_WORLDS"%s/"GAME_FILE_NAME_WORLD_STATE,
            world_name);
    snprintf(world->name, FSL_ID_CAP, "%s", world_name);

    if (fsl_file_is_exists(str_temp, FALSE) != FSL_ERR_SUCCESS)
    {
        if (!seed)
            seed = fsl_rand_u64(fsl_time_raw_nsec_get());

        world->state.data.seed = seed;
        world->state.data.create_time = fsl_time_raw_msec_get();
        world->state.data.tick = seed % SET_DAY_TICKS_MAX;
        world->state.data.physics_material = fsl_physics_material_init(0.0, 0.0, 0.0,
                WORLD_DRAG_AIR, WORLD_DRAG_AIR, WORLD_DRAG_AIR, 0.0);
        world->state.data.gravity.z = -FSL_GRAVITY;

        if (world_state_serialize(world, str_temp) != FSL_ERR_SUCCESS)
            goto cleanup;
    }

    if (world_state_deserialize(world, str_temp) != FSL_ERR_SUCCESS)
        goto cleanup;

    LOGDEBUG(FSL_FLAG_LOG_NO_VERBOSE,
            fsl_logger_stringf("World Loaded '%s'", world_name));

    terrain_init();

    *GAME_ERR = FSL_ERR_SUCCESS;
    return *GAME_ERR;

cleanup:

    memset(world->name, 0, FSL_ID_CAP);
    return *GAME_ERR;
}

u32 world_state_serialize(hhc_world_info *world, str *file_path)
{
    u32 magic = WORLD_STATE_MAGIC;
    u32 version = WORLD_STATE_VERSION;
    u64 mtime = 0;
    u64 file_len_pos = 0;
    u64 hash = 0;
    u64 hash_pos = 0;
    u8 *data = NULL;
    u64 cursor = 0;
    u32 err_cache = 0;

    if (fsl_mem_alloc((void*)&data, sizeof(hhc_world_state),
                "world_state_serialize().data") != FSL_ERR_SUCCESS)
        return *GAME_ERR;

    mtime = fsl_time_raw_msec_get();

    cursor += fsl_write_le_u32(data + cursor, magic);
    cursor += fsl_write_le_u32(data + cursor, version);
    cursor += fsl_write_le_u64(data + cursor, mtime);
    file_len_pos = cursor;
    cursor += 8;
    hash_pos = cursor;
    cursor += 8;
    cursor += fsl_write_le_u64(data + cursor, world->state.data.id);
    cursor += fsl_write_le_u32(data + cursor, world->state.data.type);
    cursor += fsl_write_le_u64(data + cursor, world->state.data.create_time);
    cursor += fsl_write_le_u64(data + cursor, world->state.data.tick);
    cursor += fsl_write_le_f64(data + cursor, world->state.data.physics_material.friction.x);
    cursor += fsl_write_le_f64(data + cursor, world->state.data.physics_material.friction.y);
    cursor += fsl_write_le_f64(data + cursor, world->state.data.physics_material.friction.z);
    cursor += fsl_write_le_f64(data + cursor, world->state.data.physics_material.drag.x);
    cursor += fsl_write_le_f64(data + cursor, world->state.data.physics_material.drag.y);
    cursor += fsl_write_le_f64(data + cursor, world->state.data.physics_material.drag.z);
    cursor += fsl_write_le_f64(data + cursor, world->state.data.physics_material.bounciness);
    cursor += fsl_write_le_f64(data + cursor, world->state.data.gravity.x);
    cursor += fsl_write_le_f64(data + cursor, world->state.data.gravity.y);
    cursor += fsl_write_le_f64(data + cursor, world->state.data.gravity.z);

    fsl_write_le_u64(data + file_len_pos, cursor);
    hash = fsl_hash_fnv1a_u64(data, HHC_FORMAT_HEAD_HASH_LEN);
    fsl_write_le_u64(data + hash_pos, hash);

    if (fsl_file_write(file_path, cursor, data, FALSE, FALSE) != FSL_ERR_SUCCESS)
        goto cleanup;

    world->state.head.magic = magic;
    world->state.head.version = version;
    world->state.head.mtime = mtime;
    world->state.head.file_len = cursor;
    world->state.head.hash = hash;

    fsl_mem_free((void*)&data, cursor, "world_state_serialize().data");
    *GAME_ERR = FSL_ERR_SUCCESS;
    return *GAME_ERR;

cleanup:

    err_cache = *GAME_ERR;
    fsl_mem_free((void*)&data, cursor, "world_state_serialize().data");
    *GAME_ERR = err_cache;
    return err_cache;
}

u32 world_state_deserialize(hhc_world_info *world, str *file_path)
{
    u32 magic = 0;
    u32 version = 0;
    u64 mtime = 0;
    u64 file_len = 0;
    u64 hash = 0;
    u8 *data = NULL;
    u64 cursor = 0;
    u64 len = 0;
    u32 err_cache = 0;

    len = fsl_file_contents_get(file_path, (void*)&data, FALSE);
    if (*GAME_ERR != FSL_ERR_SUCCESS || !data)
        return *GAME_ERR;

    cursor += fsl_read_le_buf_u32(data + cursor, &magic, 1);
    cursor += fsl_read_le_buf_u32(data + cursor, &version, 1);
    cursor += fsl_read_le_buf_u64(data + cursor, &mtime, 1);
    cursor += fsl_read_le_buf_u64(data + cursor, &file_len, 1);
    cursor += fsl_read_le_buf_u64(data + cursor, &hash, 1);

    if (magic != WORLD_STATE_MAGIC)
    {
        LOGERROR(HHC_ERR_WORLD_STATE_FORMAT_UNKNOWN,
                FSL_FLAG_LOG_NO_VERBOSE,
                fsl_logger_stringf("Failed to Deserialize World State '%s', Format Unknown", world->name));
        goto cleanup;
    }

    if (hash != fsl_hash_fnv1a_u64(data, HHC_FORMAT_HEAD_HASH_LEN))
    {
        LOGERROR(HHC_ERR_WORLD_STATE_FORMAT_CORRUPT,
                FSL_FLAG_LOG_NO_VERBOSE,
                fsl_logger_stringf("Failed to Deserialize World State '%s', Format Corrupted", world->name));
        goto cleanup;
    }

    switch (version)
    {
        case WORLD_STATE_VERSION_1:
            world->state.head.magic = magic;
            world->state.head.version = version;
            world->state.head.mtime = mtime;
            world->state.head.file_len = file_len;
            world->state.head.hash = hash;
            cursor += fsl_read_le_buf_u64(data + cursor, &world->state.data.id, 1);
            cursor += fsl_read_le_buf_u32(data + cursor, &world->state.data.type, 1);
            cursor += fsl_read_le_buf_u64(data + cursor, &world->state.data.create_time, 1);
            cursor += fsl_read_le_buf_u64(data + cursor, &world->state.data.tick, 1);
            cursor += fsl_read_le_buf_f64(data + cursor, &world->state.data.physics_material.friction.x, 1);
            cursor += fsl_read_le_buf_f64(data + cursor, &world->state.data.physics_material.friction.y, 1);
            cursor += fsl_read_le_buf_f64(data + cursor, &world->state.data.physics_material.friction.z, 1);
            cursor += fsl_read_le_buf_f64(data + cursor, &world->state.data.physics_material.drag.x, 1);
            cursor += fsl_read_le_buf_f64(data + cursor, &world->state.data.physics_material.drag.y, 1);
            cursor += fsl_read_le_buf_f64(data + cursor, &world->state.data.physics_material.drag.z, 1);
            cursor += fsl_read_le_buf_f64(data + cursor, &world->state.data.physics_material.bounciness, 1);
            cursor += fsl_read_le_buf_f64(data + cursor, &world->state.data.gravity.x, 1);
            cursor += fsl_read_le_buf_f64(data + cursor, &world->state.data.gravity.y, 1);
            cursor += fsl_read_le_buf_f64(data + cursor, &world->state.data.gravity.z, 1);
            world->tick_start = world->state.data.tick;
            world->days = world->state.data.tick / SET_DAY_TICKS_MAX;
            break;

        default:
            LOGERROR(FSL_FLAG_LOG_NO_VERBOSE,
                    HHC_ERR_WORLD_STATE_VERSION_UNKNOWN,
                    fsl_logger_stringf("Failed to Deserialize World State '%s', Format Version Unknown", world->name));
            goto cleanup;
            break;
    }

    fsl_mem_free((void*)&data, len, "world_state_deserialize().data");

    *GAME_ERR = FSL_ERR_SUCCESS;
    return *GAME_ERR;

cleanup:

    err_cache = *GAME_ERR;
    fsl_mem_free((void*)&data, len, "world_state_deserialize().data");
    *GAME_ERR = err_cache;
    return *GAME_ERR;
}

void world_exit(void)
{
    hhc_world_info noworld = {0};

    if (!core.flag.world_loaded)
        return;

    core.flag.world_loaded = FALSE;

    core.debug.trans_blocks = FALSE;
    core.debug.chunk_bounds = FALSE;
    core.debug.chunk_gizmo = FALSE;
    core.debug.chunk_gizmo_legend = FALSE;
    core.debug.chunk_scheduler_visualizer = FALSE;

    world_state_serialize(&world_curr,
            fsl_stringf(GAME_DIR_NAME_WORLDS"%s/"GAME_FILE_NAME_WORLD_STATE,
                world_curr.name));
    /*
    player_state_serialize(&player,
            fsl_stringf(GAME_DIR_NAME_WORLDS"%s/"GAME_FILE_NAME_PLAYER_STATE,
                world_curr.name));
    */

    LOGDEBUG(FSL_FLAG_LOG_NO_VERBOSE,
            fsl_logger_stringf("World Exited '%s'", world_curr.name));

    world_curr = noworld;
}

void world_update(hhc_player *p)
{
    /* player camera shouldn't move when a menu is open,
     * so we pass this to the camera function.
     */
    b8 should_the_mouse_move_the_3d_camera =
        !gui_menu_id_get() && !core.flag.super_debug && !(p->flag & FLAG_PLAYER_DEAD);

    world_curr.state.data.tick = world_curr.tick_start +
        (u64)((f64)settings.play_time.time * FSL_NSEC2SEC * WORLD_TICK_SPEED);
    world_curr.days = world_curr.state.data.tick / SET_DAY_TICKS_MAX;

    player_update(p, 1.0 - exp(-1.0 * render->time_delta_f));
    player_camera_movement_update(p, render->mouse_delta, should_the_mouse_move_the_3d_camera);

    if (MODE_INTERNAL_LOAD_CHUNKS &&
            fsl_dir_is_exists(fsl_stringf("%s"GAME_DIR_WORLD_NAME_CHUNKS,
                    world_curr.path), TRUE) == FSL_ERR_SUCCESS)
        chunking_update(p->ch, &p->ch_delta, p->hit);
    player_target_update(p);

    fsl_projection_perspective_update(p->camera_hud, &p->camera_hud.projection);
    fsl_projection_perspective_update(p->camera_ui, &p->camera_ui.projection);
}
