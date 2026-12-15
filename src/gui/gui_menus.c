#include "deps/fossil/common/config.h"
#include "deps/fossil/common/limits.h"

#include "deps/fossil/engine/engine.h"
#include "deps/fossil/logger/logger.h"
#include "deps/fossil/string/string.h"
#include "deps/fossil/ui/ui_element.h"
#include "deps/fossil/ui/ui_event.h"

#include "../settings/settings.h"

#include "../h/main.h"
#include "../h/assets.h"
#include "../h/config_internal.h"
#include "../h/game_info.h"
#include "../h/world.h"

#include "gui.h"
#include "gui_callbacks.h"
#include "gui_menus.h"

#include <stdio.h>

#define GUI_MENU_STACK_CAP 16
#define GUI_MENU_STACK_LAST ((GUI_MENU_STACK_CAP) - 1)

#define MENU_TITLE_BUTTON_COUNT 4
#define MENU_SETTINGS_BUTTON_COUNT 5
#define MENU_PAUSE_BUTTON_COUNT 3

#define MENU_TITLE_BUTTON_ROW_COUNT 3
#define MENU_SETTINGS_BUTTON_ROW_COUNT 4
#define MENU_PAUSE_BUTTON_ROW_COUNT 3

#define MENU_SUB_TEXT_FONT_SIZE 8

enum ui_element_menu_title_index
{
    UI_ELEMENT_MENU_TITLE_RECTANGLE_DIM,
    UI_ELEMENT_MENU_TITLE_CONTAINER,
    UI_ELEMENT_MENU_TITLE_SPECIAL_MAX,

    UI_ELEMENT_MENU_TITLE_BUTTON_SINGLEPLAYER = UI_ELEMENT_MENU_TITLE_SPECIAL_MAX,
    UI_ELEMENT_MENU_TITLE_BUTTON_MULTIPLAYER,
    UI_ELEMENT_MENU_TITLE_BUTTON_SETTINGS,
    UI_ELEMENT_MENU_TITLE_BUTTON_QUIT,
    UI_ELEMENT_MENU_TITLE_BUTTON_MAX,

    UI_ELEMENT_MENU_TITLE_BUTTON_SINGLEPLAYER_LABEL = UI_ELEMENT_MENU_TITLE_BUTTON_MAX,
    UI_ELEMENT_MENU_TITLE_BUTTON_MULTIPLAYER_LABEL,
    UI_ELEMENT_MENU_TITLE_BUTTON_SETTINGS_LABEL,
    UI_ELEMENT_MENU_TITLE_BUTTON_QUIT_LABEL,
    UI_ELEMENT_MENU_TITLE_BUTTON_LABEL_MAX,

    UI_ELEMENT_MENU_TITLE_COUNT = UI_ELEMENT_MENU_TITLE_BUTTON_LABEL_MAX
}; /* ui_element_menu_title_index */

enum ui_element_menu_settings_index
{
    UI_ELEMENT_MENU_SETTINGS_RECTANGLE_DIM,
    UI_ELEMENT_MENU_SETTINGS_CONTAINER,
    UI_ELEMENT_MENU_SETTINGS_SPECIAL_MAX,

    UI_ELEMENT_MENU_SETTINGS_BUTTON_VSYNC = UI_ELEMENT_MENU_SETTINGS_SPECIAL_MAX,
    UI_ELEMENT_MENU_SETTINGS_BUTTON_GUI_SCALE,
    UI_ELEMENT_MENU_SETTINGS_BUTTON_RENDER_DISTANCE,
    UI_ELEMENT_MENU_SETTINGS_BUTTON_APPLY,
    UI_ELEMENT_MENU_SETTINGS_BUTTON_CANCEL,
    UI_ELEMENT_MENU_SETTINGS_BUTTON_MAX,

    UI_ELEMENT_MENU_SETTINGS_BUTTON_VSYNC_LABEL = UI_ELEMENT_MENU_SETTINGS_BUTTON_MAX,
    UI_ELEMENT_MENU_SETTINGS_BUTTON_GUI_SCALE_LABEL,
    UI_ELEMENT_MENU_SETTINGS_BUTTON_RENDER_DISTANCE_LABEL,
    UI_ELEMENT_MENU_SETTINGS_BUTTON_APPLY_LABEL,
    UI_ELEMENT_MENU_SETTINGS_BUTTON_CANCEL_LABEL,
    UI_ELEMENT_MENU_SETTINGS_BUTTON_LABEL_MAX,

    UI_ELEMENT_MENU_SETTINGS_COUNT = UI_ELEMENT_MENU_SETTINGS_BUTTON_LABEL_MAX
}; /* ui_element_menu_settings_index */

enum ui_element_menu_pause_index
{
    UI_ELEMENT_MENU_PAUSE_RECTANGLE_DIM,
    UI_ELEMENT_MENU_PAUSE_CONTAINER,
    UI_ELEMENT_MENU_PAUSE_SPECIAL_MAX,

    UI_ELEMENT_MENU_PAUSE_BUTTON_RESUME = UI_ELEMENT_MENU_PAUSE_SPECIAL_MAX,
    UI_ELEMENT_MENU_PAUSE_BUTTON_SETTINGS,
    UI_ELEMENT_MENU_PAUSE_BUTTON_QUIT,
    UI_ELEMENT_MENU_PAUSE_BUTTON_MAX,

    UI_ELEMENT_MENU_PAUSE_BUTTON_RESUME_LABEL = UI_ELEMENT_MENU_PAUSE_BUTTON_MAX,
    UI_ELEMENT_MENU_PAUSE_BUTTON_SETTINGS_LABEL,
    UI_ELEMENT_MENU_PAUSE_BUTTON_QUIT_LABEL,
    UI_ELEMENT_MENU_PAUSE_BUTTON_LABEL_MAX,

    UI_ELEMENT_MENU_PAUSE_COUNT = UI_ELEMENT_MENU_PAUSE_BUTTON_LABEL_MAX
}; /* ui_element_menu_pause_index */

