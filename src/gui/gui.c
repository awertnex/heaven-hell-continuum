#include "deps/fossil/common/feature_macros.h"
#include "deps/fossil/common/config.h"
#include "deps/fossil/common/diagnostics.h"
#include "deps/fossil/common/engine_info.h"

#include "deps/fossil/debug/debug_assert.h"

#include "deps/fossil/assets/asset_types.h"
#include "deps/fossil/assets/assets.h"
#include "deps/fossil/logger/logger.h"
#define FSL_MATH_INCLUDE_ALL
#include "deps/fossil/math/math.h"
#include "deps/fossil/memory/memory.h"
#include "deps/fossil/shaders/shaders.h"
#include "deps/fossil/string/string.h"

#include "../chunking/chunking.h"
#include "../settings/settings.h"

#include "../h/common.h"
#include "../h/assets.h"
#include "../h/diagnostics.h"
#include "../h/game_info.h"
#include "../h/main.h"

#include "gui.h"
#include "gui_callbacks.h"
#include "gui_menus.h"

#define BLOCK_QUAD_COUNT 6
#define UI_ITEM_PITCH -25.0f
#define UI_ITEM_YAW 50.0f
#define UI_ITEM_SCALE 16.0f
#define UI_ITEM_FOV 35.0f
#define UI_ITEM_DISTANCE 3.0f

struct /* ui_item_data_internal */ {
	struct fsl_shader_program shader;
	u64 shader_compilation_gen;
	struct fsl_camera camera;
	f64 camera_distance;

	struct /* mesh_item */ {
		GLuint vao;
		GLuint quad_buf;
		b8 initialized;
	} mesh_item;

	struct /* uniform */ {
		GLint mat_perspective;
	} uniform;

} ui_item_data_internal = {0};

struct fsl_ui_element *hhc_ui_element = NULL;
u64 *hhc_ui_element_gen = NULL;

