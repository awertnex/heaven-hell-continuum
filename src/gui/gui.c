#include "deps/fossil/common/feature_macros.h"
#include "deps/fossil/common/config.h"
#include "deps/fossil/common/diagnostics.h"
#include "deps/fossil/common/engine_info.h"

#include "deps/fossil/debug/debug_assert.h"

#include "deps/fossil/assets/asset_types.h"
#include "deps/fossil/assets/assets.h"
#include "deps/fossil/assets/mesh/mesh.h"
#define FSL_MATH_INCLUDE_ALL
#include "deps/fossil/math/math.h"
#include "deps/fossil/memory/memory.h"
#include "deps/fossil/shaders/shaders.h"
#include "deps/fossil/string/string.h"

#include "../settings/settings.h"

#include "../h/common.h"
#include "../h/assets.h"
#include "../h/diagnostics.h"
#include "../h/game_info.h"
#include "../h/main.h"

#include "gui.h"
#include "gui_callbacks.h"
#include "gui_menus.h"

#define UI_ITEM_PITCH -25.0f
#define UI_ITEM_YAW 50.0f
#define UI_ITEM_SCALE 16.0f

struct /* ui_item_data_internal */
{
    fsl_mesh mesh_unit_cube;
    fsl_vbo item_id_buf;
    fsl_shader_program shader;
    fsl_camera camera;
    f64 camera_distance;
} ui_item_data_internal = {0};

fsl_ui_element *hhc_ui_element = NULL;
u64 *hhc_ui_element_gen = NULL;