/* ---- section: declarations ----------------------------------------------- */

/**
 *  @internal
 */
static str str_menu_id_name_internal[MENU_ID_COUNT][FSL_ID_CAP] =
{
    "none",
    "title",
    "settings",
    "pause",
    "world load",
    "inventory"
};

/**
 *  @brief define capabilities of every menu.
 *
 *  @internal
 */
static u32 gui_menu_capability_def_internal[MENU_ID_COUNT] =
{
    /* none */
    FLAG_MENU_USE_PLAYER_CAMERA,

    /* title */
    FLAG_MENU_USE_CURSOR |
        FLAG_MENU_CAN_PAUSE,

    /* settings */
    FLAG_MENU_USE_CURSOR |
        FLAG_MENU_CAN_PAUSE,

    /* pause */
    FLAG_MENU_USE_CURSOR |
        FLAG_MENU_CAN_PAUSE,

    /* world_load */
    FLAG_MENU_CAN_PAUSE,

    /* inventory */
    FLAG_MENU_USE_CURSOR |
        FLAG_MENU_CAN_PAUSE
};

static u32 gui_menu_level_def_internal[MENU_ID_COUNT] = {0};

/**
 *  @brief stack of opened menus.
 *
 *  @internal
 */
static struct /* menu_stack_internal */
{
    i32 i;  /* stack cursor */

    /**
     *  index 0 is always @ref MENU_ID_NONE, opened menus start on index 1.
     */
    hhc_menu_id buf[GUI_MENU_STACK_CAP];

} menu_stack_internal = {0};

static struct /* menu_core_internal */
{
    struct /* request */
    {
        b8 menu_open;
        hhc_menu_id menu_open_id;
    } request;

} menu_core_internal = {0};

static fsl_ui_element ui_element_game_name = {0};
static fsl_ui_element ui_element_game_version = {0};
static fsl_ui_element ui_element_menu_title[UI_ELEMENT_MENU_TITLE_COUNT] = {0};
static fsl_ui_element ui_element_menu_settings[UI_ELEMENT_MENU_SETTINGS_COUNT] = {0};
static fsl_ui_element ui_element_menu_pause[UI_ELEMENT_MENU_PAUSE_COUNT] = {0};

static v2i32 menu_button_size = {256, 32};
static i32 menu_button_spacing = 4;
static i32 menu_button_font_size = 12;

/* ---- section: signatures ------------------------------------------------- */

/**
 *  @internal
 */
static void gui_menu_stack_push_internal(hhc_menu_id menu_id);

/**
 *  @internal
 */
static void gui_menu_stack_pop_internal(void);

/* ---- section: implementation --------------------------------------------- */

