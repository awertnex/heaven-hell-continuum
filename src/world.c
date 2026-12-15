#include "deps/fossil/common/session.h"
#include "deps/fossil/common/limits.h"
#include "deps/fossil/assets/assets.h"
#include "deps/fossil/file_io/file_io.h"
#include "deps/fossil/logger/logger.h"
#include "deps/fossil/math/math.h"
#include "deps/fossil/memory/memory.h"
#include "deps/fossil/physics/transform.h"
#include "deps/fossil/string/string.h"
#include "deps/fossil/time/time.h"

#include "chunking/chunking.h"
#include "chunking/chunking_internal.h"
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
                "World Name Cannot Be Empty\n");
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
                fsl_logger_stringf("Failed to Create World '%s', Root Directory Not Found\n", world_name));
        return *GAME_ERR;
    }

    if (fsl_dir_is_exists(GAME_DIR_NAME_WORLDS, TRUE) != FSL_ERR_SUCCESS)
    {
        LOGERROR(HHC_ERR_WORLD_CREATION_FAIL,
                FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
                fsl_logger_stringf("Failed to Create World '%s', World Directory Not Found\n", world_name));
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
            fsl_logger_stringf("Creating World Directories '%s'..\n", world_curr.path));

    for (i = 0; i < DIR_WORLD_COUNT; ++i)
    {
        snprintf(string, FSL_PATH_CAP, "%s%s", world_curr.path, DIR_WORLD[i]);
        fsl_dir_make(string);
        if (*GAME_ERR != FSL_ERR_SUCCESS && *GAME_ERR != FSL_ERR_DIR_EXISTS)
            return *GAME_ERR;
    }

    LOGDEBUG(FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
            fsl_logger_stringf("World Created '%s'\n", world_name));

    *GAME_ERR = FSL_ERR_SUCCESS;
    return *GAME_ERR;
}

u32 world_load(hhc_world_info *world, const str *world_name, u64 seed)
{
    str str_temp[FSL_PATH_CAP] = {0};
    hhc_world_save_data nosave_data = {0};

    if (!world_name)
    {
        LOGERROR(FSL_ERR_POINTER_NULL,
                FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
                "Failed to Load World, World Name Empty\n");
        return *GAME_ERR;
    }

    if (fsl_dir_is_exists(FSL_SESSION.bin_root, TRUE) != FSL_ERR_SUCCESS)
    {
        LOGERROR(HHC_ERR_WORLD_CREATION_FAIL,
                FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
                fsl_logger_stringf("Failed to Load World '%s', Root Directory Not Found\n", world_name));
        return *GAME_ERR;
    }

    if (fsl_dir_is_exists(GAME_DIR_NAME_WORLDS, TRUE) != FSL_ERR_SUCCESS)
    {
        LOGERROR(HHC_ERR_WORLD_CREATION_FAIL,
                FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
                fsl_logger_stringf("Failed to Load World '%s', Directory '"GAME_DIR_NAME_WORLDS"' Not Found\n", world_name));
        return *GAME_ERR;
    }

    snprintf(str_temp, FSL_PATH_CAP, GAME_DIR_NAME_WORLDS"%s", world_name);
    if (fsl_dir_is_exists(str_temp, TRUE) != FSL_ERR_SUCCESS)
    {
        LOGERROR(HHC_ERR_WORLD_CREATION_FAIL,
                FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
                fsl_logger_stringf("Failed to Load World '%s', World Not Found\n", world_name));
        return *GAME_ERR;
    }

    terrain_init();

    snprintf(str_temp, FSL_PATH_CAP, GAME_DIR_NAME_WORLDS"%s/"GAME_FILE_NAME_WORLD_SAVE_DATA,
            world_name);

    if (fsl_file_is_exists(str_temp, FALSE) != FSL_ERR_SUCCESS)
    {
        if (!seed)
            seed = fsl_rand_u64(fsl_time_raw_nsec_get());

        world->save_data.version = WORLD_SAVE_DATA_VERSION;
        world->save_data.data.type = 0;
        world->save_data.data.seed = seed;
        world->save_data.data.create_time = fsl_time_raw_msec_get() * FSL_MSEC2SEC;
        world->save_data.data.tick = fsl_rand_u64(seed) % SET_DAY_TICKS_MAX;
        world->save_data.data.physics_material = world->physics_material;
        world->save_data.data.gravity = world->gravity;
        world->save_data.data.physics_material = fsl_physics_material_init(0.0, 0.0, 0.0,
                WORLD_DRAG_AIR, WORLD_DRAG_AIR, WORLD_DRAG_AIR, 0.0);
        world->save_data.data.gravity.z = -FSL_GRAVITY;

        if (fsl_file_write(str_temp, sizeof(hhc_world_save_data),
                    &world->save_data, TRUE, TRUE) != FSL_ERR_SUCCESS)
        {
            world->save_data = nosave_data;
            return *GAME_ERR;
        }
    }

    world->save_data = world_save_data_deserialize(str_temp);
    if (!world->save_data.version)
        return *GAME_ERR;

    snprintf(world->name, FSL_ID_CAP, "%s", world_name);
    world->type = world->save_data.data.type;
    world->seed = world->save_data.data.seed;
    world->tick_start = world->save_data.data.tick;
    world->days = world->save_data.data.tick / SET_DAY_TICKS_MAX;
    world->physics_material = world->save_data.data.physics_material;
    world->gravity = world->save_data.data.gravity;

    LOGDEBUG(FSL_FLAG_LOG_NO_VERBOSE,
            fsl_logger_stringf("World Loaded '%s'\n", world_name));

    *GAME_ERR = FSL_ERR_SUCCESS;
    return *GAME_ERR;
}