u32 gui_init(v2i32 render_size)
{
    fsl_ui_element *p = NULL;
    u64 *p_gen = NULL;
    static str engine_version[FSL_ID_CAP] = {0};
    i32 text_label_len = 0;

    if (
            fsl_mem_map((void*)&hhc_ui_element, UI_ELEMENT_COUNT * sizeof(fsl_ui_element),
                "gui_init().hhc_ui_element") != FSL_ERR_SUCCESS ||
            fsl_mem_map((void*)&hhc_ui_element_gen, UI_ELEMENT_COUNT * sizeof(u64),
                "gui_init().hhc_ui_element_gen") != FSL_ERR_SUCCESS)
        return *GAME_ERR;

    if (fsl_mesh_load(&ui_item_data_internal.mesh_unit_cube,
                "Unit Cube", "unit_cube", "unit_cube.obj", GAME_DIR_NAME_MODELS) != FSL_ERR_SUCCESS)
        return *GAME_ERR;

    /* ---- UI items -------------------------------------------------------- */

    glBindVertexArray(ui_item_data_internal.mesh_unit_cube.vao);

    if (fsl_vbo_init(&ui_item_data_internal.item_id_buf, 1, sizeof(GLuint), NULL,
                GL_ARRAY_BUFFER, GL_DYNAMIC_DRAW) != FSL_ERR_SUCCESS)
        goto cleanup;

    glBindBuffer(GL_ARRAY_BUFFER, ui_item_data_internal.item_id_buf.id);

    glEnableVertexAttribArray(7);
    glVertexAttribIPointer(7, 1, GL_UNSIGNED_INT, sizeof(GLuint), (void*)0);
    glVertexAttribDivisor(7, 1);

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    if (fsl_shader_program_init_ex(&ui_item_data_internal.shader, "UI Item", "ui_item",
                "ui_item.vert", NULL, "ui_item.frag", GAME_DIR_NAME_SHADERS) != FSL_ERR_SUCCESS)
        goto cleanup;

    ui_item_data_internal.camera.fovy = 35.0f;
    ui_item_data_internal.camera.fovy_smooth = 35.0f;
    ui_item_data_internal.camera.ratio = (f32)render_size.x / render_size.y;
    ui_item_data_internal.camera.far = FSL_CAMERA_CLIP_FAR_UI;
    ui_item_data_internal.camera.near = FSL_CAMERA_CLIP_NEAR_DEFAULT;

    ui_item_data_internal.camera_distance = 3.0;

    /* ---- GUI elements ---------------------------------------------------- */

    /* element: crosshair */
    p = &hhc_ui_element[UI_ELEMENT_CROSSHAIR];
    p_gen = &hhc_ui_element_gen[UI_ELEMENT_CROSSHAIR];
    fsl_ui_element_init(p, FSL_UI_ELEMENT_TYPE_SPRITE);
    fsl_ui_element_texture_set(p, &hhc_texture_buf[TEXTURE_CROSSHAIR]);
    fsl_ui_element_uv_set(p, 0, 0, 16, 16);
    fsl_ui_element_size_set(p, 0, 0, 8, 8);
    fsl_ui_element_alignment_set(p, 0.5f, 0.5f);
    fsl_ui_element_justification_set(p, 0.5f, 0.5f);
    fsl_ui_element_bake_notify_callback_set(p, gui_bake_notify_func, p_gen, FALSE);
    fsl_ui_element_pre_bake_callback_set(p, gui_pre_bake_func, p_gen);

    /* element: hotbar */
    p = &hhc_ui_element[UI_ELEMENT_HOTBAR];
    p_gen = &hhc_ui_element_gen[UI_ELEMENT_HOTBAR];
    fsl_ui_element_init(p, FSL_UI_ELEMENT_TYPE_SPRITE);
    fsl_ui_element_texture_set(p, &hhc_texture_buf[TEXTURE_HOTBAR]);
    fsl_ui_element_uv_set(p, 0, 0, 169, 16);
    fsl_ui_element_position_set(&hhc_ui_element[UI_ELEMENT_HOTBAR], 0, 0, 0, 0, 0, -4);
    fsl_ui_element_size_set(p, 0, 0, 169, 16);
    fsl_ui_element_alignment_set(p, 0.5f, 1.0f);
    fsl_ui_element_justification_set(p, 0.5f, 1.0f);
    fsl_ui_element_bake_notify_callback_set(p, gui_bake_notify_func, p_gen, FALSE);
    fsl_ui_element_pre_bake_callback_set(p, gui_pre_bake_func, p_gen);

    /* element: hotbar selected */
    p = &hhc_ui_element[UI_ELEMENT_HOTBAR_SELECTED];
    p_gen = &hhc_ui_element_gen[UI_ELEMENT_HOTBAR_SELECTED];
    fsl_ui_element_init(p, FSL_UI_ELEMENT_TYPE_SPRITE);
    fsl_ui_element_texture_set(p, &hhc_texture_buf[TEXTURE_HOTBAR]);
    fsl_ui_element_uv_set(p, 0, 16, 18, 18);
    fsl_ui_element_size_set(p, 0, 0, 18, 18);
    fsl_ui_element_attach(&hhc_ui_element[UI_ELEMENT_HOTBAR], p);
    fsl_ui_element_bake_notify_callback_set(p, gui_bake_notify_func, p_gen, FALSE);
    fsl_ui_element_pre_bake_callback_set(p, gui_pre_bake_func, p_gen);

    /* element: container inventory survival */
    p = &hhc_ui_element[UI_ELEMENT_CONTAINER_INVENTORY_SURVIVAL];
    p_gen = &hhc_ui_element_gen[UI_ELEMENT_CONTAINER_INVENTORY_SURVIVAL];
    fsl_ui_element_init(p, FSL_UI_ELEMENT_TYPE_SPRITE);
    fsl_ui_element_texture_set(p, &hhc_texture_buf[TEXTURE_CONTAINER_INVENTORY_SURVIVAL]);
    fsl_ui_element_uv_set(p, 0, 0, 177, 177);
    fsl_ui_element_size_set(p, 0, 0, 177, 177);
    fsl_ui_element_alignment_set(p, 0.5f, 0.5f);
    fsl_ui_element_justification_set(p, 0.5f, 0.5f);
    fsl_ui_element_bake_notify_callback_set(p, gui_bake_notify_func, p_gen, FALSE);
    fsl_ui_element_pre_bake_callback_set(p, gui_pre_bake_func, p_gen);

    /* element: debug info label FPS */
    p = &hhc_ui_element[UI_ELEMENT_DEBUG_INFO_FPS_LABEL];
    p_gen = &hhc_ui_element_gen[UI_ELEMENT_DEBUG_INFO_FPS_LABEL];
    fsl_ui_element_init(p, FSL_UI_ELEMENT_TYPE_LABEL);
    fsl_ui_element_position_set(p, 0, 0, 0, 0, SET_MARGIN, SET_MARGIN);
    fsl_ui_element_text_font_set(p, hhc_font_buf[FONT_MONO_BOLD]);
    fsl_ui_element_text_font_size_set(p, 0, FONT_SIZE_DEBUG_INFO);
    fsl_ui_element_bake_notify_callback_set(p, gui_bake_notify_func, p_gen, FALSE);
    fsl_ui_element_pre_bake_callback_set(p, gui_pre_bake_func, p_gen);

    /* element: debug info label time info */
    p = &hhc_ui_element[UI_ELEMENT_DEBUG_INFO_TIME_INFO_LABEL];
    p_gen = &hhc_ui_element_gen[UI_ELEMENT_DEBUG_INFO_TIME_INFO_LABEL];
    fsl_ui_element_init(p, FSL_UI_ELEMENT_TYPE_LABEL);
    fsl_ui_element_position_set(p, 0, 0, 0, 0, SET_MARGIN, SET_MARGIN);
    fsl_ui_element_tint_hex_set(p, COLOR_TEXT_MOSS);
    fsl_ui_element_text_font_set(p, hhc_font_buf[FONT_MONO_BOLD]);
    fsl_ui_element_text_font_size_set(p, 0, FONT_SIZE_DEBUG_INFO);
    fsl_ui_element_bake_notify_callback_set(p, gui_bake_notify_func, p_gen, FALSE);
    fsl_ui_element_pre_bake_callback_set(p, gui_pre_bake_func, p_gen);

    /* element: debug info label player info */
    p = &hhc_ui_element[UI_ELEMENT_DEBUG_INFO_PLAYER_INFO_LABEL];
    p_gen = &hhc_ui_element_gen[UI_ELEMENT_DEBUG_INFO_PLAYER_INFO_LABEL];
    fsl_ui_element_init(p, FSL_UI_ELEMENT_TYPE_LABEL);
    fsl_ui_element_position_set(p, 0, 0, 0, 0, SET_MARGIN, SET_MARGIN);
    fsl_ui_element_tint_hex_set(p, COLOR_TEXT_DEFAULT);
    fsl_ui_element_text_font_set(p, hhc_font_buf[FONT_MONO_BOLD]);
    fsl_ui_element_text_font_size_set(p, 0, FONT_SIZE_DEBUG_INFO);
    fsl_ui_element_bake_notify_callback_set(p, gui_bake_notify_func, p_gen, FALSE);
    fsl_ui_element_pre_bake_callback_set(p, gui_pre_bake_func, p_gen);

    /* element: debug info label target info */
    p = &hhc_ui_element[UI_ELEMENT_DEBUG_INFO_TARGET_INFO_LABEL];
    p_gen = &hhc_ui_element_gen[UI_ELEMENT_DEBUG_INFO_TARGET_INFO_LABEL];
    fsl_ui_element_init(p, FSL_UI_ELEMENT_TYPE_LABEL);
    fsl_ui_element_position_set(p, 0, 0, 0, 0, SET_MARGIN, SET_MARGIN);
    fsl_ui_element_tint_hex_set(p, COLOR_TEXT_DEFAULT);
    fsl_ui_element_text_font_set(p, hhc_font_buf[FONT_MONO_BOLD]);
    fsl_ui_element_text_font_size_set(p, 0, FONT_SIZE_DEBUG_INFO);
    fsl_ui_element_bake_notify_callback_set(p, gui_bake_notify_func, p_gen, FALSE);
    fsl_ui_element_pre_bake_callback_set(p, gui_pre_bake_func, p_gen);

    /* element: debug info label chunk receipt */
    p = &hhc_ui_element[UI_ELEMENT_DEBUG_INFO_CHUNK_RECEIPT_LABEL];
    p_gen = &hhc_ui_element_gen[UI_ELEMENT_DEBUG_INFO_CHUNK_RECEIPT_LABEL];
    fsl_ui_element_init(p, FSL_UI_ELEMENT_TYPE_LABEL);
    fsl_ui_element_position_set(p, 0, 0, 0, 0, -SET_MARGIN, -SET_MARGIN);
    fsl_ui_element_alignment_set(p, 1.0f, 1.0f);
    fsl_ui_element_justification_set(p, 1.0f, 1.0f);
    fsl_ui_element_tint_hex_set(p, COLOR_TEXT_ECONOMIC);
    fsl_ui_element_text_font_set(p, hhc_font_buf[FONT_MONO_BOLD]);
    fsl_ui_element_text_font_size_set(p, 0, FONT_SIZE_DEBUG_INFO);
    fsl_ui_element_bake_notify_callback_set(p, gui_bake_notify_func, p_gen, FALSE);
    fsl_ui_element_pre_bake_callback_set(p, gui_pre_bake_func, p_gen);

    /* element: debug info label build info */
    fsl_engine_string_get(engine_version, FSL_ENGINE_STR_INDEX_VERSION);
    p = &hhc_ui_element[UI_ELEMENT_DEBUG_INFO_BUILD_INFO_LABEL];
    p_gen = &hhc_ui_element_gen[UI_ELEMENT_DEBUG_INFO_BUILD_INFO_LABEL];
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
                glGetString(GL_RENDERER)), &text_label_len);

    FSL_ASSERT(text_label_len < FSL_UI_LABEL_TEXT_CAP);

    fsl_ui_element_bake_notify_callback_set(p, gui_bake_notify_func, p_gen, FALSE);
    fsl_ui_element_pre_bake_callback_set(p, gui_pre_bake_func, p_gen);

    gui_menus_init();
    gui_graphs_init();

    *GAME_ERR = FSL_ERR_SUCCESS;
    return *GAME_ERR;

