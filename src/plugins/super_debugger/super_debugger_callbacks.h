#ifndef HHC_SUPER_DEBUGGER_CALLBACKS_H
#define HHC_SUPER_DEBUGGER_CALLBACKS_H

#include "deps/fossil/ui/ui_types.h"

void super_debugger_panel_enter_func(struct fsl_ui_event event, void *data);
void super_debugger_panel_leave_func(struct fsl_ui_event event, void *data);
void super_debugger_button_enter_func(struct fsl_ui_event event, void *data);
void super_debugger_button_leave_func(struct fsl_ui_event event, void *data);
void super_debugger_button_click_func(struct fsl_ui_event event, void *data);
void super_debugger_button_release_func(struct fsl_ui_event event, void *data);

void super_debugger_button_click_func_toggle_logger(struct fsl_ui_event event, void *data);
void super_debugger_button_click_func_toggle_trans_blocks(struct fsl_ui_event event, void *data);
void super_debugger_button_click_func_toggle_bounding_boxes(struct fsl_ui_event event, void *data);
void super_debugger_button_click_func_toggle_chunk_bounds(struct fsl_ui_event event, void *data);
void super_debugger_button_click_func_toggle_chunk_gizmo(struct fsl_ui_event event, void *data);

void super_debugger_button_click_func_toggle_chunk_scheduler_visualizer(
	struct fsl_ui_event event, void *data);

void super_debugger_button_click_func_toggle_chunk_receipt(struct fsl_ui_event event, void *data);
void super_debugger_button_click_func_reload_shaders(struct fsl_ui_event event, void *data);
void super_debugger_button_click_func_cycle_chunk_renderer(struct fsl_ui_event event, void *data);

b8 super_debugger_bake_notify_func(struct fsl_ui_element *element, void *data);
void super_debugger_pre_bake_func(struct fsl_ui_element *element, void *data);

#endif /* HHC_SUPER_DEBUGGER_CALLBACKS_H */