void gui_menus_init(void)
{
    fsl_ui_element *p = NULL;
    i32 menu_title_container_height =
        menu_button_size.y * MENU_TITLE_BUTTON_ROW_COUNT +
        menu_button_spacing * (MENU_TITLE_BUTTON_ROW_COUNT - 1);
    i32 menu_settings_container_height =
        menu_button_size.y * MENU_SETTINGS_BUTTON_ROW_COUNT +
        menu_button_spacing * (MENU_SETTINGS_BUTTON_ROW_COUNT - 1);
    i32 menu_pause_container_height =
        menu_button_size.y * MENU_PAUSE_BUTTON_ROW_COUNT +
        menu_button_spacing * (MENU_PAUSE_BUTTON_ROW_COUNT - 1);

    /* menu text game name */
    p = &ui_element_game_name;
    fsl_ui_element_init(p, FSL_UI_ELEMENT_TYPE_LABEL);
    fsl_ui_element_position_set(p, 0, render->size.y, 0, 0, SET_MARGIN, -SET_MARGIN);
    fsl_ui_element_scale_set(p, settings.gui_scale, settings.gui_scale);
    fsl_ui_element_alignment_set(p, -1, 1);
    fsl_ui_element_tint_hex_set(p, UI_TINT_TEXT_BUTTON_DEFAULT);
    fsl_ui_element_text_font_set(p, hhc_font_buf[FONT_MONO]);
    fsl_ui_element_text_font_size_set(p, 0, MENU_SUB_TEXT_FONT_SIZE);
    fsl_ui_element_text_shadow_set(p, TRUE, 0, 0, 1, 1);
    fsl_ui_element_text_shadow_tint_hex_set(p, FSL_TEXT_COLOR_SHADOW);
    fsl_ui_element_text_string_set(p, GAME_NAME);

    /* menu text game version */
    p = &ui_element_game_version;
    fsl_ui_element_init(p, FSL_UI_ELEMENT_TYPE_LABEL);
    fsl_ui_element_position_set(p, render->size.x, render->size.y, 0, 0,
            -SET_MARGIN, -SET_MARGIN);
    fsl_ui_element_scale_set(p, settings.gui_scale, settings.gui_scale);
    fsl_ui_element_alignment_set(p, 1, 1);
    fsl_ui_element_tint_hex_set(p, UI_TINT_TEXT_BUTTON_DEFAULT);
    fsl_ui_element_text_font_set(p, hhc_font_buf[FONT_MONO]);
    fsl_ui_element_text_font_size_set(p, 0, MENU_SUB_TEXT_FONT_SIZE);
    fsl_ui_element_text_shadow_set(p, TRUE, 0, 0, 1, 1);
    fsl_ui_element_text_shadow_tint_hex_set(p, FSL_TEXT_COLOR_SHADOW);
    fsl_ui_element_text_string_set(p, GAME_VERSION);

    /* dim rectangle menu title */
    p = &ui_element_menu_title[UI_ELEMENT_MENU_TITLE_RECTANGLE_DIM];
    fsl_ui_element_init(p, FSL_UI_ELEMENT_TYPE_RECTANGLE);
    fsl_ui_element_flags_add(p, FSL_FLAG_UI_EXPAND_X | FSL_FLAG_UI_EXPAND_Y);
    fsl_ui_element_tint_hex_set(p, 0x131516ff);

    /* container menu title buttons */
    p = &ui_element_menu_title[UI_ELEMENT_MENU_TITLE_CONTAINER];
    fsl_ui_element_init(p, FSL_UI_ELEMENT_TYPE_CONTAINER);
    fsl_ui_element_flags_add(p, FSL_FLAG_UI_CENTER_X | FSL_FLAG_UI_CENTER_Y);
    fsl_ui_element_position_set(p, render->size.x / 2, render->size.y / 2, 0, 0, 0, 0);
    fsl_ui_element_size_set(p, 0, 0, menu_button_size.x, menu_title_container_height);
    fsl_ui_element_scale_set(p, settings.gui_scale, settings.gui_scale);
    fsl_ui_element_alignment_set(p, 0, 0);

    /* dim rectangle menu settings */
    p = &ui_element_menu_settings[UI_ELEMENT_MENU_SETTINGS_RECTANGLE_DIM];
    fsl_ui_element_init(p, FSL_UI_ELEMENT_TYPE_RECTANGLE);
    fsl_ui_element_flags_add(p, FSL_FLAG_UI_EXPAND_X | FSL_FLAG_UI_EXPAND_Y);
    fsl_ui_element_tint_hex_set(p, 0x0000004c);

    /* container menu settings buttons */
    p = &ui_element_menu_settings[UI_ELEMENT_MENU_SETTINGS_CONTAINER];
    fsl_ui_element_init(p, FSL_UI_ELEMENT_TYPE_CONTAINER);
    fsl_ui_element_flags_add(p, FSL_FLAG_UI_CENTER_X | FSL_FLAG_UI_CENTER_Y);
    fsl_ui_element_position_set(p, render->size.x / 2, render->size.y / 2, 0, 0, 0, 0);
    fsl_ui_element_size_set(p, 0, 0, menu_button_size.x, menu_settings_container_height);
    fsl_ui_element_scale_set(p, settings.gui_scale, settings.gui_scale);
    fsl_ui_element_alignment_set(p, 0, 0);

    /* dim rectangle menu pause */
    p = &ui_element_menu_pause[UI_ELEMENT_MENU_PAUSE_RECTANGLE_DIM];
    fsl_ui_element_init(p, FSL_UI_ELEMENT_TYPE_RECTANGLE);
    fsl_ui_element_flags_add(p, FSL_FLAG_UI_EXPAND_X | FSL_FLAG_UI_EXPAND_Y);
    fsl_ui_element_tint_hex_set(p, 0x0000004c);

    /* container menu pause buttons */
    p = &ui_element_menu_pause[UI_ELEMENT_MENU_PAUSE_CONTAINER];
    fsl_ui_element_init(p, FSL_UI_ELEMENT_TYPE_CONTAINER);
    fsl_ui_element_flags_add(p, FSL_FLAG_UI_CENTER_X | FSL_FLAG_UI_CENTER_Y);
    fsl_ui_element_position_set(p, render->size.x / 2, render->size.y / 2, 0, 0, 0, 0);
    fsl_ui_element_size_set(p, 0, 0, menu_button_size.x, menu_pause_container_height);
    fsl_ui_element_scale_set(p, settings.gui_scale, settings.gui_scale);
    fsl_ui_element_alignment_set(p, 0, 0);

    /* menu title buttons */
    ui_button_init(&ui_element_menu_title[UI_ELEMENT_MENU_TITLE_BUTTON_SINGLEPLAYER],
            &ui_element_menu_title[UI_ELEMENT_MENU_TITLE_CONTAINER],
            ui_button_click_func_menu_title_singleplayer, TRUE);
    ui_button_init(&ui_element_menu_title[UI_ELEMENT_MENU_TITLE_BUTTON_MULTIPLAYER],
            &ui_element_menu_title[UI_ELEMENT_MENU_TITLE_CONTAINER],
            ui_button_click_func_menu_title_multiplayer, FALSE);
    ui_button_init(&ui_element_menu_title[UI_ELEMENT_MENU_TITLE_BUTTON_SETTINGS],
            &ui_element_menu_title[UI_ELEMENT_MENU_TITLE_CONTAINER],
            ui_button_click_func_menu_settings, TRUE);
    ui_button_init(&ui_element_menu_title[UI_ELEMENT_MENU_TITLE_BUTTON_QUIT],
            &ui_element_menu_title[UI_ELEMENT_MENU_TITLE_CONTAINER],
            ui_button_click_func_menu_title_quit, TRUE);

    /* menu settings buttons */
    ui_button_init(&ui_element_menu_settings[UI_ELEMENT_MENU_SETTINGS_BUTTON_VSYNC],
            &ui_element_menu_settings[UI_ELEMENT_MENU_SETTINGS_CONTAINER],
            ui_button_click_func_menu_settings_vsync, TRUE);
    ui_button_init(&ui_element_menu_settings[UI_ELEMENT_MENU_SETTINGS_BUTTON_GUI_SCALE],
            &ui_element_menu_settings[UI_ELEMENT_MENU_SETTINGS_CONTAINER],
            ui_button_click_func_menu_settings_gui_scale, TRUE);
    ui_button_init(&ui_element_menu_settings[UI_ELEMENT_MENU_SETTINGS_BUTTON_RENDER_DISTANCE],
            &ui_element_menu_settings[UI_ELEMENT_MENU_SETTINGS_CONTAINER],
            NULL, FALSE);
    ui_button_init(&ui_element_menu_settings[UI_ELEMENT_MENU_SETTINGS_BUTTON_APPLY],
            &ui_element_menu_settings[UI_ELEMENT_MENU_SETTINGS_CONTAINER],
            NULL, FALSE);
    ui_button_init(&ui_element_menu_settings[UI_ELEMENT_MENU_SETTINGS_BUTTON_CANCEL],
            &ui_element_menu_settings[UI_ELEMENT_MENU_SETTINGS_CONTAINER],
            ui_button_click_func_menu_settings_cancel, TRUE);

    /* menu pause buttons */
    ui_button_init(&ui_element_menu_pause[UI_ELEMENT_MENU_PAUSE_BUTTON_RESUME],
            &ui_element_menu_pause[UI_ELEMENT_MENU_PAUSE_CONTAINER],
            ui_button_click_func_menu_pause_resume, TRUE);
    ui_button_init(&ui_element_menu_pause[UI_ELEMENT_MENU_PAUSE_BUTTON_SETTINGS],
            &ui_element_menu_pause[UI_ELEMENT_MENU_PAUSE_CONTAINER],
            ui_button_click_func_menu_settings, TRUE);
    ui_button_init(&ui_element_menu_pause[UI_ELEMENT_MENU_PAUSE_BUTTON_QUIT],
            &ui_element_menu_pause[UI_ELEMENT_MENU_PAUSE_CONTAINER],
            ui_button_click_func_menu_pause_quit_to_title, TRUE);

    /* menu title button labels */
    ui_button_label_init(&ui_element_menu_title[UI_ELEMENT_MENU_TITLE_BUTTON_SINGLEPLAYER_LABEL],
            &ui_element_menu_title[UI_ELEMENT_MENU_TITLE_BUTTON_SINGLEPLAYER],
            "Singleplayer", 0, 0);
    ui_button_label_init(&ui_element_menu_title[UI_ELEMENT_MENU_TITLE_BUTTON_MULTIPLAYER_LABEL],
            &ui_element_menu_title[UI_ELEMENT_MENU_TITLE_BUTTON_MULTIPLAYER],
            "Multiplayer", 0, 0);
    ui_button_label_init(&ui_element_menu_title[UI_ELEMENT_MENU_TITLE_BUTTON_SETTINGS_LABEL],
            &ui_element_menu_title[UI_ELEMENT_MENU_TITLE_BUTTON_SETTINGS],
            "Settings", 0, 0);
    ui_button_label_init(&ui_element_menu_title[UI_ELEMENT_MENU_TITLE_BUTTON_QUIT_LABEL],
            &ui_element_menu_title[UI_ELEMENT_MENU_TITLE_BUTTON_QUIT],
            "Quit", 0, 0);

    /* menu settings button labels */
    ui_button_label_init(&ui_element_menu_settings[UI_ELEMENT_MENU_SETTINGS_BUTTON_VSYNC_LABEL],
            &ui_element_menu_settings[UI_ELEMENT_MENU_SETTINGS_BUTTON_VSYNC],
            fsl_stringf("VSYNC: %s", settings.vsync ? "ON" : "OFF"), 0, 0);
    ui_button_label_init(&ui_element_menu_settings[UI_ELEMENT_MENU_SETTINGS_BUTTON_GUI_SCALE_LABEL],
            &ui_element_menu_settings[UI_ELEMENT_MENU_SETTINGS_BUTTON_GUI_SCALE],
            fsl_stringf("GUI Scale: %.1f", settings.gui_scale), 0, 0);
    ui_button_label_init(&ui_element_menu_settings[UI_ELEMENT_MENU_SETTINGS_BUTTON_RENDER_DISTANCE_LABEL],
            &ui_element_menu_settings[UI_ELEMENT_MENU_SETTINGS_BUTTON_RENDER_DISTANCE],
            "Render Distance", 0, 0);
    ui_button_label_init(&ui_element_menu_settings[UI_ELEMENT_MENU_SETTINGS_BUTTON_APPLY_LABEL],
            &ui_element_menu_settings[UI_ELEMENT_MENU_SETTINGS_BUTTON_APPLY],
            "Apply", 0, 0);
    ui_button_label_init(&ui_element_menu_settings[UI_ELEMENT_MENU_SETTINGS_BUTTON_CANCEL_LABEL],
            &ui_element_menu_settings[UI_ELEMENT_MENU_SETTINGS_BUTTON_CANCEL],
            "Cancel", 0, 0);

    /* menu pause button labels */
    ui_button_label_init(&ui_element_menu_pause[UI_ELEMENT_MENU_PAUSE_BUTTON_RESUME_LABEL],
            &ui_element_menu_pause[UI_ELEMENT_MENU_PAUSE_BUTTON_RESUME],
            "Resume", 0, 0);
    ui_button_label_init(&ui_element_menu_pause[UI_ELEMENT_MENU_PAUSE_BUTTON_SETTINGS_LABEL],
            &ui_element_menu_pause[UI_ELEMENT_MENU_PAUSE_BUTTON_SETTINGS],
            "Settings", 0, 0);
    ui_button_label_init(&ui_element_menu_pause[UI_ELEMENT_MENU_PAUSE_BUTTON_QUIT_LABEL],
            &ui_element_menu_pause[UI_ELEMENT_MENU_PAUSE_BUTTON_QUIT],
            "Quit to Title", 0, 0);

    /* ---- setup menu levels ----------------------------------------------- */

    gui_menu_level_def_internal[MENU_ID_NONE] = 0;
    gui_menu_level_def_internal[MENU_ID_TITLE] = 1;
    gui_menu_level_def_internal[MENU_ID_SETTINGS] = 2;
    gui_menu_level_def_internal[MENU_ID_PAUSE] = 1;
    gui_menu_level_def_internal[MENU_ID_WORLD_LOAD] = 1;
    gui_menu_level_def_internal[MENU_ID_INVENTORY] = 1;

    gui_menu_title_update();
    gui_menu_settings_update();
    gui_menu_pause_update();
    gui_menus_bake();
    gui_request_menu_open(MENU_ID_TITLE);
}

