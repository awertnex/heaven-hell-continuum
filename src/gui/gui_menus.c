#include "deps/fossil/common/config.h"
#include "deps/fossil/common/limits.h"

#include "deps/fossil/engine/engine.h"
#include "deps/fossil/logger/logger.h"
#include "deps/fossil/string/string.h"
#include "deps/fossil/ui/ui.h"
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

#include "../plugins/chunking_debug_tools/chunking_debug_tools.h"

#include <stdio.h>

#define GUI_MENU_STACK_CAP 16
#define GUI_MENU_STACK_LAST ((GUI_MENU_STACK_CAP) - 1)

#define MENU_TITLE_BUTTON_COUNT 4
#define MENU_SETTINGS_BUTTON_COUNT 7
#define MENU_PAUSE_BUTTON_COUNT 3

#define MENU_TITLE_BUTTON_ROW_COUNT 3
#define MENU_SETTINGS_BUTTON_ROW_COUNT 5
#define MENU_PAUSE_BUTTON_ROW_COUNT 3

#define MENU_WORLD_LOAD_CHUNK_GIZMO_PIXEL_HEIGHT 250

/* ---- section: declarations ----------------------------------------------- */

/**
 *  @internal
 */
static char str_menu_id_name_internal[MENU_ID_COUNT][FSL_ID_CAP] = {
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
static u32 gui_menu_capability_def_internal[MENU_ID_COUNT] = {
	/* none */
	FLAG_MENU_HIDE_CURSOR |
	FLAG_MENU_USE_PLAYER_CAMERA |
	FLAG_MENU_USE_INPUT,

	/* title */
	FLAG_MENU_USE_CURSOR |
	FLAG_MENU_CAN_PAUSE |
	FLAG_MENU_USE_INPUT,

	/* settings */
	FLAG_MENU_USE_CURSOR |
	FLAG_MENU_CAN_PAUSE |
	FLAG_MENU_USE_INPUT,

	/* pause */
	FLAG_MENU_USE_CURSOR |
	FLAG_MENU_CAN_PAUSE |
	FLAG_MENU_USE_INPUT,

	/* world_load */
	FLAG_MENU_HIDE_CURSOR |
	FLAG_MENU_CAN_PAUSE |
	FLAG_MENU_USE_PLAYER_CAMERA,

	/* inventory */
	FLAG_MENU_USE_CURSOR |
	FLAG_MENU_USE_INPUT
};

static u32 gui_menu_level_def_internal[MENU_ID_COUNT] = {0};

/**
 *  @brief stack of opened menus.
 *
 *  @internal
 */
static struct /* menu_stack */ {
	i32 i;  /* stack cursor */

	/**
	 *  index 0 is always @ref MENU_ID_NONE, opened menus start on index 1.
	 */
	enum menu_id buf[GUI_MENU_STACK_CAP];

} menu_stack = {0};

static struct /* menu_core */ {

	struct /* request */ {
		b8 menu_open;
		enum menu_id menu_open_id;
	} request;

	enum gui_cursor_state gui_cursor;
} menu_core = {0};

static v2i32 menu_button_size = {256, 32};
static v2i32 menu_settings_button_size = {336, 32};
static i32 menu_button_spacing = 4;
static i32 menu_button_font_size = 12;
i32 ui_element_data_increment = 1;
i32 ui_element_data_decrement = -1;

/* ---- section: signatures ------------------------------------------------- */

/**
 *  @internal
 */
static void gui_menu_stack_push_internal(enum menu_id menu_id);

/**
 *  @internal
 */
static void gui_menu_stack_pop_internal(void);

/* ---- section: implementation --------------------------------------------- */

void gui_menus_init(void)
{
	struct fsl_ui_element *p = NULL;
	i32 menu_title_container_height =
		menu_button_size.y * MENU_TITLE_BUTTON_ROW_COUNT +
		menu_button_spacing * (MENU_TITLE_BUTTON_ROW_COUNT - 1);
	i32 menu_settings_container_height =
		menu_settings_button_size.y * MENU_SETTINGS_BUTTON_ROW_COUNT +
		menu_button_spacing * (MENU_SETTINGS_BUTTON_ROW_COUNT - 1);
	i32 menu_pause_container_height =
		menu_button_size.y * MENU_PAUSE_BUTTON_ROW_COUNT +
		menu_button_spacing * (MENU_PAUSE_BUTTON_ROW_COUNT - 1);

	/* menu text game name */
	p = &hhc_ui_element[UI_ELEMENT_MENU_GAME_NAME];
	fsl_ui_element_init(p, FSL_UI_ELEMENT_TYPE_LABEL);
	fsl_ui_element_position_set(p, 0, 0, 0, 0, SET_MARGIN, -SET_MARGIN);
	fsl_ui_element_alignment_set(p, 0.0f, 1.0f);
	fsl_ui_element_justification_set(p, 0.0f, 1.0f);
	fsl_ui_element_tint_hex_set(p, UI_TINT_TEXT_BUTTON_DEFAULT);
	fsl_ui_element_text_font_set(p, hhc_font_buf[FONT_MONO_BOLD]);
	fsl_ui_element_text_font_size_set(p, 0, FONT_SIZE_MENU_SUB_TEXT);
	fsl_ui_element_text_shadow_set(p, TRUE, 0, 0, 1, 1);
	fsl_ui_element_text_shadow_tint_hex_set(p, FSL_TEXT_COLOR_SHADOW);
	fsl_ui_element_text_string_set(p, GAME_NAME, NULL);

	/* menu text game version */
	p = &hhc_ui_element[UI_ELEMENT_MENU_GAME_VERSION];
	fsl_ui_element_init(p, FSL_UI_ELEMENT_TYPE_LABEL);
	fsl_ui_element_position_set(p, 0, 0, 0, 0, -SET_MARGIN, -SET_MARGIN);
	fsl_ui_element_alignment_set(p, 1.0f, 1.0f);
	fsl_ui_element_justification_set(p, 1.0f, 1.0f);
	fsl_ui_element_tint_hex_set(p, UI_TINT_TEXT_BUTTON_DEFAULT);
	fsl_ui_element_text_font_set(p, hhc_font_buf[FONT_MONO_BOLD]);
	fsl_ui_element_text_font_size_set(p, 0, FONT_SIZE_MENU_SUB_TEXT);
	fsl_ui_element_text_shadow_set(p, TRUE, 0, 0, 1, 1);
	fsl_ui_element_text_shadow_tint_hex_set(p, FSL_TEXT_COLOR_SHADOW);
	fsl_ui_element_text_string_set(p, GAME_VERSION, NULL);

	/* dim rectangle menu title */
	p = &hhc_ui_element[UI_ELEMENT_MENU_TITLE_RECTANGLE_DIM];
	fsl_ui_element_init(p, FSL_UI_ELEMENT_TYPE_RECTANGLE);
	fsl_ui_element_flags_add(p, FSL_FLAG_UI_EXPAND_X | FSL_FLAG_UI_EXPAND_Y);
	fsl_ui_element_tint_hex_set(p, 0x1b1e20ff);

	/* dim rectangle menu settings */
	p = &hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_RECTANGLE_DIM];
	fsl_ui_element_init(p, FSL_UI_ELEMENT_TYPE_RECTANGLE);
	fsl_ui_element_flags_add(p, FSL_FLAG_UI_EXPAND_X | FSL_FLAG_UI_EXPAND_Y);
	fsl_ui_element_tint_hex_set(p, 0x0000004c);

	/* dim rectangle menu pause */
	p = &hhc_ui_element[UI_ELEMENT_MENU_PAUSE_RECTANGLE_DIM];
	fsl_ui_element_init(p, FSL_UI_ELEMENT_TYPE_RECTANGLE);
	fsl_ui_element_flags_add(p, FSL_FLAG_UI_EXPAND_X | FSL_FLAG_UI_EXPAND_Y);
	fsl_ui_element_tint_hex_set(p, 0x0000004c);

	/* container menu title buttons */
	p = &hhc_ui_element[UI_ELEMENT_MENU_TITLE_CONTAINER];
	fsl_ui_element_init(p, FSL_UI_ELEMENT_TYPE_CONTAINER);
	fsl_ui_element_size_set(p, 0, 0, menu_button_size.x, menu_title_container_height);
	fsl_ui_element_alignment_set(p, 0.5f, 0.5f);
	fsl_ui_element_justification_set(p, 0.5f, 0.5f);

	/* container menu settings buttons */
	p = &hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_CONTAINER];
	fsl_ui_element_init(p, FSL_UI_ELEMENT_TYPE_CONTAINER);
	fsl_ui_element_size_set(p, 0, 0,
		menu_settings_button_size.x, menu_settings_container_height);
	fsl_ui_element_alignment_set(p, 0.5f, 0.5f);
	fsl_ui_element_justification_set(p, 0.5f, 0.5f);

	/* container menu pause buttons */
	p = &hhc_ui_element[UI_ELEMENT_MENU_PAUSE_CONTAINER];
	fsl_ui_element_init(p, FSL_UI_ELEMENT_TYPE_CONTAINER);
	fsl_ui_element_size_set(p, 0, 0, menu_button_size.x, menu_pause_container_height);
	fsl_ui_element_alignment_set(p, 0.5f, 0.5f);
	fsl_ui_element_justification_set(p, 0.5f, 0.5f);

	/* container menu world-load */
	p = &hhc_ui_element[UI_ELEMENT_MENU_WORLD_LOAD_CONTAINER];
	fsl_ui_element_init(p, FSL_UI_ELEMENT_TYPE_CONTAINER);
	fsl_ui_element_position_set(p, 0, 0, 0, 0, 0,
		MENU_WORLD_LOAD_CHUNK_GIZMO_PIXEL_HEIGHT / 6);
	fsl_ui_element_size_set(p, 0, 0,
		MENU_WORLD_LOAD_CHUNK_GIZMO_PIXEL_HEIGHT / 2,
		MENU_WORLD_LOAD_CHUNK_GIZMO_PIXEL_HEIGHT / 2);
	fsl_ui_element_alignment_set(p, 0.5f, 0.5f);
	fsl_ui_element_justification_set(p, 0.5f, 0.5f);

	/* menu title buttons */
	ui_button_init(&hhc_ui_element[UI_ELEMENT_MENU_TITLE_BUTTON_SINGLEPLAYER],
		&hhc_ui_element[UI_ELEMENT_MENU_TITLE_CONTAINER],
		ui_button_click_func_menu_title_singleplayer, NULL, TRUE);
	ui_button_init(&hhc_ui_element[UI_ELEMENT_MENU_TITLE_BUTTON_MULTIPLAYER],
		&hhc_ui_element[UI_ELEMENT_MENU_TITLE_CONTAINER],
		ui_button_click_func_menu_title_multiplayer, NULL, FALSE);
	ui_button_init(&hhc_ui_element[UI_ELEMENT_MENU_TITLE_BUTTON_SETTINGS],
		&hhc_ui_element[UI_ELEMENT_MENU_TITLE_CONTAINER],
		ui_button_click_func_menu_settings, NULL, TRUE);
	ui_button_init(&hhc_ui_element[UI_ELEMENT_MENU_TITLE_BUTTON_QUIT],
		&hhc_ui_element[UI_ELEMENT_MENU_TITLE_CONTAINER],
		ui_button_click_func_menu_title_quit, NULL, TRUE);

	/* menu settings buttons */
	ui_button_init(&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_BUTTON_VSYNC],
		&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_CONTAINER],
		ui_button_click_func_menu_settings_vsync, NULL, TRUE);
	ui_button_init(&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_BUTTON_GUI_SCALE],
		&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_CONTAINER],
		ui_button_click_func_menu_settings_gui_scale, NULL, TRUE);
	ui_button_init(&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_BUTTON_AA],
		&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_CONTAINER],
		ui_button_click_func_menu_settings_msaa, NULL, TRUE);
	ui_button_init(&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_BUTTON_AO],
		&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_CONTAINER],
		ui_button_click_func_menu_settings_ssao, NULL, TRUE);
	ui_button_init(&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_BUTTON_RENDER_DISTANCE_SUB],
		&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_CONTAINER],
		ui_button_click_func_menu_settings_render_distance,
		&ui_element_data_decrement, TRUE);
	ui_button_init(&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_BUTTON_RENDER_DISTANCE],
		&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_CONTAINER],
		NULL, NULL, TRUE);
	ui_button_init(&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_BUTTON_RENDER_DISTANCE_ADD],
		&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_CONTAINER],
		ui_button_click_func_menu_settings_render_distance,
		&ui_element_data_increment, TRUE);
	ui_button_init(&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_BUTTON_APPLY],
		&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_CONTAINER],
		NULL, NULL, FALSE);
	ui_button_init(&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_BUTTON_CANCEL],
		&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_CONTAINER],
		ui_button_click_func_menu_settings_cancel, NULL, TRUE);

	/* menu pause buttons */
	ui_button_init(&hhc_ui_element[UI_ELEMENT_MENU_PAUSE_BUTTON_RESUME],
		&hhc_ui_element[UI_ELEMENT_MENU_PAUSE_CONTAINER],
		ui_button_click_func_menu_pause_resume, NULL, TRUE);
	ui_button_init(&hhc_ui_element[UI_ELEMENT_MENU_PAUSE_BUTTON_SETTINGS],
		&hhc_ui_element[UI_ELEMENT_MENU_PAUSE_CONTAINER],
		ui_button_click_func_menu_settings, NULL, TRUE);
	ui_button_init(&hhc_ui_element[UI_ELEMENT_MENU_PAUSE_BUTTON_QUIT],
		&hhc_ui_element[UI_ELEMENT_MENU_PAUSE_CONTAINER],
		ui_button_click_func_menu_pause_quit_to_title, NULL, TRUE);

	/* menu title button labels */
	ui_button_label_init(&hhc_ui_element[UI_ELEMENT_MENU_TITLE_BUTTON_SINGLEPLAYER_LABEL],
		&hhc_ui_element[UI_ELEMENT_MENU_TITLE_BUTTON_SINGLEPLAYER],
		"Singleplayer", 0.5f, 0.5f);
	ui_button_label_init(&hhc_ui_element[UI_ELEMENT_MENU_TITLE_BUTTON_MULTIPLAYER_LABEL],
		&hhc_ui_element[UI_ELEMENT_MENU_TITLE_BUTTON_MULTIPLAYER],
		"Multiplayer", 0.5f, 0.5f);
	ui_button_label_init(&hhc_ui_element[UI_ELEMENT_MENU_TITLE_BUTTON_SETTINGS_LABEL],
		&hhc_ui_element[UI_ELEMENT_MENU_TITLE_BUTTON_SETTINGS],
		"Settings", 0.5f, 0.5f);
	ui_button_label_init(&hhc_ui_element[UI_ELEMENT_MENU_TITLE_BUTTON_QUIT_LABEL],
		&hhc_ui_element[UI_ELEMENT_MENU_TITLE_BUTTON_QUIT],
		"Quit", 0.5f, 0.5f);

	/* menu settings button labels */
	ui_button_label_init(&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_BUTTON_VSYNC_LABEL],
		&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_BUTTON_VSYNC],
		fsl_stringf("VSYNC: %s", settings.vsync ? "ON" : "OFF"), 0.5f, 0.5f);
	ui_button_label_init(&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_BUTTON_GUI_SCALE_LABEL],
		&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_BUTTON_GUI_SCALE],
		fsl_stringf("GUI Scale: %.1f", settings.gui_scale), 0.5f, 0.5f);
	ui_button_label_init(&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_BUTTON_MSAA_LABEL],
		&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_BUTTON_AA],
		settings.anti_aliasing ? "Anti-Aliasing: MSAA 4x" : "Anti-Aliasing: OFF", 0.5f, 0.5f);

	ui_button_label_init(&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_BUTTON_SSAO_LABEL],
		&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_BUTTON_AO],
		NULL, 0.5f, 0.5f);
	switch (settings.ambient_occlusion_version) {
	case 1:
		fsl_ui_element_text_string_set(
			&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_BUTTON_SSAO_LABEL],
			"Ambient Occlusion: VBAO", NULL);
		break;

	case 2:
		fsl_ui_element_text_string_set(
			&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_BUTTON_SSAO_LABEL],
			"Ambient Occlusion: SSAO", NULL);
		break;

	default:
		fsl_ui_element_text_string_set(
			&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_BUTTON_SSAO_LABEL],
			"Ambient Occlusion: OFF", NULL);
		break;

	}

	ui_button_label_init(&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_BUTTON_RENDER_DISTANCE_SUB_LABEL],
		&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_BUTTON_RENDER_DISTANCE_SUB],
		"-", 0.5f, 0.5f);
	ui_button_label_init(&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_BUTTON_RENDER_DISTANCE_LABEL],
		&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_BUTTON_RENDER_DISTANCE],
		fsl_stringf("Render Distance: %u", settings.render_distance), 0.5f, 0.5f);
	ui_button_label_init(&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_BUTTON_RENDER_DISTANCE_ADD_LABEL],
		&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_BUTTON_RENDER_DISTANCE_ADD],
		"+", 0.5f, 0.5f);
	ui_button_label_init(&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_BUTTON_APPLY_LABEL],
		&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_BUTTON_APPLY],
		"Apply", 0.5f, 0.5f);
	ui_button_label_init(&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_BUTTON_CANCEL_LABEL],
		&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_BUTTON_CANCEL],
		"Cancel", 0.5f, 0.5f);

	/* menu pause button labels */
	ui_button_label_init(&hhc_ui_element[UI_ELEMENT_MENU_PAUSE_BUTTON_RESUME_LABEL],
		&hhc_ui_element[UI_ELEMENT_MENU_PAUSE_BUTTON_RESUME],
		"Resume", 0.5f, 0.5f);
	ui_button_label_init(&hhc_ui_element[UI_ELEMENT_MENU_PAUSE_BUTTON_SETTINGS_LABEL],
		&hhc_ui_element[UI_ELEMENT_MENU_PAUSE_BUTTON_SETTINGS],
		"Settings", 0.5f, 0.5f);
	ui_button_label_init(&hhc_ui_element[UI_ELEMENT_MENU_PAUSE_BUTTON_QUIT_LABEL],
		&hhc_ui_element[UI_ELEMENT_MENU_PAUSE_BUTTON_QUIT],
		"Quit to Title", 0.5f, 0.5f);

	fsl_ui_element_event_callback_set(
		&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_BUTTON_RENDER_DISTANCE_SUB],
		FSL_UI_EVENT_TYPE_CLICK,
		ui_button_click_func_menu_settings_render_distance,
		&ui_element_data_decrement);
	fsl_ui_element_event_callback_set(
		&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_BUTTON_RENDER_DISTANCE_ADD],
		FSL_UI_EVENT_TYPE_CLICK,
		ui_button_click_func_menu_settings_render_distance,
		&ui_element_data_increment);

	/* menu world-load chunk gizmo */
	p = &hhc_ui_element[UI_ELEMENT_MENU_WORLD_LOAD_CHUNK_GIZMO];
	fsl_ui_element_init(p, FSL_UI_ELEMENT_TYPE_CUSTOM);
	fsl_ui_element_size_set(p, 0, 0,
		MENU_WORLD_LOAD_CHUNK_GIZMO_PIXEL_HEIGHT,
		MENU_WORLD_LOAD_CHUNK_GIZMO_PIXEL_HEIGHT);
	fsl_ui_element_justification_set(p, 0.5f, 0.0f);
	fsl_ui_element_attach(&hhc_ui_element[UI_ELEMENT_MENU_WORLD_LOAD_CONTAINER],
		&hhc_ui_element[UI_ELEMENT_MENU_WORLD_LOAD_CHUNK_GIZMO]);

	/* menu world-load label */
	p = &hhc_ui_element[UI_ELEMENT_MENU_WORLD_LOAD_STATUS_LABEL];
	fsl_ui_element_init(p, FSL_UI_ELEMENT_TYPE_LABEL);
	fsl_ui_element_position_set(p, 0, 0, 0, 0, 0,
		MENU_WORLD_LOAD_CHUNK_GIZMO_PIXEL_HEIGHT / 2);
	fsl_ui_element_alignment_set(p, 0.5f, 0.5f);
	fsl_ui_element_justification_set(p, 0.5f, 0.0f);
	fsl_ui_element_tint_hex_set(p, UI_TINT_TEXT_BUTTON_DEFAULT);
	fsl_ui_element_text_font_set(p, hhc_font_buf[FONT_MONO_BOLD]);
	fsl_ui_element_text_font_size_set(p, 0, menu_button_font_size);
	fsl_ui_element_text_shadow_set(p, TRUE,
		FSL_TEXT_OFFSET_SHADOW, FSL_TEXT_OFFSET_SHADOW, 0, 0);
	fsl_ui_element_text_shadow_tint_hex_set(p, UI_TINT_TEXT_BUTTON_SHADOW);
	fsl_ui_element_attach(&hhc_ui_element[UI_ELEMENT_MENU_WORLD_LOAD_CONTAINER], p);

	/* ---- setup menu levels ------------------------------------------- */

	gui_menu_level_def_internal[MENU_ID_NONE] = 0;
	gui_menu_level_def_internal[MENU_ID_TITLE] = 1;
	gui_menu_level_def_internal[MENU_ID_SETTINGS] = 2;
	gui_menu_level_def_internal[MENU_ID_PAUSE] = 1;
	gui_menu_level_def_internal[MENU_ID_WORLD_LOAD] = 1;
	gui_menu_level_def_internal[MENU_ID_INVENTORY] = 1;

	gui_request_menu_open(MENU_ID_TITLE, FALSE);
}

