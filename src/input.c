#include "deps/fossil/input/input.h"
#include "deps/fossil/logger/logger.h"
#include "deps/fossil/math/math.h"

#include "chunking/chunking.h"
#include "gui/gui_menus.h"
#include "settings/settings.h"

#include "h/main.h"
#include "h/input.h"
#include "h/player.h"
#include "h/world.h"

#include <math.h>

/* ---- movement ------------------------------------------------------------ */

fsl_key_bind bind_walk_forward = {0};
fsl_key_bind bind_walk_backward = {0};
fsl_key_bind bind_strafe_left = {0};
fsl_key_bind bind_strafe_right = {0};
fsl_key_bind bind_jump = {0};
fsl_key_bind bind_sprint = {0};
fsl_key_bind bind_sneak = {0};

/* ---- gameplay ------------------------------------------------------------ */

fsl_key_bind bind_attack_or_destroy = {0};
fsl_key_bind bind_build_or_use = {0};
fsl_key_bind bind_sample_block = {0};
fsl_key_bind bind_drop_item = {0};
fsl_key_bind bind_hotbar[2][CONTAINER_HOTBAR_SLOTS_MAX] = {0};
fsl_key_bind bind_inventory = {0};

/* ---- miscellaneous ------------------------------------------------------- */

fsl_key_bind bind_pause = {0};
fsl_key_bind bind_command_line = {0};
fsl_key_bind bind_toggle_hud = {0};
fsl_key_bind bind_take_screenshot = {0};
fsl_key_bind bind_toggle_debug = {0};
fsl_key_bind bind_toggle_cinematic_motion = {0};
fsl_key_bind bind_toggle_perspective = {0};
fsl_key_bind bind_toggle_fullscreen = {0};
fsl_key_bind bind_zoom = {0};
fsl_key_bind bind_toggle_flashlight = {0};

/* ---- debug & menu -------------------------------------------------------- */

/* TODO: navigate menus with arrow keys.
 */
fsl_key_bind bind_left = {0};
fsl_key_bind bind_right = {0};
fsl_key_bind bind_down = {0};
fsl_key_bind bind_up = {0};

fsl_key_bind bind_toggle_super_debug = {0};