u32 gui_init(v2i32 render_size)
{
	struct fsl_ui_element *p = NULL;
	static char engine_version[FSL_ID_CAP] = {0};
	i32 text_label_len = 0;
	u32 i = 0;

	if (fsl_mem_map((void*)&hhc_ui_element, UI_ELEMENT_COUNT * sizeof(struct fsl_ui_element),
	    "gui_init().hhc_ui_element") != FSL_ERR_SUCCESS)
		return *GAME_ERR;

	if (fsl_mem_map((void*)&hhc_ui_element_gen, UI_ELEMENT_COUNT * sizeof(u64),
	    "gui_init().hhc_ui_element_gen") != FSL_ERR_SUCCESS)
		return *GAME_ERR;

	/* ---- UI items ---------------------------------------------------- */

	if (!ui_item_data_internal.mesh_item.initialized) {
		glGenVertexArrays(1, &ui_item_data_internal.mesh_item.vao);
		glGenBuffers(1, &ui_item_data_internal.mesh_item.quad_buf);

		glBindVertexArray(ui_item_data_internal.mesh_item.vao);

		glBindBuffer(GL_ARRAY_BUFFER, ui_item_data_internal.mesh_item.quad_buf);

		glEnableVertexAttribArray(0);
		glVertexAttribIPointer(0, 1, GL_UNSIGNED_INT, sizeof(u32), (void *)0);
		glVertexAttribDivisor(0, 1);

		glBindVertexArray(0);
		glBindBuffer(GL_ARRAY_BUFFER, 0);

		ui_item_data_internal.mesh_item.initialized = TRUE;
	}

	if (fsl_shader_program_init_ex(&ui_item_data_internal.shader, "UI Item", "ui_item",
	    "ui_item.vert", NULL, "ui_item.frag", GAME_DIR_NAME_SHADERS) != FSL_ERR_SUCCESS)
		goto cleanup;

	ui_item_data_internal.uniform.mat_perspective =
		glGetUniformLocation(ui_item_data_internal.shader.head.id, "mat_perspective");

	ui_item_data_internal.camera.fovy = UI_ITEM_FOV;
	ui_item_data_internal.camera.fovy_smooth = UI_ITEM_FOV;
	ui_item_data_internal.camera.ratio = (f32)render_size.x / render_size.y;
	ui_item_data_internal.camera.far = FSL_CAMERA_CLIP_FAR_UI;
	ui_item_data_internal.camera.near = FSL_CAMERA_CLIP_NEAR_DEFAULT;

	ui_item_data_internal.camera_distance = UI_ITEM_DISTANCE;

	/* ---- GUI elements ------------------------------------------------ */

	/* element: crosshair */
	p = &hhc_ui_element[UI_ELEMENT_CROSSHAIR];
	fsl_ui_element_init(p, FSL_UI_ELEMENT_TYPE_SPRITE);
	fsl_ui_element_texture_set(p, &hhc_texture_buf[TEXTURE_CROSSHAIR]);
	fsl_ui_element_uv_set(p, 0, 0, 16, 16);
	fsl_ui_element_size_set(p, 0, 0, 8, 8);
	fsl_ui_element_alignment_set(p, 0.5f, 0.5f);
	fsl_ui_element_justification_set(p, 0.5f, 0.5f);

	/* element: hotbar */
	p = &hhc_ui_element[UI_ELEMENT_HOTBAR];
	fsl_ui_element_init(p, FSL_UI_ELEMENT_TYPE_SPRITE);
	fsl_ui_element_texture_set(p, &hhc_texture_buf[TEXTURE_HOTBAR]);
	fsl_ui_element_uv_set(p, 0, 0, 169, 16);
	fsl_ui_element_position_set(&hhc_ui_element[UI_ELEMENT_HOTBAR], 0, 0, 0, 0, 0, -4);
	fsl_ui_element_size_set(p, 0, 0, 169, 16);
	fsl_ui_element_alignment_set(p, 0.5f, 1.0f);
	fsl_ui_element_justification_set(p, 0.5f, 1.0f);

	/* element: hotbar selected */
	p = &hhc_ui_element[UI_ELEMENT_HOTBAR_SELECTED];
	fsl_ui_element_init(p, FSL_UI_ELEMENT_TYPE_SPRITE);
	fsl_ui_element_texture_set(p, &hhc_texture_buf[TEXTURE_HOTBAR]);
	fsl_ui_element_uv_set(p, 0, 16, 18, 18);
	fsl_ui_element_size_set(p, 0, 0, 18, 18);
	fsl_ui_element_attach(&hhc_ui_element[UI_ELEMENT_HOTBAR], p);

	/* element: container inventory survival */
	p = &hhc_ui_element[UI_ELEMENT_CONTAINER_INVENTORY_SURVIVAL];
	fsl_ui_element_init(p, FSL_UI_ELEMENT_TYPE_SPRITE);
	fsl_ui_element_texture_set(p, &hhc_texture_buf[TEXTURE_CONTAINER_INVENTORY_SURVIVAL]);
	fsl_ui_element_uv_set(p, 0, 0, 177, 177);
	fsl_ui_element_size_set(p, 0, 0, 177, 177);
	fsl_ui_element_alignment_set(p, 0.5f, 0.5f);
	fsl_ui_element_justification_set(p, 0.5f, 0.5f);

	/* element: hud label block breaking */
	p = &hhc_ui_element[UI_ELEMENT_HUD_BLOCK_BREAKING_LABEL];
	fsl_ui_element_init(p, FSL_UI_ELEMENT_TYPE_LABEL);
	fsl_ui_element_position_set(p, 0, 0, 0, 0, 0, -4);
	fsl_ui_element_alignment_set(p, 0.5f, 1.0f);
	fsl_ui_element_justification_set(p, 0.5f, 0.0f);
	fsl_ui_element_tint_hex_set(p, COLOR_TEXT_DEFAULT);
	fsl_ui_element_text_font_set(p, hhc_font_buf[FONT_MONO_BOLD]);
	fsl_ui_element_text_font_size_set(p, 0, FONT_SIZE_HUD_TEXT);
	fsl_ui_element_attach(&hhc_ui_element[UI_ELEMENT_HOTBAR], p);

	/* element: debug info label FPS */
	p = &hhc_ui_element[UI_ELEMENT_DEBUG_INFO_FPS_LABEL];
	fsl_ui_element_init(p, FSL_UI_ELEMENT_TYPE_LABEL);
	fsl_ui_element_position_set(p, 0, 0, 0, 0, SET_MARGIN, SET_MARGIN);
	fsl_ui_element_text_font_set(p, hhc_font_buf[FONT_MONO_BOLD]);
	fsl_ui_element_text_font_size_set(p, 0, FONT_SIZE_DEBUG_INFO);

	/* element: debug info label time info */
	p = &hhc_ui_element[UI_ELEMENT_DEBUG_INFO_TIME_INFO_LABEL];
	fsl_ui_element_init(p, FSL_UI_ELEMENT_TYPE_LABEL);
	fsl_ui_element_position_set(p, 0, 0, 0, 0, SET_MARGIN, SET_MARGIN);
	fsl_ui_element_tint_hex_set(p, COLOR_TEXT_MOSS);
	fsl_ui_element_text_font_set(p, hhc_font_buf[FONT_MONO_BOLD]);
	fsl_ui_element_text_font_size_set(p, 0, FONT_SIZE_DEBUG_INFO);

	/* element: debug info label player info */
	p = &hhc_ui_element[UI_ELEMENT_DEBUG_INFO_PLAYER_INFO_LABEL];
	fsl_ui_element_init(p, FSL_UI_ELEMENT_TYPE_LABEL);
	fsl_ui_element_position_set(p, 0, 0, 0, 0, SET_MARGIN, SET_MARGIN);
	fsl_ui_element_tint_hex_set(p, COLOR_TEXT_DEFAULT);
	fsl_ui_element_text_font_set(p, hhc_font_buf[FONT_MONO_BOLD]);
	fsl_ui_element_text_font_size_set(p, 0, FONT_SIZE_DEBUG_INFO);

	/* element: debug info label target info */
	p = &hhc_ui_element[UI_ELEMENT_DEBUG_INFO_TARGET_INFO_LABEL];
	fsl_ui_element_init(p, FSL_UI_ELEMENT_TYPE_LABEL);
	fsl_ui_element_position_set(p, 0, 0, 0, 0, SET_MARGIN, SET_MARGIN);
	fsl_ui_element_tint_hex_set(p, COLOR_TEXT_DEFAULT);
	fsl_ui_element_text_font_set(p, hhc_font_buf[FONT_MONO_BOLD]);
	fsl_ui_element_text_font_size_set(p, 0, FONT_SIZE_DEBUG_INFO);

	/* element: debug info label chunk receipt */
	p = &hhc_ui_element[UI_ELEMENT_DEBUG_INFO_CHUNK_RECEIPT_LABEL];
	fsl_ui_element_init(p, FSL_UI_ELEMENT_TYPE_LABEL);
	fsl_ui_element_position_set(p, 0, 0, 0, 0, -SET_MARGIN, -SET_MARGIN);
	fsl_ui_element_alignment_set(p, 1.0f, 1.0f);
	fsl_ui_element_justification_set(p, 1.0f, 1.0f);
	fsl_ui_element_tint_hex_set(p, COLOR_TEXT_ECONOMIC);
	fsl_ui_element_text_font_set(p, hhc_font_buf[FONT_MONO_BOLD]);
	fsl_ui_element_text_font_size_set(p, 0, FONT_SIZE_DEBUG_INFO);

	/* element: debug info label build info */
	fsl_engine_string_get(engine_version, FSL_ENGINE_STR_INDEX_VERSION);
	p = &hhc_ui_element[UI_ELEMENT_DEBUG_INFO_BUILD_INFO_LABEL];
	fsl_ui_element_init(p, FSL_UI_ELEMENT_TYPE_LABEL);
	fsl_ui_element_position_set(p, 0, 0, 0, 0, SET_MARGIN, -SET_MARGIN);
	fsl_ui_element_alignment_set(p, 0.0f, 1.0f);
	fsl_ui_element_justification_set(p, 0.0f, 1.0f);
	fsl_ui_element_tint_hex_set(p, FSL_DIAGNOSTIC_COLOR_TRACE);
	fsl_ui_element_text_font_set(p, hhc_font_buf[FONT_MONO]);
	fsl_ui_element_text_font_size_set(p, 0, FONT_SIZE_DEBUG_INFO);
	fsl_ui_element_text_string_set(p,
		fsl_stringf(
			"Game:     %s v%s\n"
			"Build:    %s\n"
			"Author:   %s\n"
			"Engine:   %s v%s\n"
			"OpenGL:   %s\n"
			"GLSL:     %s\n"
			"Vendor:   %s\n"
			"Renderer: %s",
			GAME_NAME, GAME_VERSION,
			GAME_BUILD_TYPE,
			GAME_AUTHOR,
			FSL_ENGINE_NAME, engine_version,
			glGetString(GL_VERSION),
			glGetString(GL_SHADING_LANGUAGE_VERSION),
			glGetString(GL_VENDOR),
			glGetString(GL_RENDERER)),
		&text_label_len);

	FSL_ASSERT(text_label_len < FSL_UI_LABEL_TEXT_CAP);

	gui_menus_init();
	gui_graphs_init();

	for (; i < UI_ELEMENT_COUNT; ++i) {
		fsl_ui_element_bake_notify_callback_set(&hhc_ui_element[i],
			gui_bake_notify_func, &hhc_ui_element_gen[i], FALSE);
		fsl_ui_element_pre_bake_callback_set(&hhc_ui_element[i],
			gui_pre_bake_func, &hhc_ui_element_gen[i]);
	}

	*GAME_ERR = FSL_ERR_SUCCESS;
	return *GAME_ERR;

cleanup:

	gui_free();
	return *GAME_ERR;
}

