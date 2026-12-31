#include "deps/fossil/engine/engine.h"
#include "deps/fossil/string/string.h"
#include "deps/fossil/ui/ui_types.h"

#include "../settings/settings.h"

#include "../h/main.h"
#include "../h/game_info.h"
#include "../h/world.h"

#include "gui.h"
#include "gui_callbacks.h"
#include "gui_menus.h"

#include "../plugins/chunking_debug_tools/chunking_debug_tools.h"

void ui_button_enter_func(struct fsl_ui_event event, void *data)
{
	fsl_ui_element_tint_hex_set(event.caller, UI_TINT_BUTTON_ACTIVE);
	if (data)
		fsl_ui_element_tint_hex_set((struct fsl_ui_element*)data, UI_TINT_TEXT_BUTTON_HOVER);
}

void ui_button_leave_func(struct fsl_ui_event event, void *data)
{
	fsl_ui_element_tint_hex_set(event.caller, UI_TINT_BUTTON_INACTIVE);
	if (data)
		fsl_ui_element_tint_hex_set((struct fsl_ui_element*)data, UI_TINT_TEXT_BUTTON_DEFAULT);
}

void ui_button_click_func(struct fsl_ui_event event, void *data)
{
	fsl_ui_element_tint_hex_set(event.caller, UI_TINT_BUTTON_SELECTED);
	if (data)
		fsl_ui_element_tint_hex_set((struct fsl_ui_element*)data, UI_TINT_TEXT_BUTTON_HOVER);
}

void ui_button_hold_func(struct fsl_ui_event event, void *data)
{
	fsl_ui_element_tint_hex_set(event.caller, UI_TINT_BUTTON_SELECTED);
	if (data)
		fsl_ui_element_tint_hex_set((struct fsl_ui_element*)data, UI_TINT_TEXT_BUTTON_HOVER);
}

void ui_button_release_func(struct fsl_ui_event event, void *data)
{
	ui_button_enter_func(event, data);
}

void ui_button_click_func_menu_title_singleplayer(struct fsl_ui_event event, void *data) /* TODO: make this function */
{
	ui_button_click_func(event, data);
#if GAME_RELEASE_BUILD
		main_request_world_load("New World", 0);
#else
		main_request_world_load("Poop Consistency Tester", 0);
#endif /* GAME_RELEASE_BUILD */
}

void ui_button_click_func_menu_title_multiplayer(struct fsl_ui_event event, void *data) /* TODO: make this function */
{
	ui_button_click_func(event, data);
}

void ui_button_click_func_menu_title_quit(struct fsl_ui_event event, void *data)
{
	ui_button_click_func(event, data);
	fsl_request_engine_close();
}

void ui_button_click_func_menu_settings(struct fsl_ui_event event, void *data)
{
	ui_button_click_func(event, data);
	gui_request_menu_open(MENU_ID_SETTINGS, FALSE);
}

void ui_button_click_func_menu_settings_vsync(struct fsl_ui_event event, void *data)
{
	ui_button_click_func(event, data);
	settings.vsync ^= 1;
	glfwSwapInterval(settings.vsync);

	if (data)
		fsl_ui_element_text_string_set(data,
			fsl_stringf("VSYNC: %s", settings.vsync ? "ON" : "OFF"), NULL);
}

void ui_button_click_func_menu_settings_gui_scale(struct fsl_ui_event event, void *data)
{
	ui_button_click_func(event, data);
	settings_gui_scale_advance();

	if (data)
		fsl_ui_element_text_string_set(data,
			fsl_stringf("GUI Scale: %.1f", settings.gui_scale), NULL);
}

void ui_button_click_func_menu_settings_msaa(struct fsl_ui_event event, void *data)
{
	ui_button_click_func(event, data);

	settings_anti_aliasing_set(!settings.anti_aliasing);

	if (data)
		fsl_ui_element_text_string_set(data,
			settings.anti_aliasing ? "Anti-Aliasing: MSAA 4x" : "Anti-Aliasing: OFF", NULL);
}

void ui_button_click_func_menu_settings_ssao(struct fsl_ui_event event, void *data)
{
	ui_button_click_func(event, data);

	settings.ambient_occlusion_version = (settings.ambient_occlusion_version + 1) % 3;

	if (!data)
		return;

	switch (settings.ambient_occlusion_version) {
	case 1:
		fsl_ui_element_text_string_set(data, "Ambient Occlusion: VBAO", NULL);
		break;

	case 2:
		fsl_ui_element_text_string_set(data, "Ambient Occlusion: SSAO", NULL);
		break;

	default:
		fsl_ui_element_text_string_set(data, "Ambient Occlusion: OFF", NULL);
		break;

	}
}

void ui_button_click_func_menu_settings_render_distance(struct fsl_ui_event event, void *data)
{
	u32 render_distance = settings.render_distance;

	if (data)
		render_distance += *(i32*)data;
	else
		++render_distance;

	ui_button_click_func(event, data);

	if (render_distance > SET_RENDER_DISTANCE_MAX)
		render_distance = SET_RENDER_DISTANCE_MAX;
	else if (render_distance < SET_RENDER_DISTANCE_MIN)
		render_distance = SET_RENDER_DISTANCE_MIN;

	if (render_distance != settings.render_distance)
		settings_render_distance_set(render_distance);
}

void ui_button_click_func_menu_settings_cancel(struct fsl_ui_event event, void *data)
{
	ui_button_click_func(event, data);
	gui_request_menu_open(MENU_ID_NONE, FALSE);
}

void ui_button_click_func_menu_pause_resume(struct fsl_ui_event event, void *data)
{
	ui_button_click_func(event, data);
	gui_request_menu_open(MENU_ID_NONE, FALSE);
}

void ui_button_click_func_menu_pause_quit_to_title(struct fsl_ui_event event, void *data)
{
	ui_button_click_func(event, data);
	request_world_exit();
}

b8 gui_bake_notify_func(struct fsl_ui_element *element, void *data)
{
	if (data && *(u64*)data != settings.gen.gui_scale)
		return TRUE;
	return FALSE;
}

void gui_pre_bake_func(struct fsl_ui_element *element, void *data)
{
	if (data)
		*(u64*)data = settings.gen.gui_scale;
	fsl_ui_element_scale_set(element, settings.gui_scale, settings.gui_scale);
}