void gui_menus_bake(void)
{
    u32 i = 0;

    fsl_ui_element_position_set(&ui_element_game_name, 0, render->size.y, 0, 0,
            SET_MARGIN, -SET_MARGIN);
    fsl_ui_element_scale_set(&ui_element_game_name, settings.gui_scale, settings.gui_scale);
    fsl_ui_element_bake(&ui_element_game_name);

    fsl_ui_element_position_set(&ui_element_game_version, render->size.x, render->size.y, 0, 0,
            -SET_MARGIN, -SET_MARGIN);
    fsl_ui_element_scale_set(&ui_element_game_version, settings.gui_scale, settings.gui_scale);
    fsl_ui_element_bake(&ui_element_game_version);

    gui_menu_title_update();
    for (i = 0; i < UI_ELEMENT_MENU_TITLE_COUNT; ++i)
    {
        fsl_ui_element_scale_set(&ui_element_menu_title[i],
                settings.gui_scale, settings.gui_scale);
        fsl_ui_element_bake(&ui_element_menu_title[i]);
    }

    gui_menu_settings_update();
    for (i = 0; i < UI_ELEMENT_MENU_SETTINGS_COUNT; ++i)
    {
        fsl_ui_element_scale_set(&ui_element_menu_settings[i],
                settings.gui_scale, settings.gui_scale);
        fsl_ui_element_bake(&ui_element_menu_settings[i]);
    }

    gui_menu_pause_update();
    for (i = 0; i < UI_ELEMENT_MENU_PAUSE_COUNT; ++i)
    {
        fsl_ui_element_scale_set(&ui_element_menu_pause[i],
                settings.gui_scale, settings.gui_scale);
        fsl_ui_element_bake(&ui_element_menu_pause[i]);
    }

    for (i = UI_ELEMENT_MENU_TITLE_BUTTON_MAX; i < UI_ELEMENT_MENU_TITLE_BUTTON_LABEL_MAX; ++i)
        ui_button_label_update(&ui_element_menu_title[i]);

    for (i = UI_ELEMENT_MENU_SETTINGS_BUTTON_MAX; i < UI_ELEMENT_MENU_SETTINGS_BUTTON_LABEL_MAX; ++i)
        ui_button_label_update(&ui_element_menu_settings[i]);

    for (i = UI_ELEMENT_MENU_PAUSE_BUTTON_MAX; i < UI_ELEMENT_MENU_PAUSE_BUTTON_LABEL_MAX; ++i)
        ui_button_label_update(&ui_element_menu_pause[i]);
}