void input_init(void)
{
    /* ---- movement -------------------------------------------------------- */

    bind_walk_forward = fsl_key_bind_init(FSL_KEY_W, 0, 0, 0, 0);
    bind_walk_backward = fsl_key_bind_init(FSL_KEY_S, 0, 0, 0, 0);
    bind_strafe_left = fsl_key_bind_init(FSL_KEY_A, 0, 0, 0, 0);
    bind_strafe_right = fsl_key_bind_init(FSL_KEY_D, 0, 0, 0, 0);
    bind_jump = fsl_key_bind_init(FSL_KEY_SPACE, 0, 0, 0, 0);
    bind_sprint = fsl_key_bind_init(FSL_KEY_LEFT_SHIFT, 0, 0, 0, 0);
    bind_sneak = fsl_key_bind_init(FSL_KEY_LEFT_CONTROL, 0, 0, 0, 0);

    /* ---- gameplay -------------------------------------------------------- */

    bind_attack_or_destroy = fsl_key_bind_init(FSL_MOUSE_BUTTON_LEFT, 0, 0, 0, 0);
    bind_sample_block = fsl_key_bind_init(FSL_MOUSE_BUTTON_MIDDLE, 0, 0, 0, 0);
    bind_build_or_use = fsl_key_bind_init(FSL_MOUSE_BUTTON_RIGHT, 0, 0, 0, 0);

    /* ---- inventory ------------------------------------------------------- */

    bind_drop_item = fsl_key_bind_init(FSL_KEY_Q, 0, 0, 0, 0);
    bind_inventory = fsl_key_bind_init(FSL_KEY_E, 0, 0, 0, 0);

    bind_hotbar[0][1] = fsl_key_bind_init(FSL_KEY_1, 0, 0, 0, 0);
    bind_hotbar[0][2] = fsl_key_bind_init(FSL_KEY_2, 0, 0, 0, 0);
    bind_hotbar[0][3] = fsl_key_bind_init(FSL_KEY_3, 0, 0, 0, 0);
    bind_hotbar[0][4] = fsl_key_bind_init(FSL_KEY_4, 0, 0, 0, 0);
    bind_hotbar[0][5] = fsl_key_bind_init(FSL_KEY_5, 0, 0, 0, 0);
    bind_hotbar[0][6] = fsl_key_bind_init(FSL_KEY_6, 0, 0, 0, 0);
    bind_hotbar[0][7] = fsl_key_bind_init(FSL_KEY_7, 0, 0, 0, 0);
    bind_hotbar[0][8] = fsl_key_bind_init(FSL_KEY_8, 0, 0, 0, 0);
    bind_hotbar[0][9] = fsl_key_bind_init(FSL_KEY_9, 0, 0, 0, 0);
    bind_hotbar[0][0] = fsl_key_bind_init(FSL_KEY_0, 0, 0, 0, 0);
    bind_hotbar[1][1] = fsl_key_bind_init(FSL_KEY_KP_1, 0, 0, 0, 0);
    bind_hotbar[1][2] = fsl_key_bind_init(FSL_KEY_KP_2, 0, 0, 0, 0);
    bind_hotbar[1][3] = fsl_key_bind_init(FSL_KEY_KP_3, 0, 0, 0, 0);
    bind_hotbar[1][4] = fsl_key_bind_init(FSL_KEY_KP_4, 0, 0, 0, 0);
    bind_hotbar[1][5] = fsl_key_bind_init(FSL_KEY_KP_5, 0, 0, 0, 0);
    bind_hotbar[1][6] = fsl_key_bind_init(FSL_KEY_KP_6, 0, 0, 0, 0);
    bind_hotbar[1][7] = fsl_key_bind_init(FSL_KEY_KP_7, 0, 0, 0, 0);
    bind_hotbar[1][8] = fsl_key_bind_init(FSL_KEY_KP_8, 0, 0, 0, 0);
    bind_hotbar[1][9] = fsl_key_bind_init(FSL_KEY_KP_9, 0, 0, 0, 0);
    bind_hotbar[1][0] = fsl_key_bind_init(FSL_KEY_KP_0, 0, 0, 0, 0);

    /* ---- miscellaneous --------------------------------------------------- */

    bind_toggle_hud = fsl_key_bind_init(FSL_KEY_F1, 0, 0, 0, 0);
    bind_take_screenshot = fsl_key_bind_init(FSL_KEY_F2, 0, 0, 0, 0);
    bind_toggle_debug = fsl_key_bind_init(FSL_KEY_F3, 0, 0, 0, 0);
    bind_toggle_cinematic_motion = fsl_key_bind_init(FSL_KEY_F4, 0, 0, 0, 0);
    bind_toggle_perspective = fsl_key_bind_init(FSL_KEY_F5, 0, 0, 0, 0);
    bind_toggle_fullscreen = fsl_key_bind_init(FSL_KEY_F11, 0, 0, 0, 0);
    bind_zoom = fsl_key_bind_init(FSL_KEY_Z, 0, 0, 0, 0);
    bind_toggle_flashlight = fsl_key_bind_init(FSL_KEY_F, 0, 0, 0, 0);
    bind_pause = fsl_key_bind_init(FSL_KEY_ESCAPE, 0, 0, 0, 0);
    bind_command_line = fsl_key_bind_init(FSL_KEY_SLASH, 0, 0, 0, 0);

    /* ---- menu & debug ---------------------------------------------------- */

    bind_left = fsl_key_bind_init(FSL_KEY_LEFT, 0, 0, 0, 0);
    bind_right = fsl_key_bind_init(FSL_KEY_RIGHT, 0, 0, 0, 0);
    bind_down = fsl_key_bind_init(FSL_KEY_DOWN, 0, 0, 0, 0);
    bind_up = fsl_key_bind_init(FSL_KEY_UP, 0, 0, 0, 0);
    bind_toggle_super_debug = fsl_key_bind_init(FSL_KEY_GRAVE_ACCENT, 0, 0, 0, 0);
}