void ui_button_init(struct fsl_ui_element *element, struct fsl_ui_element *parent,
	fsl_ui_event_func click_func, void *data, b8 is_functional)
{
	fsl_ui_element_init(element, FSL_UI_ELEMENT_TYPE_BUTTON);
	fsl_ui_element_texture_set(element, &hhc_texture_buf[TEXTURE_BUTTON]);
	fsl_ui_element_uv_set(element, 0, 0,
		hhc_texture_buf[TEXTURE_BUTTON].size.x,
		hhc_texture_buf[TEXTURE_BUTTON].size.y);
	fsl_ui_element_corner_size_set(element, 8);

	if (is_functional) {
		fsl_ui_element_event_callback_set(element, FSL_UI_EVENT_TYPE_ENTER,
			ui_button_enter_func, NULL);
		fsl_ui_element_event_callback_set(element, FSL_UI_EVENT_TYPE_LEAVE,
			ui_button_leave_func, NULL);
		fsl_ui_element_event_callback_set(element, FSL_UI_EVENT_TYPE_CLICK,
			click_func, data);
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

void ui_button_update(struct fsl_ui_element *element, i32 pos_x, i32 pos_y,
	i32 size_x, i32 size_y, f32 align_x, f32 align_y)
{
	fsl_ui_element_position_set(element, 0, 0, 0, 0, pos_x, pos_y);
	fsl_ui_element_size_set(element, 0, 0, size_x, size_y);
	fsl_ui_element_alignment_set(element, align_x, align_y);
}

void ui_button_label_init(struct fsl_ui_element *element, struct fsl_ui_element *button,
	const char *string, f32 align_x, f32 align_y)
{
	fsl_ui_element_init(element, FSL_UI_ELEMENT_TYPE_LABEL);
	fsl_ui_element_alignment_set(element, align_x, align_y);
	fsl_ui_element_justification_set(element, 0.5f, 0.5f);
	fsl_ui_element_tint_hex_set(element, UI_TINT_TEXT_BUTTON_DEFAULT);
	fsl_ui_element_text_font_set(element, hhc_font_buf[FONT_MONO_BOLD]);
	fsl_ui_element_text_font_size_set(element, 0, menu_button_font_size);
	fsl_ui_element_text_shadow_set(element, TRUE,
		FSL_TEXT_OFFSET_SHADOW, FSL_TEXT_OFFSET_SHADOW, 0, 0);
	fsl_ui_element_text_shadow_tint_hex_set(element, UI_TINT_TEXT_BUTTON_SHADOW);
	fsl_ui_element_text_string_set(element, string, NULL);

	if (button) {
		fsl_ui_element_attach(button, element);
		fsl_ui_element_event_callback_set(button,
			FSL_UI_EVENT_TYPE_ENTER,
			button->event_func[FSL_UI_EVENT_TYPE_ENTER].func,
			element);
		fsl_ui_element_event_callback_set(button,
			FSL_UI_EVENT_TYPE_LEAVE,
			button->event_func[FSL_UI_EVENT_TYPE_LEAVE].func,
			element);
		fsl_ui_element_event_callback_set(button,
			FSL_UI_EVENT_TYPE_CLICK,
			button->event_func[FSL_UI_EVENT_TYPE_CLICK].func,
			element);
		fsl_ui_element_event_callback_set(button,
			FSL_UI_EVENT_TYPE_HOLD,
			button->event_func[FSL_UI_EVENT_TYPE_HOLD].func,
			element);
		fsl_ui_element_event_callback_set(button,
			FSL_UI_EVENT_TYPE_RELEASE,
			button->event_func[FSL_UI_EVENT_TYPE_RELEASE].func,
			element);
	}
	else
		fsl_ui_element_tint_hex_set(element, UI_TINT_TEXT_BUTTON_DISABLED);
}

void gui_menu_title_update(void)
{
	u32 i = 0;
	u32 j = 0;
	v2i32 pos[UI_ELEMENT_MENU_TITLE_BUTTON_MAX] = {0};
	v2i32 size[UI_ELEMENT_MENU_TITLE_BUTTON_MAX] = {0};
	v2f32 align[UI_ELEMENT_MENU_TITLE_BUTTON_MAX] = {0};

	pos[0].x = 0;
	pos[0].y = 0;
	pos[1].x = 0;
	pos[1].y = menu_button_spacing;
	pos[2].x = 0;
	pos[2].y = menu_button_spacing * 2;
	pos[3].x = menu_button_spacing;
	pos[3].y = menu_button_spacing * 2;

	size[0].x = menu_button_size.x;
	size[0].y = menu_button_size.y;
	size[1].x = menu_button_size.x;
	size[1].y = menu_button_size.y;
	size[2].x = menu_button_size.x / 2 - menu_button_spacing / 2;
	size[2].y = menu_button_size.y;
	size[3].x = menu_button_size.x / 2 - menu_button_spacing / 2;
	size[3].y = menu_button_size.y;

	align[0].x = 0.0f;
	align[0].y = 0.0f;
	align[1].x = 0.0f;
	align[1].y = -1.0f;
	align[2].x = 0.0f;
	align[2].y = -2.0f;
	align[3].x = -1.0f;
	align[3].y = -2.0f;

	for (i = UI_ELEMENT_MENU_TITLE_FIRST; i < UI_ELEMENT_MENU_TITLE_BUTTON_MAX; ++i, ++j)
		ui_button_update(&hhc_ui_element[i],
			pos[j].x, pos[j].y,
			size[j].x, size[j].y,
			align[j].x, align[j].y);
}

void gui_menu_settings_update(void)
{
	u32 i = 0;
	u32 j = 0;
	v2i32 size[UI_ELEMENT_MENU_SETTINGS_BUTTON_MAX] = {0};
	v2i32 pos[UI_ELEMENT_MENU_SETTINGS_BUTTON_MAX] = {0};
	v2f32 align[UI_ELEMENT_MENU_SETTINGS_BUTTON_MAX] = {0};

	size[0].x = menu_settings_button_size.x;
	size[0].y = menu_settings_button_size.y;
	size[1].x = menu_settings_button_size.x;
	size[1].y = menu_settings_button_size.y;
	size[2].x = menu_settings_button_size.x / 2 - menu_button_spacing / 2;
	size[2].y = menu_settings_button_size.y;
	size[3].x = menu_settings_button_size.x / 2 - menu_button_spacing / 2;
	size[3].y = menu_settings_button_size.y;
	size[4].x = menu_settings_button_size.y;
	size[4].y = menu_settings_button_size.y;
	size[5].x = menu_settings_button_size.x - menu_settings_button_size.y * 2 - menu_button_spacing * 2;
	size[5].y = menu_settings_button_size.y;
	size[6].x = menu_settings_button_size.y;
	size[6].y = menu_settings_button_size.y;
	size[7].x = menu_settings_button_size.x / 2 - menu_button_spacing / 2;
	size[7].y = menu_settings_button_size.y;
	size[8].x = menu_settings_button_size.x / 2 - menu_button_spacing / 2;
	size[8].y = menu_settings_button_size.y;

	pos[0].x = 0;
	pos[0].y = 0;
	pos[1].x = 0;
	pos[1].y = menu_button_spacing;
	pos[2].x = 0;
	pos[2].y = menu_button_spacing * 2;
	pos[3].x = menu_button_spacing;
	pos[3].y = menu_button_spacing * 2;
	pos[4].x = 0;
	pos[4].y = menu_button_spacing * 3;
	pos[5].x = size[4].x + menu_button_spacing;
	pos[5].y = menu_button_spacing * 3;
	pos[6].x = pos[5].x + size[5].x + menu_button_spacing;
	pos[6].y = menu_button_spacing * 3;
	pos[7].x = 0;
	pos[7].y = menu_button_spacing * 4;
	pos[8].x = menu_button_spacing;
	pos[8].y = menu_button_spacing * 4;

	align[0].x = 0.0f;
	align[0].y = 0.0f;
	align[1].x = 0.0f;
	align[1].y = -1.0f;
	align[2].x = 0.0f;
	align[2].y = -2.0f;
	align[3].x = -1.0f;
	align[3].y = -2.0f;
	align[4].x = 0.0f;
	align[4].y = -3.0f;
	align[5].x = 0.0f;
	align[5].y = -3.0f;
	align[6].x = 0.0f;
	align[6].y = -3.0f;
	align[7].x = 0.0f;
	align[7].y = -4.0f;
	align[8].x = -1.0f;
	align[8].y = -4.0f;

	fsl_ui_element_text_string_set(
		&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_BUTTON_RENDER_DISTANCE_LABEL],
		fsl_stringf("Render Distance: %u", settings.render_distance), NULL);

	for (i = UI_ELEMENT_MENU_SETTINGS_FIRST; i < UI_ELEMENT_MENU_SETTINGS_BUTTON_MAX; ++i, ++j)
		ui_button_update(&hhc_ui_element[i],
			pos[j].x, pos[j].y,
			size[j].x, size[j].y,
			align[j].x, align[j].y);
}

void gui_menu_pause_update(void)
{
	u32 i = 0;
	u32 j = 0;
	v2i32 pos[UI_ELEMENT_MENU_PAUSE_BUTTON_MAX] = {0};
	v2i32 size[UI_ELEMENT_MENU_PAUSE_BUTTON_MAX] = {0};
	v2f32 align[UI_ELEMENT_MENU_PAUSE_BUTTON_MAX] = {0};

	pos[0].x = 0;
	pos[0].y = 0;
	pos[1].x = 0;
	pos[1].y = menu_button_spacing;
	pos[2].x = 0;
	pos[2].y = menu_button_spacing * 2;

	size[0].x = menu_button_size.x;
	size[0].y = menu_button_size.y;
	size[1].x = menu_button_size.x;
	size[1].y = menu_button_size.y;
	size[2].x = menu_button_size.x;
	size[2].y = menu_button_size.y;

	align[0].x = 0.0f;
	align[0].y = 0.0f;
	align[1].x = 0.0f;
	align[1].y = -1.0f;
	align[2].x = 0.0f;
	align[2].y = -2.0f;

	for (i = UI_ELEMENT_MENU_PAUSE_FIRST; i < UI_ELEMENT_MENU_PAUSE_BUTTON_MAX; ++i, ++j)
		ui_button_update(&hhc_ui_element[i],
			pos[j].x, pos[j].y,
			size[j].x, size[j].y,
			align[j].x, align[j].y);
}

void gui_menu_world_load_update(void)
{
	chunk_debug_chunk_gizmo_bake(TRUE);
}

void gui_menus_draw(void)
{
	enum menu_id menu_curr = menu_stack.buf[menu_stack.i];
	b8 menu_main = FALSE;
	u32 i = 0;

	switch (menu_stack.buf[menu_stack.i]) {
	case MENU_ID_TITLE:
		menu_main = TRUE;
		gui_menu_title_update();
		fsl_ui_element_draw(&hhc_ui_element[UI_ELEMENT_MENU_TITLE_RECTANGLE_DIM]);
		fsl_ui_element_draw(&hhc_ui_element[UI_ELEMENT_MENU_TITLE_CONTAINER]);
		for (i = UI_ELEMENT_MENU_TITLE_FIRST; i < UI_ELEMENT_MENU_TITLE_MAX; ++i)
			fsl_ui_element_draw(&hhc_ui_element[i]);
		break;

	case MENU_ID_SETTINGS:
		menu_main = TRUE;
		gui_menu_settings_update();
		if (core.flag.world_entered)
			fsl_ui_element_draw(&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_RECTANGLE_DIM]);
		else
			fsl_ui_element_draw(&hhc_ui_element[UI_ELEMENT_MENU_TITLE_RECTANGLE_DIM]);
		fsl_ui_element_draw(&hhc_ui_element[UI_ELEMENT_MENU_SETTINGS_CONTAINER]);
		for (i = UI_ELEMENT_MENU_SETTINGS_FIRST; i < UI_ELEMENT_MENU_SETTINGS_MAX; ++i)
			fsl_ui_element_draw(&hhc_ui_element[i]);
		break;

	case MENU_ID_PAUSE:
		menu_main = TRUE;
		gui_menu_pause_update();
		fsl_ui_element_draw(&hhc_ui_element[UI_ELEMENT_MENU_PAUSE_RECTANGLE_DIM]);
		fsl_ui_element_draw(&hhc_ui_element[UI_ELEMENT_MENU_PAUSE_CONTAINER]);
		for (i = UI_ELEMENT_MENU_PAUSE_FIRST; i < UI_ELEMENT_MENU_PAUSE_MAX; ++i)
			fsl_ui_element_draw(&hhc_ui_element[i]);
		break;

	case MENU_ID_WORLD_LOAD:
		gui_menu_world_load_update();
		fsl_ui_element_draw(&hhc_ui_element[UI_ELEMENT_MENU_TITLE_RECTANGLE_DIM]);
		fsl_ui_element_draw(&hhc_ui_element[UI_ELEMENT_MENU_WORLD_LOAD_CONTAINER]);
		chunk_debug_chunk_gizmo_draw(&hhc_ui_element[UI_ELEMENT_MENU_WORLD_LOAD_CHUNK_GIZMO],
				&world_curr.player->camera_hud);
		fsl_ui_element_draw(&hhc_ui_element[UI_ELEMENT_MENU_WORLD_LOAD_STATUS_LABEL]);
		break;

	case MENU_ID_INVENTORY:
		if (core.flag.hud)
			fsl_ui_element_draw(&hhc_ui_element[UI_ELEMENT_CONTAINER_INVENTORY_SURVIVAL]);
		break;

	default:
		break;
	}

	fsl_ui_start(FALSE);

	if (menu_main) {
		fsl_ui_element_draw(&hhc_ui_element[UI_ELEMENT_MENU_GAME_NAME]);
		fsl_ui_element_draw(&hhc_ui_element[UI_ELEMENT_MENU_GAME_VERSION]);
	}

	if (core.flag.super_debug)
		gui_cursor_enable();
	else if (gui_menu_capability_def_internal[menu_curr] & FLAG_MENU_HIDE_CURSOR)
		gui_cursor_disable();
	else if (gui_menu_capability_def_internal[menu_curr] & FLAG_MENU_USE_CURSOR)
		gui_cursor_enable();
}