void ui_button_init(fsl_ui_element *element, fsl_ui_element *parent,
        fsl_ui_event_func click_func, b8 is_functional)
{
    fsl_ui_element_init(element, FSL_UI_ELEMENT_TYPE_BUTTON);
    fsl_ui_element_texture_set(element, &hhc_texture_buf[TEXTURE_BUTTON]);
    fsl_ui_element_uv_set(element, 0, 0,
            hhc_texture_buf[TEXTURE_BUTTON].size.x,
            hhc_texture_buf[TEXTURE_BUTTON].size.y);
    fsl_ui_element_scale_set(element, settings.gui_scale, settings.gui_scale);
    fsl_ui_element_corner_size_set(element, 8);

    if (is_functional)
    {
        fsl_ui_element_event_callback_set(element, FSL_UI_EVENT_TYPE_ENTER,
                ui_button_enter_func, NULL);
        fsl_ui_element_event_callback_set(element, FSL_UI_EVENT_TYPE_LEAVE,
                ui_button_leave_func, NULL);
        fsl_ui_element_event_callback_set(element, FSL_UI_EVENT_TYPE_CLICK,
                click_func, NULL);
        fsl_ui_element_event_callback_set(element, FSL_UI_EVENT_TYPE_HOLD,
                ui_button_hold_func, NULL);
        fsl_ui_element_event_callback_set(element, FSL_UI_EVENT_TYPE_RELEASE,
                ui_button_release_func, NULL);
    }
    else
        fsl_ui_element_tint_hex_set(element, UI_TINT_BUTTON_DISABLED);

    if (parent)
        fsl_ui_element_attach(parent, element);
}

void ui_button_update(fsl_ui_element *element, i32 pos_x, i32 pos_y,
        i32 size_x, i32 size_y, i32 align_x, i32 align_y)
{
    fsl_ui_element_position_set(element, 0, 0, 0, 0, pos_x, pos_y);
    fsl_ui_element_size_set(element, 0, 0, size_x, size_y);
    fsl_ui_element_alignment_set(element, align_x, align_y);
}

void ui_button_label_init(fsl_ui_element *element, fsl_ui_element *button,
        const str *string, i32 align_x, i32 align_y)
{
    fsl_ui_element_init(element, FSL_UI_ELEMENT_TYPE_LABEL);
    fsl_ui_element_flags_add(element, FSL_FLAG_UI_CENTER_X | FSL_FLAG_UI_CENTER_Y);
    fsl_ui_element_alignment_set(element, align_x, align_y);
    fsl_ui_element_tint_hex_set(element, UI_TINT_TEXT_BUTTON_DEFAULT);
    fsl_ui_element_text_font_set(element, hhc_font_buf[FONT_MONO]);
    fsl_ui_element_text_font_size_set(element, 0, menu_button_font_size);
    fsl_ui_element_text_shadow_set(element, TRUE,
            FSL_TEXT_OFFSET_SHADOW, FSL_TEXT_OFFSET_SHADOW, 0, 0);
    fsl_ui_element_text_shadow_tint_hex_set(element, UI_TINT_TEXT_BUTTON_SHADOW);
    fsl_ui_element_text_string_set(element, string);

    if (button)
    {
        fsl_ui_element_attach(button, element);
        fsl_ui_element_event_callback_set(button,
                FSL_UI_EVENT_TYPE_ENTER, button->event_func[FSL_UI_EVENT_TYPE_ENTER].func,
                element);
        fsl_ui_element_event_callback_set(button,
                FSL_UI_EVENT_TYPE_LEAVE, button->event_func[FSL_UI_EVENT_TYPE_LEAVE].func,
                element);
        fsl_ui_element_event_callback_set(button,
                FSL_UI_EVENT_TYPE_CLICK, button->event_func[FSL_UI_EVENT_TYPE_CLICK].func,
                element);
        fsl_ui_element_event_callback_set(button,
                FSL_UI_EVENT_TYPE_HOLD, button->event_func[FSL_UI_EVENT_TYPE_HOLD].func,
                element);
        fsl_ui_element_event_callback_set(button,
                FSL_UI_EVENT_TYPE_RELEASE, button->event_func[FSL_UI_EVENT_TYPE_RELEASE].func,
                element);
    }
    else
        fsl_ui_element_tint_hex_set(element, UI_TINT_TEXT_BUTTON_DISABLED);
}