void gui_update(u32 player_hotbar_index, v2i32 render_size)
{
	if (ui_item_data_internal.shader_compilation_gen != settings.gen.shader_compilation &&
	    fsl_shader_program_init(&ui_item_data_internal.shader) != FSL_ERR_SUCCESS) {
		LOGERROR(*GAME_ERR,
			FSL_FLAG_LOG_NO_VERBOSE,
			"Failed to Reload Shader 'ui_item', `fsl_shader_init()` Failed");
		ui_item_data_internal.shader_compilation_gen = settings.gen.shader_compilation;
	}

	fsl_ui_element_position_set(&hhc_ui_element[UI_ELEMENT_HOTBAR_SELECTED],
		0, 0, 0, 0, player_hotbar_index * 17 - 1, -1);

	gui_menu_open_request_respond();
}

void gui_bake(void)
{
	gui_graphs_bake();
}

void gui_free(void)
{
	fsl_shader_program_free(&ui_item_data_internal.shader);

	if (ui_item_data_internal.mesh_item.initialized) {
		ui_item_data_internal.mesh_item.initialized = FALSE;
		glDeleteBuffers(1, &ui_item_data_internal.mesh_item.quad_buf);
		glDeleteVertexArrays(1, &ui_item_data_internal.mesh_item.vao);
	}

	fsl_mem_unmap((void*)&hhc_ui_element, UI_ELEMENT_COUNT * sizeof(struct fsl_ui_element),
		"gui_free().hhc_ui_element");
	fsl_mem_unmap((void*)&hhc_ui_element_gen, UI_ELEMENT_COUNT * sizeof(u64),
		"gui_free().hhc_ui_element_gen");
}

