#include "deps/fossil/engine/engine.h"
#include "deps/fossil/string/string.h"
#include "deps/fossil/ui/ui_element.h"
#include "deps/fossil/ui/ui_event.h"

#include "../settings/settings.h"

#include "../h/main.h"
#include "../h/world.h"

#include "gui.h"
#include "gui_callbacks.h"
#include "gui_menus.h"

#include "../plugins/chunking_debug_tools/chunking_debug_tools.h"
#include "../plugins/super_debugger/super_debugger.h"

void ui_button_enter_func(fsl_ui_event event, void *data)
{
    fsl_ui_element_tint_hex_set(event.caller, UI_TINT_BUTTON_ACTIVE);
    if (data)
        fsl_ui_element_tint_hex_set((fsl_ui_element*)data, UI_TINT_TEXT_BUTTON_HOVER);
}

void ui_button_leave_func(fsl_ui_event event, void *data)
{
    fsl_ui_element_tint_hex_set(event.caller, UI_TINT_BUTTON_INACTIVE);
    if (data)
        fsl_ui_element_tint_hex_set((fsl_ui_element*)data, UI_TINT_TEXT_BUTTON_DEFAULT);
}

void ui_button_click_func(fsl_ui_event event, void *data)
{
    fsl_ui_element_tint_hex_set(event.caller, UI_TINT_BUTTON_SELECTED);
    if (data)
        fsl_ui_element_tint_hex_set((fsl_ui_element*)data, UI_TINT_TEXT_BUTTON_HOVER);
}

void ui_button_hold_func(fsl_ui_event event, void *data)
{
    fsl_ui_element_tint_hex_set(event.caller, UI_TINT_BUTTON_SELECTED);
    if (data)
        fsl_ui_element_tint_hex_set((fsl_ui_element*)data, UI_TINT_TEXT_BUTTON_HOVER);
}

void ui_button_release_func(fsl_ui_event event, void *data)
{
    ui_button_enter_func(event, data);
}

void ui_button_click_func_menu_title_singleplayer(fsl_ui_event event, void *data) /* TODO: make this function */
{
    ui_button_click_func(event, data);
    main_request_world_load("Poop Consistency Tester", 0);
}

void ui_button_click_func_menu_title_multiplayer(fsl_ui_event event, void *data) /* TODO: make this function */
{
    ui_button_click_func(event, data);
}

void ui_button_click_func_menu_title_quit(fsl_ui_event event, void *data)
{
    ui_button_click_func(event, data);
    fsl_request_engine_close();
}

void ui_button_click_func_menu_settings(fsl_ui_event event, void *data)
{
    ui_button_click_func(event, data);
    gui_request_menu_open(MENU_ID_SETTINGS, FALSE);
}

void ui_button_click_func_menu_settings_vsync(fsl_ui_event event, void *data)
{
    ui_button_click_func(event, data);
    settings.vsync ^= 1;
    glfwSwapInterval(settings.vsync);

    if (data)
        fsl_ui_element_text_string_set(data,
                fsl_stringf("VSYNC: %s", settings.vsync ? "ON" : "OFF"), NULL);
}

void ui_button_click_func_menu_settings_gui_scale(fsl_ui_event event, void *data)
{
    ui_button_click_func(event, data);
    settings_gui_scale_advance();
    super_debugger_bake();
    chunk_debug_chunk_gizmo_ui_update();

    if (data)
        fsl_ui_element_text_string_set(data,
                fsl_stringf("GUI Scale: %.1f", settings.gui_scale), NULL);
}

void ui_button_click_func_menu_settings_msaa(fsl_ui_event event, void *data)
{
    ui_button_click_func(event, data);

    settings.anti_aliasing ^= 1;
    fsl_request_multisample(settings.anti_aliasing, 4);

    if (data)
        fsl_ui_element_text_string_set(data,
                settings.anti_aliasing ? "MSAA: 4x" : "MSAA: OFF", NULL);
}

void ui_button_click_func_menu_settings_ssao(fsl_ui_event event, void *data)
{
    ui_button_click_func(event, data);

    settings.screen_space_ambient_occlusion ^= 1;

    if (data)
        fsl_ui_element_text_string_set(data,
                settings.screen_space_ambient_occlusion ? "SSAO: ON" : "SSAO: OFF", NULL);
}

void ui_button_click_func_menu_settings_render_distance(fsl_ui_event event, void *data)
{
    u32 render_distance = settings.render_distance + 1;

    ui_button_click_func(event, data);

    if (render_distance > SET_RENDER_DISTANCE_MAX)
        render_distance = SET_RENDER_DISTANCE_MIN;
    settings_render_distance_set(render_distance);

    if (data)
        fsl_ui_element_text_string_set(data,
                fsl_stringf("Render Distance: %u", settings.render_distance), NULL);
}

void ui_button_click_func_menu_settings_cancel(fsl_ui_event event, void *data)
{
    ui_button_click_func(event, data);
    gui_request_menu_open(MENU_ID_NONE, FALSE);
}

void ui_button_click_func_menu_pause_resume(fsl_ui_event event, void *data)
{
    ui_button_click_func(event, data);
    gui_request_menu_open(MENU_ID_NONE, FALSE);
}

void ui_button_click_func_menu_pause_quit_to_title(fsl_ui_event event, void *data)
{
    ui_button_click_func(event, data);
    request_world_exit();
}

b8 gui_bake_notify_func(fsl_ui_element *element, void *data)
{
    if (data && *(u64*)data != settings.gen.gui_scale)
    {
        *(u64*)data = settings.gen.gui_scale;
        fsl_ui_element_scale_set(element, settings.gui_scale, settings.gui_scale);
        return TRUE;
    }
    else if (settings.flag.gui_scale_dirty)
    {
        fsl_ui_element_scale_set(element, settings.gui_scale, settings.gui_scale);
        return TRUE;
    }
    return FALSE;
}