void ui_button_label_update(fsl_ui_element *element)
{
    if (settings.flag.gui_scale_dirty)
        fsl_ui_element_bake(element);
}

void gui_menu_title_update(void)
{
    u32 i = 0;
    v2i32 pos[UI_ELEMENT_MENU_TITLE_COUNT] = {0};
    v2i32 size[UI_ELEMENT_MENU_TITLE_COUNT] = {0};
    v2i32 align[UI_ELEMENT_MENU_TITLE_COUNT] = {0};

    pos[UI_ELEMENT_MENU_TITLE_BUTTON_SINGLEPLAYER].x = 0;
    pos[UI_ELEMENT_MENU_TITLE_BUTTON_SINGLEPLAYER].y = 0;
    pos[UI_ELEMENT_MENU_TITLE_BUTTON_MULTIPLAYER].x = 0;
    pos[UI_ELEMENT_MENU_TITLE_BUTTON_MULTIPLAYER].y = menu_button_spacing;
    pos[UI_ELEMENT_MENU_TITLE_BUTTON_SETTINGS].x = 0;
    pos[UI_ELEMENT_MENU_TITLE_BUTTON_SETTINGS].y = menu_button_spacing * 2;
    pos[UI_ELEMENT_MENU_TITLE_BUTTON_QUIT].x = menu_button_spacing;
    pos[UI_ELEMENT_MENU_TITLE_BUTTON_QUIT].y = menu_button_spacing * 2;

    size[UI_ELEMENT_MENU_TITLE_BUTTON_SINGLEPLAYER].x = menu_button_size.x;
    size[UI_ELEMENT_MENU_TITLE_BUTTON_SINGLEPLAYER].y = menu_button_size.y;
    size[UI_ELEMENT_MENU_TITLE_BUTTON_MULTIPLAYER].x = menu_button_size.x;
    size[UI_ELEMENT_MENU_TITLE_BUTTON_MULTIPLAYER].y = menu_button_size.y;
    size[UI_ELEMENT_MENU_TITLE_BUTTON_SETTINGS].x =
        menu_button_size.x / 2 - menu_button_spacing / 2;
    size[UI_ELEMENT_MENU_TITLE_BUTTON_SETTINGS].y = menu_button_size.y;
    size[UI_ELEMENT_MENU_TITLE_BUTTON_QUIT].x = menu_button_size.x / 2 - menu_button_spacing / 2;
    size[UI_ELEMENT_MENU_TITLE_BUTTON_QUIT].y = menu_button_size.y;

    align[UI_ELEMENT_MENU_TITLE_BUTTON_SINGLEPLAYER].x = -1;
    align[UI_ELEMENT_MENU_TITLE_BUTTON_SINGLEPLAYER].y = -1;
    align[UI_ELEMENT_MENU_TITLE_BUTTON_MULTIPLAYER].x = -1;
    align[UI_ELEMENT_MENU_TITLE_BUTTON_MULTIPLAYER].y = -3;
    align[UI_ELEMENT_MENU_TITLE_BUTTON_SETTINGS].x = -1;
    align[UI_ELEMENT_MENU_TITLE_BUTTON_SETTINGS].y = -5;
    align[UI_ELEMENT_MENU_TITLE_BUTTON_QUIT].x = -3;
    align[UI_ELEMENT_MENU_TITLE_BUTTON_QUIT].y = -5;

    for (i = UI_ELEMENT_MENU_TITLE_SPECIAL_MAX;
            i < UI_ELEMENT_MENU_TITLE_BUTTON_MAX; ++i)
        ui_button_update(&ui_element_menu_title[i],
                pos[i].x, pos[i].y,
                size[i].x, size[i].y,
                align[i].x, align[i].y);
}

