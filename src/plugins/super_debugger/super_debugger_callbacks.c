#include "deps/fossil/engine/engine.h"
#include "deps/fossil/engine/engine_assets.h"
#include "deps/fossil/logger/logger.h"
#include "deps/fossil/shaders/shaders.h"
#include "deps/fossil/ui/ui_element.h"
#include "deps/fossil/ui/ui_event.h"

#include "../../settings/settings.h"

#include "../../h/main.h"
#include "../../h/assets.h"

#include "super_debugger.h"
#include "super_debugger_callbacks.h"

void super_debugger_panel_enter_func(struct fsl_ui_event event, void *data)
{
	(void)data;
	fsl_ui_element_texture_set(event.caller,
		&fsl_texture_buf[FSL_TEXTURE_INDEX_PANEL_ACTIVE]);
}

void super_debugger_panel_leave_func(struct fsl_ui_event event, void *data)
{
	(void)data;
	fsl_ui_element_texture_set(event.caller,
		&fsl_texture_buf[FSL_TEXTURE_INDEX_PANEL_INACTIVE]);
}

void super_debugger_button_enter_func(struct fsl_ui_event event, void *data)
{
	(void)data;
	fsl_ui_element_texture_set(event.caller,
		&fsl_texture_buf[FSL_TEXTURE_INDEX_BUTTON_SELECTED]);
}

void super_debugger_button_leave_func(struct fsl_ui_event event, void *data)
{
	(void)data;
	fsl_ui_element_texture_set(event.caller,
		&fsl_texture_buf[FSL_TEXTURE_INDEX_BUTTON_ACTIVE]);
}

void super_debugger_button_click_func(struct fsl_ui_event event, void *data)
{
	(void)data;
	fsl_ui_element_texture_set(event.caller,
		&fsl_texture_buf[FSL_TEXTURE_INDEX_BUTTON_PRESSED]);
}

void super_debugger_button_release_func(struct fsl_ui_event event, void *data)
{
	super_debugger_button_enter_func(event, data);
}

void super_debugger_button_click_func_toggle_logger(struct fsl_ui_event event, void *data)
{
	super_debugger_button_click_func(event, data);

	core.debug.logger ^= 1;

	super_debugger_panel_config_height_set(core.debug.logger);

	if (core.debug.logger)
		LOGDEBUG(FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
			"Logger Panel On");
	else
		LOGDEBUG(FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
			"Logger Panel Off");
}

void super_debugger_button_click_func_toggle_trans_blocks(struct fsl_ui_event event, void *data)
{
	super_debugger_button_click_func(event, data);

	if (!core.flag.world_entered)
		return;

	core.debug.trans_blocks ^= 1;

	if (core.debug.trans_blocks)
		LOGDEBUG(FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
			"Transparent Blocks On");
	else
		LOGDEBUG(FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
			"Transparent Blocks Off");
}

void super_debugger_button_click_func_toggle_bounding_boxes(struct fsl_ui_event event, void *data)
{
	super_debugger_button_click_func(event, data);

	core.debug.bounding_boxes ^= 1;

	if (core.debug.bounding_boxes)
		LOGDEBUG(FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
			"Bounding Boxes On");
	else
		LOGDEBUG(FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
			"Bounding Boxes Off");
}

void super_debugger_button_click_func_toggle_chunk_bounds(struct fsl_ui_event event, void *data)
{
	super_debugger_button_click_func(event, data);

	if (!core.flag.world_entered)
		return;

	core.debug.chunk_bounds ^= 1;

	if (core.debug.chunk_bounds)
		LOGDEBUG(FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
			"Chunk Boundaries On");
	else
		LOGDEBUG(FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
			"Chunk Boundaries Off");
}

void super_debugger_button_click_func_toggle_chunk_gizmo(struct fsl_ui_event event, void *data)
{
	super_debugger_button_click_func(event, data);

	if (!core.flag.world_entered)
		return;

	core.debug.chunk_gizmo ^= 1;

	if (core.debug.chunk_gizmo) {
		LOGDEBUG(FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
			"Chunk Gizmo On");
	} else {
		core.debug.chunk_gizmo_legend = 0;
		LOGDEBUG(FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
			"Chunk Gizmo Off");
	}
}

void super_debugger_button_click_func_toggle_chunk_scheduler_visualizer(
	struct fsl_ui_event event, void *data)
{
	super_debugger_button_click_func(event, data);

	if (!core.flag.world_entered)
		return;

	core.debug.chunk_scheduler_visualizer ^= 1;

	if (core.debug.chunk_scheduler_visualizer)
		LOGDEBUG(FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
			"Chunk Scheduler Visualizer On");
	else
		LOGDEBUG(FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
			"Chunk Scheduler Visualizer Off");
}

void super_debugger_button_click_func_toggle_chunk_receipt(struct fsl_ui_event event, void *data)
{
	super_debugger_button_click_func(event, data);

	if (!core.flag.world_entered)
		return;

	core.debug.chunk_receipt ^= 1;

	if (core.debug.chunk_receipt)
		LOGDEBUG(FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
			"Chunk Receipt On");
	else
		LOGDEBUG(FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
			"Chunk Receipt Off");
}

void super_debugger_button_click_func_reload_shaders(struct fsl_ui_event event, void *data)
{
	u32 shader_err = FSL_ERR_SUCCESS;
	u32 i = 0;

	super_debugger_button_click_func(event, data);

	++settings.gen.shader_compilation;

	for (i = 0; i < SHADER_COUNT; ++i) {
		if (fsl_shader_program_init(&hhc_shader_buf[i]) != FSL_ERR_SUCCESS)
			shader_err = FSL_ERR_SHADER_COMPILE_FAIL;
	}

	if (shader_err == FSL_ERR_SUCCESS)
		LOGDEBUG(FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
			"Shaders Reloaded");
	else
		LOGERROR(shader_err, FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
			"Failed to Reload Shaders");
}

void super_debugger_button_click_func_cycle_chunk_renderer(struct fsl_ui_event event, void *data)
{
	super_debugger_button_click_func(event, data);

	if (!core.flag.world_entered)
		return;

	core.debug.chunk_draw_version = (core.debug.chunk_draw_version + 1) % 3;

	LOGDEBUG(FSL_FLAG_LOG_NO_VERBOSE | FSL_FLAG_LOG_CMD,
		fsl_logger_stringf("Chunk Renderer Version Set to: %u",
			core.debug.chunk_draw_version));
}

b8 super_debugger_bake_notify_func(struct fsl_ui_element *element, void *data)
{
	if (data && *(u64*)data != settings.gen.gui_scale)
		return TRUE;
	return FALSE;
}

void super_debugger_pre_bake_func(struct fsl_ui_element *element, void *data)
{
	if (data)
		*(u64*)data = settings.gen.gui_scale;
	fsl_ui_element_scale_set(element, settings.gui_scale, settings.gui_scale);
}