void input_update(hhc_player *p)
{
    fsl_physics_force noforce = {0};
    fsl_physics_force *force = &p->force;
    u32 i = 0;
    f64 px = 0.0;
    f64 nx = 0.0;
    f64 py = 0.0;
    f64 ny = 0.0;
    f64 pz = 0.0;
    f64 nz = 0.0;
    f64 spch = sin(p->state.transform.rot.y * FSL_DEG2RAD);
    f64 cpch = cos(p->state.transform.rot.y * FSL_DEG2RAD);
    f64 syaw = sin(p->state.transform.rot.z * FSL_DEG2RAD);
    f64 cyaw = cos(p->state.transform.rot.z * FSL_DEG2RAD);

    p->force = noforce;
    p->force_fly = noforce;
    p->kn_forces[ENTITY_KINEMATICS_CONTROL].acceleration.z = 0.0;
    p->kn_forces[ENTITY_KINEMATICS_CONTROL_FLY].acceleration.z = 0.0;

    if (!(p->state.flag & FLAG_PLAYER_DEAD))
    {
        /* ---- movement ---------------------------------------------------- */

        px += (f64)fsl_is_key_hold(bind_walk_forward);
        nx += (f64)fsl_is_key_hold(bind_walk_backward);
        py += (f64)fsl_is_key_hold(bind_strafe_left);
        ny += (f64)fsl_is_key_hold(bind_strafe_right);

        if (fsl_is_key_press_double(bind_walk_forward))
            p->state.flag |= FLAG_PLAYER_SPRINTING;

        /* ---- jumping ----------------------------------------------------- */

        if (fsl_is_key_hold(bind_jump))
        {
            if (p->state.flag & FLAG_PLAYER_FLYING)
                pz += 1.0;
            else if (p->state.flag & FLAG_PLAYER_CAN_JUMP)
            {
                p->kn_forces[ENTITY_KINEMATICS_CONTROL].velocity.z +=
                    sqrt(2.0 * -world_curr.state.gravity.z *
                            p->state.kn.mass * PLAYER_JUMP_HEIGHT);
                p->state.flag &= ~FLAG_PLAYER_CAN_JUMP;
            }
        }

        if (fsl_is_key_press_double(bind_jump))
            player_toggle_flying(p);

        /* ---- sprinting --------------------------------------------------- */

        if (fsl_is_key_hold(bind_sprint) && fsl_is_key_hold(bind_walk_forward))
            p->state.flag |= FLAG_PLAYER_SPRINTING;
        else if (fsl_is_key_release(bind_walk_forward))
            p->state.flag &= ~FLAG_PLAYER_SPRINTING;

        /* ---- sneaking ---------------------------------------------------- */

        if (fsl_is_key_hold(bind_sneak))
        {
            if (p->state.flag & FLAG_PLAYER_FLYING)
                nz += 1.0;
            else p->state.flag |= FLAG_PLAYER_SNEAKING;
        }
        else p->state.flag &= ~FLAG_PLAYER_SNEAKING;

        /* ---- apply input ------------------------------------------------- */

        if (p->state.flag & FLAG_PLAYER_FLYING)
        {
            force = &p->force_fly;
            p->physics_material.drag.z = PLAYER_DRAG_DEFAULT;
            if (p->state.flag & FLAG_PLAYER_CINEMATIC_MOTION)
            {
                force->x =
                    (px - nx) * cyaw * cpch +
                    (py - ny) * -cos(p->state.transform.rot.z * FSL_DEG2RAD + FSL_HALF_PI) +
                    (pz - nz) * cyaw * spch;
                force->y =
                    (px - nx) * -syaw * cpch +
                    (py - ny) * sin(p->state.transform.rot.z * FSL_DEG2RAD + FSL_HALF_PI) +
                    (pz - nz) * -syaw * spch;
                force->z =
                    (px - nx) * -spch +
                    (pz - nz) * cpch;
            }
            else
            {
                force->x =
                    (px - nx) * cyaw +
                    (py - ny) * -cos(p->state.transform.rot.z * FSL_DEG2RAD + FSL_HALF_PI);
                force->y =
                    (px - nx) * -syaw +
                    (py - ny) * sin(p->state.transform.rot.z * FSL_DEG2RAD + FSL_HALF_PI);
                force->z =
                    pz - nz;
            }
        }
        else
        {
            p->physics_material.drag.z = 0.0;
            force->x =
                (px - nx) * cyaw +
                (py - ny) * -cos(p->state.transform.rot.z * FSL_DEG2RAD + FSL_HALF_PI);
            force->y =
                (px - nx) * -syaw +
                (py - ny) * sin(p->state.transform.rot.z * FSL_DEG2RAD + FSL_HALF_PI);
            force->z =
                pz - nz;
        }

        *force = fsl_normalize_v3f64(*force);

        /* ---- gameplay ---------------------------------------------------- */

        if (p->hit.hit && !gui_menu_id_get() && !core.flag.super_debug)
        {
            if (fsl_is_mouse_press(bind_attack_or_destroy))
            {
                block_break(p->hit);
            }

            if (fsl_is_mouse_press(bind_build_or_use))
            {
                block_place(p->hit, p->state.hotbar_slots[settings.hotbar_slot_selected].id);
            }

            if (fsl_is_key_press(bind_sample_block))
            {
                p->state.hotbar_slots[settings.hotbar_slot_selected].id = GET_BLOCK_ID(*p->hit.block);
            }
        }

        for (i = 0; i < CONTAINER_HOTBAR_SLOTS_MAX; ++i)
        {
            if (fsl_is_key_press(bind_hotbar[0][i]) || fsl_is_key_press(bind_hotbar[1][i]))
                settings_hotbar_slot_selected_set(fsl_mod_i32(i - 1, CONTAINER_HOTBAR_SLOTS_MAX));
        }

        if (fsl_is_key_press(bind_inventory))
            gui_request_menu_open(MENU_ID_INVENTORY, FALSE);

        /* ---- miscellaneous ----------------------------------------------- */

        if (fsl_is_key_press(bind_pause))
            gui_request_menu_open(MENU_ID_PAUSE, FALSE);

        if (fsl_is_key_press(bind_toggle_hud))
            core.flag.hud ^= 1;

        if (fsl_is_key_press(bind_toggle_debug))
            core.flag.debug ^= 1;

        if (fsl_is_key_press(bind_toggle_cinematic_motion))
            player_toggle_cinematic_motion(p);

        if (fsl_is_key_press(bind_toggle_perspective))
            p->camera_mode = (p->camera_mode + 1) % PLAYER_CAMERA_MODE_COUNT;

        if (fsl_is_key_press(bind_zoom))
        {
            p->state.flag |= FLAG_PLAYER_ZOOMER;
            LOGDEBUG(FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
                    "Zoom Toggled On");
        }
        if (fsl_is_key_release(bind_zoom))
        {
            p->state.flag &= ~FLAG_PLAYER_ZOOMER;
            LOGDEBUG(FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
                    "Zoom Toggled Off");
        }

        if (fsl_is_key_press(bind_toggle_flashlight))
        {
            p->state.flag ^= FLAG_PLAYER_FLASHLIGHT;

            if (p->state.flag & FLAG_PLAYER_FLASHLIGHT)
                LOGDEBUG(FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
                        "Flashlight Toggled On");
            else
                LOGDEBUG(FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
                        "Flashlight Toggled Off");
        }
    }
    else
    {
        if (p->state.flag & FLAG_PLAYER_CINEMATIC_MOTION)
        {
            p->state.flag &= ~FLAG_PLAYER_CINEMATIC_MOTION;
            LOGDEBUG(FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
                    "Cinematic Motion Toggled Off");
        }

        if (p->state.flag & FLAG_PLAYER_ZOOMER)
        {
            p->state.flag &= ~FLAG_PLAYER_ZOOMER;
            LOGDEBUG(FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
                    "Zoom Toggled Off");
        }

        if (p->state.flag & FLAG_PLAYER_FLASHLIGHT)
        {
            p->state.flag &= ~FLAG_PLAYER_FLASHLIGHT;
            LOGDEBUG(FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
                    "Flashlight Toggled Off");
        }
    }

    if (fsl_is_key_press(bind_take_screenshot))
        fsl_request_screenshot();

    /* ---- debug ----------------------------------------------------------- */

    if (fsl_is_key_press(bind_toggle_super_debug))
    {
        core.flag.super_debug ^= 1;

        if (core.flag.super_debug)
            gui_cursor_enable();
        else
            gui_cursor_disable();
    }
}
