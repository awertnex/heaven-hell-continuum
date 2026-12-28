#ifndef HHC_SUPER_DEBUGGER_CALLBACKS_H
#define HHC_SUPER_DEBUGGER_CALLBACKS_H

#include "deps/fossil/ui/ui_event.h"

void super_debugger_panel_enter_func(fsl_ui_event event, void *data);
void super_debugger_panel_leave_func(fsl_ui_event event, void *data);
void super_debugger_button_enter_func(fsl_ui_event event, void *data);
void super_debugger_button_leave_func(fsl_ui_event event, void *data);
void super_debugger_button_click_func(fsl_ui_event event, void *data);
void super_debugger_button_release_func(fsl_ui_event event, void *data);

void super_debugger_button_click_func_toggle_logger(fsl_ui_event event, void *data);
void super_debugger_button_click_func_toggle_trans_blocks(fsl_ui_event event, void *data);
void super_debugger_button_click_func_toggle_bounding_boxes(fsl_ui_event event, void *data);
void super_debugger_button_click_func_toggle_chunk_bounds(fsl_ui_event event, void *data);
void super_debugger_button_click_func_toggle_chunk_gizmo(fsl_ui_event event, void *data);

void super_debugger_button_click_func_toggle_chunk_scheduler_visualizer(
	fsl_ui_event event, void *data);

void super_debugger_button_click_func_toggle_chunk_receipt(fsl_ui_event event, void *data);
void super_debugger_button_click_func_reload_shaders(fsl_ui_event event, void *data);
void super_debugger_button_click_func_cycle_chunk_renderer(fsl_ui_event event, void *data);

b8 super_debugger_bake_notify_func(fsl_ui_element *element, void *data);
void super_debugger_pre_bake_func(fsl_ui_element *element, void *data);

#endif /* HHC_SUPER_DEBUGGER_CALLBACKS_H */