void gui_menu_settings_update(void)
{
    u32 i = 0;
    v2i32 pos[UI_ELEMENT_MENU_SETTINGS_COUNT] = {0};
    v2i32 size[UI_ELEMENT_MENU_SETTINGS_COUNT] = {0};
    v2i32 align[UI_ELEMENT_MENU_SETTINGS_COUNT] = {0};

    pos[UI_ELEMENT_MENU_SETTINGS_BUTTON_VSYNC].x = 0;
    pos[UI_ELEMENT_MENU_SETTINGS_BUTTON_VSYNC].y = 0;
    pos[UI_ELEMENT_MENU_SETTINGS_BUTTON_GUI_SCALE].x = 0;
    pos[UI_ELEMENT_MENU_SETTINGS_BUTTON_GUI_SCALE].y = menu_button_spacing;
    pos[UI_ELEMENT_MENU_SETTINGS_BUTTON_RENDER_DISTANCE].x = 0;
    pos[UI_ELEMENT_MENU_SETTINGS_BUTTON_RENDER_DISTANCE].y = menu_button_spacing * 2;
    pos[UI_ELEMENT_MENU_SETTINGS_BUTTON_APPLY].x = 0;
    pos[UI_ELEMENT_MENU_SETTINGS_BUTTON_APPLY].y = menu_button_spacing * 3;
    pos[UI_ELEMENT_MENU_SETTINGS_BUTTON_CANCEL].x = menu_button_spacing;
    pos[UI_ELEMENT_MENU_SETTINGS_BUTTON_CANCEL].y = menu_button_spacing * 3;

    size[UI_ELEMENT_MENU_SETTINGS_BUTTON_VSYNC].x = menu_button_size.x;
    size[UI_ELEMENT_MENU_SETTINGS_BUTTON_VSYNC].y = menu_button_size.y;
    size[UI_ELEMENT_MENU_SETTINGS_BUTTON_GUI_SCALE].x = menu_button_size.x;
    size[UI_ELEMENT_MENU_SETTINGS_BUTTON_GUI_SCALE].y = menu_button_size.y;
    size[UI_ELEMENT_MENU_SETTINGS_BUTTON_RENDER_DISTANCE].x = menu_button_size.x;
    size[UI_ELEMENT_MENU_SETTINGS_BUTTON_RENDER_DISTANCE].y = menu_button_size.y;
    size[UI_ELEMENT_MENU_SETTINGS_BUTTON_APPLY].x = menu_button_size.x / 2 - menu_button_spacing / 2;
    size[UI_ELEMENT_MENU_SETTINGS_BUTTON_APPLY].y = menu_button_size.y;
    size[UI_ELEMENT_MENU_SETTINGS_BUTTON_CANCEL].x =
        menu_button_size.x / 2 - menu_button_spacing / 2;
    size[UI_ELEMENT_MENU_SETTINGS_BUTTON_CANCEL].y = menu_button_size.y;

    align[UI_ELEMENT_MENU_SETTINGS_BUTTON_VSYNC].x = -1;
    align[UI_ELEMENT_MENU_SETTINGS_BUTTON_VSYNC].y = -1;
    align[UI_ELEMENT_MENU_SETTINGS_BUTTON_GUI_SCALE].x = -1;
    align[UI_ELEMENT_MENU_SETTINGS_BUTTON_GUI_SCALE].y = -3;
    align[UI_ELEMENT_MENU_SETTINGS_BUTTON_RENDER_DISTANCE].x = -1;
    align[UI_ELEMENT_MENU_SETTINGS_BUTTON_RENDER_DISTANCE].y = -5;
    align[UI_ELEMENT_MENU_SETTINGS_BUTTON_APPLY].x = -1;
    align[UI_ELEMENT_MENU_SETTINGS_BUTTON_APPLY].y = -7;
    align[UI_ELEMENT_MENU_SETTINGS_BUTTON_CANCEL].x = -3;
    align[UI_ELEMENT_MENU_SETTINGS_BUTTON_CANCEL].y = -7;

    for (i = UI_ELEMENT_MENU_SETTINGS_SPECIAL_MAX;
            i < UI_ELEMENT_MENU_SETTINGS_BUTTON_MAX; ++i)
        ui_button_update(&ui_element_menu_settings[i],
                pos[i].x, pos[i].y,
                size[i].x, size[i].y,
                align[i].x, align[i].y);
}

void gui_menu_pause_update(void)
{
    u32 i = 0;
    v2i32 pos[UI_ELEMENT_MENU_PAUSE_COUNT] = {0};
    v2i32 size[UI_ELEMENT_MENU_PAUSE_COUNT] = {0};
    v2i32 align[UI_ELEMENT_MENU_PAUSE_COUNT] = {0};

    pos[UI_ELEMENT_MENU_PAUSE_BUTTON_RESUME].x = 0;
    pos[UI_ELEMENT_MENU_PAUSE_BUTTON_RESUME].y = 0;
    pos[UI_ELEMENT_MENU_PAUSE_BUTTON_SETTINGS].x = 0;
    pos[UI_ELEMENT_MENU_PAUSE_BUTTON_SETTINGS].y = menu_button_spacing;
    pos[UI_ELEMENT_MENU_PAUSE_BUTTON_QUIT].x = 0;
    pos[UI_ELEMENT_MENU_PAUSE_BUTTON_QUIT].y = menu_button_spacing * 2;

    size[UI_ELEMENT_MENU_PAUSE_BUTTON_RESUME].x = menu_button_size.x;
    size[UI_ELEMENT_MENU_PAUSE_BUTTON_RESUME].y = menu_button_size.y;
    size[UI_ELEMENT_MENU_PAUSE_BUTTON_SETTINGS].x = menu_button_size.x;
    size[UI_ELEMENT_MENU_PAUSE_BUTTON_SETTINGS].y = menu_button_size.y;
    size[UI_ELEMENT_MENU_PAUSE_BUTTON_QUIT].x = menu_button_size.x;
    size[UI_ELEMENT_MENU_PAUSE_BUTTON_QUIT].y = menu_button_size.y;

    align[UI_ELEMENT_MENU_PAUSE_BUTTON_RESUME].x = -1;
    align[UI_ELEMENT_MENU_PAUSE_BUTTON_RESUME].y = -1;
    align[UI_ELEMENT_MENU_PAUSE_BUTTON_SETTINGS].x = -1;
    align[UI_ELEMENT_MENU_PAUSE_BUTTON_SETTINGS].y = -3;
    align[UI_ELEMENT_MENU_PAUSE_BUTTON_QUIT].x = -1;
    align[UI_ELEMENT_MENU_PAUSE_BUTTON_QUIT].y = -5;

    for (i = UI_ELEMENT_MENU_PAUSE_SPECIAL_MAX;
            i < UI_ELEMENT_MENU_PAUSE_BUTTON_MAX; ++i)
        ui_button_update(&ui_element_menu_pause[i],
                pos[i].x, pos[i].y,
                size[i].x, size[i].y,
                align[i].x, align[i].y);
}

void gui_menus_draw(void)
{
    u32 i = 0;
    b8 menu_main = FALSE;

    switch (menu_stack_internal.buf[menu_stack_internal.i])
    {
        case MENU_ID_TITLE:
            menu_main = TRUE;
            gui_menu_title_update();
            for (i = 0; i < UI_ELEMENT_MENU_TITLE_COUNT; ++i)
                fsl_ui_element_draw(&ui_element_menu_title[i]);
            break;

        case MENU_ID_SETTINGS:
            menu_main = TRUE;
            gui_menu_settings_update();
            for (i = 0; i < UI_ELEMENT_MENU_SETTINGS_COUNT; ++i)
                fsl_ui_element_draw(&ui_element_menu_settings[i]);
            break;

        case MENU_ID_PAUSE:
            menu_main = TRUE;
            gui_menu_pause_update();
            for (i = 0; i < UI_ELEMENT_MENU_PAUSE_COUNT; ++i)
                fsl_ui_element_draw(&ui_element_menu_pause[i]);
            break;

        case MENU_ID_WORLD_LOAD:
            break;

        case MENU_ID_INVENTORY:
            if (core.flag.hud)
                fsl_ui_element_draw(&ui_element_sprite[UI_ELEMENT_CONTAINER_INVENTORY_SURVIVAL]);
            break;

        default:
            break;
    }

    if (menu_main)
    {
        fsl_ui_element_draw(&ui_element_game_name);
        fsl_ui_element_draw(&ui_element_game_version);
    }
}