cleanup:

    gui_free();
    return *GAME_ERR;
}

void gui_update(v2i32 render_size)
{
    fsl_ui_element_position_set(&hhc_ui_element[UI_ELEMENT_HOTBAR_SELECTED],
            0, 0, 0, 0, settings.hotbar_slot_selected * 17 - 1, -1);

    gui_menu_open_request_respond();
}

void gui_bake(void)
{
    gui_graphs_bake();
}

void gui_free(void)
{
    fsl_mesh_free(&ui_item_data_internal.mesh_unit_cube);
    fsl_shader_program_free(&ui_item_data_internal.shader);
    fsl_mem_unmap((void*)&hhc_ui_element, UI_ELEMENT_COUNT * sizeof(fsl_ui_element),
                "gui_free().hhc_ui_element");
    fsl_mem_unmap((void*)&hhc_ui_element_gen, UI_ELEMENT_COUNT * sizeof(u64),
            "gui_free().hhc_ui_element_gen");
}

void gui_start_ui_items(v2i32 render_size)
{
    glUseProgram(ui_item_data_internal.shader.asset.id);

    ui_item_data_internal.camera.ratio = (f32)render_size.x / render_size.y;
    fsl_camera_movement_update(&ui_item_data_internal.camera,
            -ui_item_data_internal.camera_distance, 0.0, 0.0,
            0.0, 0.0, 0.0);
}

