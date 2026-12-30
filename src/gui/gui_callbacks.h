#ifndef HHC_GUI_CALLBACKS_H
#define HHC_GUI_CALLBACKS_H

#include "deps/fossil/ui/ui_event.h"

void ui_panel_enter_func(struct fsl_ui_event event, void *data);
void ui_panel_leave_func(struct fsl_ui_event event, void *data);
void ui_button_enter_func(struct fsl_ui_event event, void *data);
void ui_button_leave_func(struct fsl_ui_event event, void *data);
void ui_button_click_func(struct fsl_ui_event event, void *data);
void ui_button_hold_func(struct fsl_ui_event event, void *data);
void ui_button_release_func(struct fsl_ui_event event, void *data);

void ui_button_click_func_menu_title_singleplayer(struct fsl_ui_event event, void *data);
void ui_button_click_func_menu_title_multiplayer(struct fsl_ui_event event, void *data);
void ui_button_click_func_menu_title_quit(struct fsl_ui_event event, void *data);
void ui_button_click_func_menu_settings(struct fsl_ui_event event, void *data);
void ui_button_click_func_menu_settings_vsync(struct fsl_ui_event event, void *data);
void ui_button_click_func_menu_settings_gui_scale(struct fsl_ui_event event, void *data);
void ui_button_click_func_menu_settings_msaa(struct fsl_ui_event event, void *data);
void ui_button_click_func_menu_settings_ssao(struct fsl_ui_event event, void *data);
void ui_button_click_func_menu_settings_render_distance(struct fsl_ui_event event, void *data);
void ui_button_click_func_menu_settings_cancel(struct fsl_ui_event event, void *data);
void ui_button_click_func_menu_pause_resume(struct fsl_ui_event event, void *data);
void ui_button_click_func_menu_pause_quit_to_title(struct fsl_ui_event event, void *data);

b8 gui_bake_notify_func(struct fsl_ui_element *element, void *data);
void gui_pre_bake_func(struct fsl_ui_element *element, void *data);

#endif /* HHC_GUI_CALLBACKS_H */