void gui_start_ui_items(v2i32 render_size)
{
	glUseProgram(ui_item_data_internal.shader.head.id);

	ui_item_data_internal.camera.ratio = (f32)render_size.x / render_size.y;
	fsl_camera_movement_update(&ui_item_data_internal.camera,
		-ui_item_data_internal.camera_distance, 0.0, 0.0,
		0.0, 0.0, 0.0);
}

void gui_draw_ui_item(u32 item_id, f32 pos_x, f32 pos_y, v2i32 render_size)
{
	u32 quad_buf[BLOCK_QUAD_COUNT] = {0};
	f32 pitch = UI_ITEM_PITCH;
	f32 yaw = UI_ITEM_YAW;
	f32 SPCH = 0.0f, CPCH = 0.0f, SYAW = 0.0f, CYAW = 0.0f;
	m4f32 transform = {0};
	m4f32 rotation_pitch = {0};
	m4f32 rotation_yaw = {0};
	m4f32 scale = {0};
	m4f32 offset = {0};

	block_quads_compile(item_id, quad_buf);

	SPCH = fsl_sin_f32(pitch * FSL_DEG2RAD);
	CPCH = fsl_cos_f32(pitch * FSL_DEG2RAD);
	SYAW = fsl_sin_f32(yaw * FSL_DEG2RAD);
	CYAW = fsl_cos_f32(yaw * FSL_DEG2RAD);

	rotation_pitch.a11 = CPCH;
	rotation_pitch.a13 = -SPCH;
	rotation_pitch.a22 = 1.0f;
	rotation_pitch.a31 = SPCH;
	rotation_pitch.a33 = CPCH;
	rotation_pitch.a44 = 1.0f;

	rotation_yaw.a11 = CYAW;
	rotation_yaw.a12 = -SYAW;
	rotation_yaw.a21 = SYAW;
	rotation_yaw.a22 = CYAW;
	rotation_yaw.a33 = 1.0f;
	rotation_yaw.a44 = 1.0f;

	scale.a11 = settings.gui_scale;
	scale.a22 = settings.gui_scale;
	scale.a33 = settings.gui_scale;
	scale.a44 = render_size.y / UI_ITEM_SCALE;

	offset.a11 = 1.0f;
	offset.a22 = 1.0f;
	offset.a33 = 1.0f;
	offset.a41 = ((f32)(-render_size.x + UI_ITEM_SCALE * settings.gui_scale) /
		2.0 + pos_x) * render->ndc_scale.x;
	offset.a42 = ((f32)(-render_size.y + UI_ITEM_SCALE * settings.gui_scale) /
		2.0 + pos_y) * render->ndc_scale.y;
	offset.a44 = 1.0f;

	/* world space */
	transform = fsl_multiply_m4f32(rotation_yaw, rotation_pitch);
	transform = fsl_multiply_m4f32(transform,
		ui_item_data_internal.camera.projection.perspective);

	/* screen space */
	transform = fsl_multiply_m4f32(scale, transform);
	transform = fsl_multiply_m4f32(transform, offset);

	glUniformMatrix4fv(ui_item_data_internal.uniform.mat_perspective, 1, GL_FALSE,
		(const GLfloat *)&transform);

	glBindBuffer(GL_ARRAY_BUFFER, ui_item_data_internal.mesh_item.quad_buf);
	glBufferData(GL_ARRAY_BUFFER, BLOCK_QUAD_COUNT * sizeof(u32), &quad_buf, GL_DYNAMIC_DRAW);
	glBindBuffer(GL_ARRAY_BUFFER, 0);

	glBindVertexArray(ui_item_data_internal.mesh_item.vao);
	glDrawArraysInstanced(GL_TRIANGLE_FAN, 0, 4, BLOCK_QUAD_COUNT);
}