void gui_draw_ui_item(u32 item_id, f32 pos_x, f32 pos_y, v2i32 render_size)
{
    f32 pitch = UI_ITEM_PITCH;
    f32 yaw = UI_ITEM_YAW;
    f32 SPCH = 0.0f, CPCH = 0.0f, SYAW = 0.0f, CYAW = 0.0f;
    m4f32 transform = {0};
    m4f32 rotation_pitch = {0};
    m4f32 rotation_yaw = {0};
    m4f32 scale = {0};
    m4f32 offset = {0};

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
    offset.a41 = ((f32)(-render_size.x + UI_ITEM_SCALE * settings.gui_scale) / 2.0 + pos_x) * render->ndc_scale.x;
    offset.a42 = ((f32)(-render_size.y + UI_ITEM_SCALE * settings.gui_scale) / 2.0 + pos_y) * render->ndc_scale.y;
    offset.a44 = 1.0f;

    /* 3D space */
    transform = fsl_multiply_m4f32(rotation_yaw, rotation_pitch);
    transform = fsl_multiply_m4f32(transform, ui_item_data_internal.camera.projection.perspective);

    /* UI space */
    transform = fsl_multiply_m4f32(scale, transform);
    transform = fsl_multiply_m4f32(transform, offset);

    glBindBuffer(GL_ARRAY_BUFFER, ui_item_data_internal.mesh_unit_cube.transform_buf.id);
    glBufferData(GL_ARRAY_BUFFER, sizeof(m4f32), &transform, GL_DYNAMIC_DRAW);

    glBindBuffer(GL_ARRAY_BUFFER, ui_item_data_internal.item_id_buf.id);
    glBufferData(GL_ARRAY_BUFFER, sizeof(GLuint), &item_id, GL_DYNAMIC_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    glBindVertexArray(ui_item_data_internal.mesh_unit_cube.vao);
    glDrawElementsInstanced(GL_TRIANGLES, ui_item_data_internal.mesh_unit_cube.index_buf.len,
        GL_UNSIGNED_INT, NULL, 1);
}