void gui_menu_world_load_label_status_text_string_set(const char *string)
{
	fsl_ui_element_text_string_set(&hhc_ui_element[UI_ELEMENT_MENU_WORLD_LOAD_STATUS_LABEL],
		string, NULL);
}

/* ---- section: implementation: menu state --------------------------------- */

void gui_cursor_enable(void)
{
	if (menu_core.gui_cursor == STATE_GUI_CURSOR_ENABLED)
		return;
	glfwSetInputMode(render->window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
	gui_cursor_center();
	menu_core.gui_cursor = STATE_GUI_CURSOR_ENABLED;
}

void gui_cursor_disable(void)
{
	if (menu_core.gui_cursor == STATE_GUI_CURSOR_DISABLED)
		return;
	if (!core.flag.super_debug) {
		gui_cursor_center();
		glfwSetInputMode(render->window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
		menu_core.gui_cursor = STATE_GUI_CURSOR_DISABLED;
	}
}

void gui_cursor_center(void)
{
	glfwSetCursorPos(render->window, render->size.x / 2.0f, render->size.y / 2.0f);
	fsl_request_mouse_delta_skip();
}

enum menu_id gui_menu_id_get(void)
{
	return menu_stack.buf[menu_stack.i];
}

static void gui_menu_stack_push_internal(enum menu_id menu_id)
{
	menu_stack.i = gui_menu_level_def_internal[menu_id];
	menu_stack.buf[menu_stack.i] = menu_id;
}

static void gui_menu_stack_pop_internal(void)
{
	if (menu_stack.i <= 0) {
		LOGERROR(FSL_ERR_BUFFER_EMPTY,
			0,
			"Failed to Pop Menu Stack, Buffer Empty");
		menu_stack.i = 0;
		return;
	}

	if (menu_stack.i >= GUI_MENU_STACK_LAST)
		menu_stack.i = GUI_MENU_STACK_LAST;

	--menu_stack.i;
}

void gui_request_menu_open(enum menu_id menu_index, b8 hard)
{
	enum menu_id menu_curr = menu_stack.buf[menu_stack.i];

	if (menu_index < MENU_ID_NONE || menu_index >= MENU_ID_COUNT) {
		LOGERROR(FSL_ERR_OUT_OF_BOUNDS,
			0,
			fsl_logger_stringf("Failed to Send 'Menu Open' Request for Menu '%u', Index Out of Bounds", menu_index));
		return;
	}

	if (hard || (gui_menu_capability_def_internal[menu_curr] & FLAG_MENU_USE_INPUT)) {
		menu_core.request.menu_open = TRUE;
		menu_core.request.menu_open_id = menu_index;
	}
}

void gui_menu_open_request_respond(void)
{
	b8 menu_is_open = menu_stack.i ? TRUE : FALSE;
	b8 menu_main = FALSE;
	enum menu_id menu_id = menu_core.request.menu_open_id;
	enum menu_id menu_curr = menu_stack.buf[menu_stack.i];

	if (!menu_core.request.menu_open)
		return;

	menu_core.request.menu_open = FALSE;
	menu_core.request.menu_open_id = MENU_ID_NONE;

	if (menu_curr == MENU_ID_TITLE ||
	    menu_curr == MENU_ID_SETTINGS ||
	    menu_curr == MENU_ID_PAUSE ||
	    menu_curr == MENU_ID_WORLD_LOAD)
		menu_main = TRUE;

	switch (menu_id) {
		case MENU_ID_NONE:
			if (menu_is_open)
				gui_menu_stack_pop_internal();
			break;

		case MENU_ID_TITLE:
			gui_menu_stack_push_internal(menu_id);
			break;

		case MENU_ID_SETTINGS:
			gui_menu_stack_push_internal(menu_id);
			break;

		case MENU_ID_PAUSE:
			if (core.flag.world_loaded) {
				if (menu_is_open)
					gui_menu_stack_pop_internal();
				else
					gui_menu_stack_push_internal(menu_id);
			} else if (menu_is_open && menu_stack.i > 1) {
				gui_menu_stack_pop_internal();
			}
			break;

		case MENU_ID_WORLD_LOAD:
			gui_menu_stack_push_internal(menu_id);
			break;

		case MENU_ID_INVENTORY:
			if (menu_is_open) {
				if (!menu_main)
					gui_menu_stack_pop_internal();
			} else {
				gui_menu_stack_push_internal(menu_id);
			}
			break;

		default:
			break;
	}

	menu_curr = menu_stack.buf[menu_stack.i];

	if (gui_menu_capability_def_internal[menu_curr] & FLAG_MENU_CAN_PAUSE)
		core.flag.paused = TRUE;
	else
		core.flag.paused = FALSE;

	if (MODE_INTERNAL_PRINT_MENU_STACK)
		gui_menu_stack_print();
}

void gui_menu_stack_print(void)
{
	i32 i = 0;
	enum menu_id menu_id = MENU_ID_NONE;

	printf("menu stack {\n");
	for (; i < GUI_MENU_STACK_CAP; ++i) {
		menu_id = menu_stack.buf[i];
		printf("    [%u][id: %u]: %s %s\n", i, menu_id, str_menu_id_name_internal[menu_id],
			i == menu_stack.i ? "<-" : "");
	}
	printf("%s\n", "};");
}