void world_save_data_serialize(str *world_path)
{
    world_curr.save_data.version = WORLD_SAVE_DATA_VERSION;
    world_curr.save_data.data.type = world_curr.type;
    world_curr.save_data.data.seed = world_curr.seed;
    world_curr.save_data.data.tick = world_curr.tick;
    world_curr.save_data.data.physics_material = world_curr.physics_material;
    world_curr.save_data.data.gravity = world_curr.gravity;

    if (fsl_file_write(world_path, sizeof(hhc_world_save_data),
                &world_curr.save_data, TRUE, TRUE) != FSL_ERR_SUCCESS)
        return;
}

hhc_world_save_data world_save_data_deserialize(str *world_path)
{
    hhc_world_save_data_version version = 0;
    hhc_world_save_data world_save_data = {0};
    u8 *file_contents = {0};
    u64 file_len = 0;

    file_len = fsl_file_contents_get(world_path, (void*)&file_contents, TRUE);
    if (*GAME_ERR != FSL_ERR_SUCCESS || !file_contents)
        return world_save_data;

    version = *(hhc_world_save_data_version*)file_contents;

    switch (version)
    {
        case WORLD_SAVE_DATA_VERSION_1:
            world_save_data = *(hhc_world_save_data*)file_contents;
            break;

        default:
            LOGERROR(FSL_FLAG_LOG_NO_VERBOSE,
                    HHC_ERR_WORLD_SAVE_DATA_VERSION_UNKNOWN,
                    "Failed to Load World Save Data, Save Data File Version Unknown\n");
            break;
    }

    fsl_mem_free((void*)&file_contents, file_len, "world_save_data_deserialize().file_contents");
    return world_save_data;
}

void world_exit(void)
{
    hhc_world_info noworld = {0};

    core.flag.world_loaded = FALSE;

    core.debug.trans_blocks = FALSE;
    core.debug.chunk_bounds = FALSE;
    core.debug.chunk_gizmo = FALSE;
    core.debug.chunk_gizmo_legend = FALSE;
    core.debug.chunk_scheduler_visualizer = FALSE;

    LOGDEBUG(FSL_FLAG_LOG_NO_VERBOSE,
            fsl_logger_stringf("World Exited '%s'\n", world_curr.name));

    world_save_data_serialize(fsl_stringf(GAME_DIR_NAME_WORLDS"%s/"GAME_FILE_NAME_WORLD_SAVE_DATA,
                world_curr.name));

    world_curr = noworld;
}

void world_update(hhc_player *p)
{
    /* player camera shouldn't move when a menu is open,
     * so we pass this to the camera function.
     */
    b8 should_the_mouse_move_the_3d_camera =
        !gui_menu_id_get() && !core.flag.super_debug && !(p->flag & FLAG_PLAYER_DEAD);

    world_curr.tick = world_curr.tick_start +
        (u64)((f64)settings.play_time.time * FSL_NSEC2SEC * WORLD_TICK_SPEED);
    world_curr.days = world_curr.tick / SET_DAY_TICKS_MAX;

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