/* ---- section: implementation: menu state --------------------------------- */

void gui_cursor_enable(void)
{
    i32 input_mode = glfwGetInputMode(render->window, GLFW_CURSOR);

    glfwSetInputMode(render->window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
    if (input_mode != GLFW_CURSOR_NORMAL)
        gui_cursor_center();
}

void gui_cursor_disable(void)
{
    if (!gui_menu_id_get() && !core.flag.super_debug)
    {
        gui_cursor_center();
        glfwSetInputMode(render->window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    }
}

void gui_cursor_center(void)
{
    glfwSetCursorPos(render->window, render->size.x / 2.0f, render->size.y / 2.0f);
    fsl_request_mouse_delta_skip();
}

hhc_menu_id gui_menu_id_get(void)
{
    return menu_stack_internal.buf[menu_stack_internal.i];
}

void gui_request_menu_back(void)
{
    core.request.menu_back = TRUE;
}

void gui_menu_back_request_respond(void)
{
    if (!core.request.menu_back)
        return;

    core.request.menu_back = FALSE;
    gui_request_menu_open(MENU_ID_NONE);
}

static void gui_menu_stack_push_internal(hhc_menu_id menu_id)
{
    menu_stack_internal.i = gui_menu_level_def_internal[menu_id];
    menu_stack_internal.buf[menu_stack_internal.i] = menu_id;
}

static void gui_menu_stack_pop_internal(void)
{
    if (menu_stack_internal.i <= 0)
    {
        LOGERROR(FSL_ERR_BUFFER_EMPTY,
                0,
                "Failed to Pop Menu Stack, Buffer Empty\n");
        menu_stack_internal.i = 0;
        return;
    }

    if (menu_stack_internal.i >= GUI_MENU_STACK_LAST)
        menu_stack_internal.i = GUI_MENU_STACK_LAST;

    --menu_stack_internal.i;
}

void gui_request_menu_open(hhc_menu_id menu_index)
{
    if (menu_index < MENU_ID_NONE || menu_index >= MENU_ID_COUNT)
    {
        LOGERROR(FSL_ERR_OUT_OF_BOUNDS,
                0,
                fsl_logger_stringf("Failed to Send 'Menu Open' Request for Menu '%u', Index Out of Bounds\n", menu_index));
        return;
    }

    menu_core_internal.request.menu_open = TRUE;
    menu_core_internal.request.menu_open_id = menu_index;
}

void gui_menu_open_request_respond(void)
{
    b8 use_cursor = FALSE;
    b8 menu_is_open = menu_stack_internal.i ? TRUE : FALSE;
    b8 menu_main = FALSE;
    hhc_menu_id menu_id = menu_core_internal.request.menu_open_id;
    hhc_menu_id menu_curr = menu_stack_internal.buf[menu_stack_internal.i];

    if (!menu_core_internal.request.menu_open)
        return;

    menu_core_internal.request.menu_open = FALSE;
    menu_core_internal.request.menu_open_id = MENU_ID_NONE;

    if (menu_curr == MENU_ID_TITLE ||
            menu_curr == MENU_ID_SETTINGS ||
            menu_curr == MENU_ID_PAUSE ||
            menu_curr == MENU_ID_WORLD_LOAD)
        menu_main = TRUE;

    switch (menu_id)
    {
        case MENU_ID_NONE:
            if (menu_is_open)
            {
                gui_menu_stack_pop_internal();
                if (menu_stack_internal.i == 0)
                    core.flag.paused = FALSE;
            }
            break;

        case MENU_ID_TITLE:
            gui_menu_stack_push_internal(menu_id);
            core.flag.paused = TRUE;
            world_exit();
            use_cursor = TRUE;
            break;

        case MENU_ID_SETTINGS:
            gui_menu_stack_push_internal(menu_id);
            core.flag.paused = TRUE;
            use_cursor = TRUE;
            break;

        case MENU_ID_PAUSE:
            if (core.flag.world_loaded)
            {
                if (menu_is_open)
                {
                    gui_menu_stack_pop_internal();
                    if (menu_stack_internal.i == 0)
                        core.flag.paused = FALSE;
                }
                else
                {
                    gui_menu_stack_push_internal(menu_id);
                    core.flag.paused = TRUE;
                    use_cursor = TRUE;
                }
            }
            else if (menu_is_open && menu_stack_internal.i > 1)
                gui_menu_stack_pop_internal();
            break;

        case MENU_ID_WORLD_LOAD:
            gui_menu_stack_push_internal(menu_id);
            core.request.world_load = TRUE;
            break;

        case MENU_ID_INVENTORY:
            if (menu_is_open)
            {
                if (!menu_main)
                    gui_menu_stack_pop_internal();
            }
            else
            {
                gui_menu_stack_push_internal(menu_id);
                use_cursor = TRUE;
            }
            break;

        default:
            break;
    }

    if (use_cursor)
        gui_cursor_enable();
    else
        gui_cursor_disable();

    if (MODE_INTERNAL_PRINT_MENU_STACK)
        gui_menu_stack_print();
}

void gui_menu_stack_print(void)
{
    i32 i = 0;
    hhc_menu_id menu_id = MENU_ID_NONE;

    printf("menu stack {\n");
    for (; i < GUI_MENU_STACK_CAP; ++i)
    {
        menu_id = menu_stack_internal.buf[i];
        printf("    [%u][id: %u]: %s %s\n", i, menu_id, str_menu_id_name_internal[menu_id],
                i == menu_stack_internal.i ? "<-" : "");
    }
    printf("%s\n", "};");
}
