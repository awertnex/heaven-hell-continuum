/**
 *  Copyright 2026 Lily Awertnex
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

/**
 *  @file ui_element.h
 *
 *  @brief composing UI elements and baking transforms.
 */

#ifndef FSL_UI_ELEMENT_H
#define FSL_UI_ELEMENT_H

#include "../common/api.h"
#include "../common/types.h"

#include "../assets/asset_types.h"

#include "ui_event.h"
#include "ui_types.h"

/* ---- section: definitions ------------------------------------------------ */

#define FSL_UI_LABEL_TEXT_CAP 512

#define fsl_ui_element_init(element, type) \
    fsl_ui_element_init_func((element), (type))

#define fsl_ui_element_flags_add(element, flags) \
    fsl_ui_element_flags_set_func((element), (flags), TRUE)

#define fsl_ui_element_flags_remove(element, flags) \
    fsl_ui_element_flags_set_func((element), (flags), FALSE)

#define fsl_ui_element_texture_set(element, texture) \
    fsl_ui_element_texture_set_func((element), (texture))

#define fsl_ui_element_uv_set(element, pos_x, pos_y, size_x, size_y) \
    fsl_ui_element_uv_set_func((element), (pos_x), (pos_y), (size_x), (size_y))

#define fsl_ui_element_position_set(element, pos_x, pos_y, offset_x, offset_y, \
        offset_scaled_x, offset_scaled_y) \
        fsl_ui_element_position_set_func((element), (pos_x), (pos_y), \
                (offset_x), (offset_y), (offset_scaled_x), (offset_scaled_y))

#define fsl_ui_element_size_set(element, size_x, size_y, size_scaled_x, size_scaled_y) \
    fsl_ui_element_size_set_func((element), (size_x), (size_y), \
            (size_scaled_x), (size_scaled_y))

#define fsl_ui_element_scale_set(element, scale_x, scale_y) \
    fsl_ui_element_scale_set_func((element), (scale_x), (scale_y))

#define fsl_ui_element_alignment_set(element, align_x, align_y) \
    fsl_ui_element_alignment_set_func((element), (align_x), (align_y))

#define fsl_ui_element_justification_set(element, justify_x, justify_y) \
    fsl_ui_element_justification_set_func((element), (justify_x), (justify_y))

#define fsl_ui_element_corner_size_set(element, slice_size) \
    fsl_ui_element_corner_size_set_func((element), (slice_size))

#define fsl_ui_element_tint_hex_set(element, tint) \
    fsl_ui_element_tint_set_func((element), \
            (f32)(((tint) >> 0x18) & 0xff) / 0xff, \
            (f32)(((tint) >> 0x10) & 0xff) / 0xff, \
            (f32)(((tint) >> 0x08) & 0xff) / 0xff, \
            (f32)(((tint) >> 0x00) & 0xff) / 0xff)

#define fsl_ui_element_tint_rgba_set(element, tint_r, tint_g, tint_b, tint_a) \
    fsl_ui_element_tint_set_func((element), (tint_r), (tint_g), (tint_b), (tint_a))

#define fsl_ui_element_text_font_set(element, font) \
    fsl_ui_element_text_font_set_func((element), (font))

#define fsl_ui_element_text_font_size_set(element, size, size_scaled) \
    fsl_ui_element_text_font_size_set_func((element), (size), (size_scaled))

#define fsl_ui_element_text_shadow_set(element, use_shadow, \
        distance_x, distance_y, distance_scaled_x, distance_scaled_y) \
        fsl_ui_element_text_shadow_set_func((element), (use_shadow), \
                (distance_x), (distance_y), (distance_scaled_x), (distance_scaled_y))

#define fsl_ui_element_text_shadow_tint_hex_set(element, tint) \
    fsl_ui_element_text_shadow_tint_set_func((element), \
            (f32)(((tint) >> 0x18) & 0xff) / 0xff, \
            (f32)(((tint) >> 0x10) & 0xff) / 0xff, \
            (f32)(((tint) >> 0x08) & 0xff) / 0xff, \
            (f32)(((tint) >> 0x00) & 0xff) / 0xff)

#define fsl_ui_element_text_shadow_tint_rgba_set(element, tint_r, tint_g, tint_b, tint_a) \
    fsl_ui_element_text_shadow_tint_set_func((element), (tint_r), (tint_g), (tint_b), (tint_a))

#define fsl_ui_element_text_string_set(element, string, len) \
    fsl_ui_element_text_string_set_func((element), (string), (len))

#define fsl_ui_element_graph_init(element, buf_len, refresh_rate) \
    fsl_ui_element_graph_init_func((element), (buf_len), (refresh_rate))

#define fsl_ui_element_graph_refresh_rate_set(element, refresh_rate) \
    fsl_ui_element_graph_refresh_rate_set_func((element), (refresh_rate))

#define fsl_ui_element_graph_range_set(element, min, max) \
    fsl_ui_element_graph_range_set_func((element), (min), (max))

#define fsl_ui_element_graph_thickness_set(element, thickness) \
    fsl_ui_element_graph_thickness_set_func((element), (thickness))

#define fsl_ui_element_graph_push(element, value) \
    fsl_ui_element_graph_push_func((element), (value))

#define fsl_ui_element_graph_reset(element) \
    fsl_ui_element_graph_reset_func((element))

#define fsl_ui_element_event_callback_set(element, event_type, func, data) \
    fsl_ui_element_event_callback_set_func((element), (event_type), func, (void*)(data))

#define fsl_ui_element_bake_notify_callback_set(element, func, data, override) \
    fsl_ui_element_bake_notify_callback_set_func((element), func, (void*)(data), (override))

#define fsl_ui_element_pre_bake_callback_set(element, func, data) \
    fsl_ui_element_bake_callback_set_func((element), func, (void*)(data), FALSE)

#define fsl_ui_element_post_bake_callback_set(element, func, data) \
    fsl_ui_element_bake_callback_set_func((element), func, (void*)(data), TRUE)

#define fsl_ui_element_draw_callback_set(element, func, data) \
    fsl_ui_element_draw_callback_set_func((element), func, (void*)(data))

#define fsl_ui_element_attach(parent, child) \
    fsl_ui_element_attach_func((parent), (child))

#define fsl_ui_element_detach(child) \
    fsl_ui_element_detach_func((child))

#define fsl_ui_element_bake(element) \
    fsl_ui_element_bake_func((element))

#define fsl_ui_element_draw(element) \
    fsl_ui_element_draw_func((element))

typedef struct fsl_ui_element_head              fsl_ui_element_head;
typedef struct fsl_ui_element_container         fsl_ui_element_container;
typedef struct fsl_ui_element_rectangle         fsl_ui_element_rectangle;
typedef struct fsl_ui_element_sprite            fsl_ui_element_sprite;
typedef struct fsl_ui_element_panel             fsl_ui_element_panel;
typedef struct fsl_ui_element_button            fsl_ui_element_button;
typedef struct fsl_ui_element_label             fsl_ui_element_label;
typedef struct fsl_ui_element_graph             fsl_ui_element_graph;
typedef struct fsl_ui_element_custom            fsl_ui_element_custom;

typedef u32 fsl_ui_element_flags;
enum fsl_ui_element_flag
{
    /**
     *  @brief disable UI element drawing, its event listening and its
     *  conditional baking, you can still change parameters and bake explicitly.
     */
    FSL_FLAG_UI_INACTIVE =          1 << 0,

    /**
     *  @brief expands UI element to fill its parent's area and ignores X
     *  alignment and justification.
     */
    FSL_FLAG_UI_EXPAND_X =          1 << 1,

    /**
     *  @brief expands UI element to fill its parent's area and ignores Y
     *  alignment and justification.
     */
    FSL_FLAG_UI_EXPAND_Y =          1 << 2,

    FSL_FLAG_UI_GRAPH_NORMALIZE =   1 << 3,
    FSL_FLAG_UI_GRAPH_CLIP =        1 << 4
}; /* fsl_ui_element_flag */

/**
 *  @brief UI element types.
 *
 *  requirements for adding element types:
 *      - element type enum entry.
 *      - element struct definition.
 *      - element struct typedef.
 *      - ui.c: add bake function entry in bake callback table.
 *      - ui.c: add draw function entry in draw callback table.
 *      - ui_element.c: write struct size in internal array.
 *      - ui_element.c: write debug name in internal array.
 *      - ui_element.c: add capabilities in internal array.
 *      - ui_element.c: add special handling to setter functions that need it.
 */
typedef enum fsl_ui_element_type
{
    FSL_UI_ELEMENT_TYPE_NONE,
    FSL_UI_ELEMENT_TYPE_CONTAINER,
    FSL_UI_ELEMENT_TYPE_RECTANGLE,
    FSL_UI_ELEMENT_TYPE_SPRITE,
    FSL_UI_ELEMENT_TYPE_PANEL,
    FSL_UI_ELEMENT_TYPE_BUTTON,
    FSL_UI_ELEMENT_TYPE_LABEL,
    FSL_UI_ELEMENT_TYPE_GRAPH,
    FSL_UI_ELEMENT_TYPE_CUSTOM, /* custom drawables (e.g., debug visuals) */
    FSL_UI_ELEMENT_TYPE_COUNT
} fsl_ui_element_type;

/**
 *  @brief UI element header, identifying information.
 */
struct fsl_ui_element_head
{
    u64 id; /* unique ID (incremental ID by init order) */
    u64 gid; /* group ID (incremental ID by element type) */
    fsl_ui_element_type type;
    fsl_ui_element_flags flag; /* enum @ref fsl_ui_element_flag */

    /**
     *  @brief generational indices.
     */
    struct /* gen */
    {
        /**
         *  @brief incremented when one of an element's transform parameters
         *  change via a setter function.
         */
        u16 transform;

        /**
         *  @brief used to match an element's `gen.transform` when baking and
         *  before drawing.
         */
        u16 transform_delta;

        /**
         *  @brief used to match an element's parent's `gen.attach`.
         */
        u16 self;

        /**
         *  @brief matched by an element's children's `gen.self` if any are
         *  attached.
         */
        u16 attach;

    } gen;

}; /* fsl_ui_element_head */

/**
 *  @brief base UI element.
 */
struct fsl_ui_element
{
    fsl_ui_element_head head; /* element identifier */

    /**
     *  @brief element capabilities. (e.g., expand-X, expand-Y)
     *
     *  @remark assigned internally.
     */
    u32 capabilities;

    fsl_ui_transform transform;

    fsl_ui_element *parent;
    fsl_array children;

    fsl_ui_event event;
    fsl_ui_event_callback event_func[FSL_UI_EVENT_TYPE_COUNT];
    fsl_ui_bake_notify_callback bake_notify_func;
    fsl_ui_bake_callback pre_bake_func; /* function invoked before default baking */
    fsl_ui_bake_callback post_bake_func; /* function invoked after default baking */

    fsl_mem_handle body; /* element body, if allocated */
}; /* fsl_ui_element */

struct fsl_ui_element_container
{
    fsl_ui_quad_1_slice quad;
}; /* fsl_ui_element_container */

struct fsl_ui_element_rectangle
{
    fsl_ui_quad_1_slice quad;
    v4f32 tint;
}; /* fsl_ui_element_rectangle */

struct fsl_ui_element_sprite
{
    fsl_ui_quad_1_slice quad;
    fsl_texture *texture;
    v4f32 tint;
}; /* fsl_ui_element_sprite */

struct fsl_ui_element_panel
{
    fsl_ui_quad_9_slice quad;
    fsl_texture *texture;
    v4f32 tint;
}; /* fsl_ui_element_panel */

struct fsl_ui_element_button
{
    fsl_ui_quad_9_slice quad;
    fsl_texture *texture;
    v4f32 tint;
}; /* fsl_ui_element_button */

struct fsl_ui_element_label
{
    fsl_ui_quad_1_slice quad;
    v4f32 tint;

    fsl_glyph_baked glyph[FSL_GLYPH_MAX];
    fsl_glyph_render_data buf[FSL_UI_LABEL_TEXT_CAP];
    str text[FSL_UI_LABEL_TEXT_CAP];
    fsl_font *font;
    i32 font_size; /* size on screen, in pixels */

    /**
     *  @brief size on screen, in pixels. (scales with a `transform.scale`)
     */
    i32 font_size_scaled;

    v2f32 font_size_baked; /* baked size on screen, in pixels */
    v2i32 label_size; /* size of entire label on screen, in pixels */
    GLuint vao;
    GLuint vbo;
    b8 vao_initialized;

    struct /* shadow */
    {
        b8 use;
        v2i32 distance; /* distance from text, in pixels */

        /**
         *  @brief distance from text, in pixels. (scales with a `transform.scale`)
         */
        v2i32 distance_scaled;

        v2f32 distance_baked; /* baked distance from text, in normalized coordinates */
        v4f32 tint;
    } shadow;

}; /* fsl_ui_element_label */

struct fsl_ui_element_graph
{
    fsl_ui_quad_1_slice quad;
    v4f32 tint;
    f32 thickness;

    /**
     *  @remark size allocated internally is double `len` so it's easier to
     *  upload a contiguous block to the GPU.
     */
    struct /* buf */
    {
        fsl_mem_handle data; /* allocated internally */
        fsl_mem_handle data_baked; /* allocated internally */
        fsl_len len;
        u64 window; /* how many members are pushed, capped by `len` */
        u64 cursor; /* current read position */
    } buf;

    u64 refresh_interval; /* in nanoseconds */
    u64 refresh_last;
    f32 min; /* lowest value recorded in current graph window */
    f32 max; /* highest value recorded in current graph window */
    f32 min_preferred; /* lowest value set by user for graph window */
    f32 max_preferred; /* highest value set by user for graph window */

    GLuint vao;
    GLuint vbo;
    b8 vao_initialized;
}; /* fsl_ui_element_graph */

struct fsl_ui_element_custom
{
    fsl_ui_quad_1_slice quad;
    fsl_ui_draw_callback draw_func;
}; /* fsl_ui_element_custom */

/* ---- section: signatures ------------------------------------------------- */

/**
 *  @brief initialize a UI element and allocate body.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @return non-zero on failure and @ref fsl_err is set accordingly.
 */
FSLAPI u32 fsl_ui_element_init_func(fsl_ui_element *element, fsl_ui_element_type type);

/**
 *  @brief set element's flags specific to how it should appear in a UI layout.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param flags enum @ref fsl_ui_element_flag
 *  @param add TRUE to add flags, FALSE to remove flags.
 *
 *  @return non-zero on failure and @ref fsl_err is set accordingly.
 */
FSLAPI u32 fsl_ui_element_flags_set_func(fsl_ui_element *element,
        fsl_ui_element_flags flags, b8 add);

/**
 *  @brief set texture for `element`.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @return non-zero on failure and @ref fsl_err is set accordingly.
 */
FSLAPI u32 fsl_ui_element_texture_set_func(fsl_ui_element *element, fsl_texture *texture);

/**
 *  @brief set UV coordinates of `element` in its texture.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param pos_x horizontal position in texture, in pixels.
 *  @param pos_y vertical position in texture, in pixels.
 *  @param size_x width in texture, in pixels.
 *  @param size_y height in texture, in pixels.
 *
 *  @return non-zero on failure and @ref fsl_err is set accordingly.
 */
FSLAPI u32 fsl_ui_element_uv_set_func(fsl_ui_element *element,
        i32 pos_x, i32 pos_y, i32 size_x, i32 size_y);

/**
 *  @brief set position of `element` on screen.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param pos_x horizontal position on screen, in pixels.
 *  @param pos_y vertical position on screen, in pixels.
 *  @param offset_x horizontal offset from position, in pixels.
 *  @param offset_y vertical offset from position, in pixels.
 *
 *  @param offset_scaled_x horizontal offset from position, in pixels. (scales
 *  with `element->transform.scale`)
 *
 *  @param offset_scaled_y vertical offset from position, in pixels. (scales
 *  with `element->transform.scale`)
 *
 *  @return non-zero on failure and @ref fsl_err is set accordingly.
 */
FSLAPI u32 fsl_ui_element_position_set_func(fsl_ui_element *element,
        i32 pos_x, i32 pos_y, i32 offset_x, i32 offset_y,
        i32 offset_scaled_x, i32 offset_scaled_y);

/**
 *  @brief set size of `element` on screen.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param size_x width on screen, in pixels.
 *  @param size_y height on screen, in pixels.
 *
 *  @param size_scaled_x width on screen, in pixels. (scales with
 *  `element->transform.scale`)
 *
 *  @param size_scaled_y height on screen, in pixels. (scales with
 *  `element->transform.scale`)
 *
 *  @return non-zero on failure and @ref fsl_err is set accordingly.
 */
FSLAPI u32 fsl_ui_element_size_set_func(fsl_ui_element *element,
        i32 size_x, i32 size_y, i32 size_scaled_x, i32 size_scaled_y);

/**
 *  @brief set scaling of `element` for its 'scaled' parameters.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param scale_x horizontal gui scaling, for 'scaled' parameters.
 *  @param scale_y vertical gui scaling, for 'scaled' parameters.
 *
 *  @return non-zero on failure and @ref fsl_err is set accordingly.
 */
FSLAPI u32 fsl_ui_element_scale_set_func(fsl_ui_element *element,
        f32 scale_x, f32 scale_y);

/**
 *  @brief set alignment of `element`.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param align_x horizontal alignment in respect to element's position and
 *  size.
 *
 *  @param align_y vertical alignment in respect to element's position and size.
 *
 *  format:
 *      <= -1: left-side/top is at position.
 *      == 0: center is at position.
 *      >= 1: right-side/bottom is at position.
 *
 *  @remark going out of [-1, 1] range is also allowed and will be processed
 *  accordingly.
 *
 *  @return non-zero on failure and @ref fsl_err is set accordingly.
 */
FSLAPI u32 fsl_ui_element_alignment_set_func(fsl_ui_element *element,
        f32 align_x, f32 align_y);

/**
 *  @brief set justification of `element` within its parent.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param justify_x horizontal alignment in respect to parent's position and size.
 *  @param justify_y vertical alignment in respect to parent's position and size.
 *
 *  format:
 *      <= -1: position is at parent's left-side/top.
 *      == 0: position is at parent's center.
 *      >= 1: position is at parent's right-side/bottom.
 *
 *  @remark going out of [-1, 1] range is also allowed and will be processed
 *  accordingly.
 *
 *  @return non-zero on failure and @ref fsl_err is set accordingly.
 */
FSLAPI u32 fsl_ui_element_justification_set_func(fsl_ui_element *element,
        f32 justify_x, f32 justify_y);

/**
 *  @brief set 9-slice corner slice diameter for `element`.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param slice_size corner slice diameter, middle slices will consume the rest
 *  of the area.
 *
 *  @return non-zero on failure and @ref fsl_err is set accordingly.
 */
FSLAPI u32 fsl_ui_element_corner_size_set_func(fsl_ui_element *element, i32 slice_size);

/**
 *  @brief set tint/color for `element`, in RGBA format.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @remark color range [0.0f, 1.0f], not clamped.
 *
 *  @return non-zero on failure and @ref fsl_err is set accordingly.
 */
FSLAPI u32 fsl_ui_element_tint_set_func(fsl_ui_element *element,
        f32 tint_r, f32 tint_g, f32 tint_b, f32 tint_a);

/**
 *  @brief set font to use while drawing a text-based element.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @return non-zero on failure and @ref fsl_err is set accordingly.
 */
FSLAPI u32 fsl_ui_element_text_font_set_func(fsl_ui_element* element, fsl_font *font);

/**
 *  @brief set font size for a text-based element.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @return non-zero on failure and @ref fsl_err is set accordingly.
 */
FSLAPI u32 fsl_ui_element_text_font_size_set_func(fsl_ui_element* element, i32 size,
        i32 size_scaled);

/**
 *  @brief enable/disable text-based element drop shadows and set shadow
 *  distance.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @return non-zero on failure and @ref fsl_err is set accordingly.
 */
FSLAPI u32 fsl_ui_element_text_shadow_set_func(fsl_ui_element* element, b8 use_shadow,
        i32 distance_x, i32 distance_y, i32 distance_scaled_x, i32 distance_scaled_y);

/**
 *  @brief set drop shadow color for a text-based element.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @return non-zero on failure and @ref fsl_err is set accordingly.
 */
FSLAPI u32 fsl_ui_element_text_shadow_tint_set_func(fsl_ui_element* element,
        f32 tint_r, f32 tint_g, f32 tint_b, f32 tint_a);

/**
 *  @brief set text for a text-based element.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param len destination to write text length to. (optional)
 *
 *  @remark currently only supports latin-1 character set.
 *
 *  @return length written.
 *
 *  @return non-zero on failure and @ref fsl_err is set accordingly.
 */
FSLAPI u32 fsl_ui_element_text_string_set_func(fsl_ui_element* element,
        const str *string, i32 *len);

/**
 *  @brief initialize a 32-bit float graph buffer for a graph-based element.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param buf_len number of members in allocated buffer.
 *  @param type type of data stored in buffer.
 *  @param refresh_rate bake rate of buffer, in FPS format.
 *
 *  @return non-zero on failure and @ref fsl_err is set accordingly.
 */
FSLAPI u32 fsl_ui_element_graph_init_func(fsl_ui_element *element,
        fsl_len buf_len, f64 refresh_rate);

/**
 *  @brief set bake rate for a graph-based element.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param refresh_rate bake rate of buffer, in FPS format.
 *
 *  @return non-zero on failure and @ref fsl_err is set accordingly.
 */
FSLAPI u32 fsl_ui_element_graph_refresh_rate_set_func(fsl_ui_element *element,
        f64 refresh_rate);

/**
 *  @brief set preferred vertical range of values to map onto graph area for a
 *  graph-based element.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @remark if flag @ref FSL_FLAG_UI_GRAPH_NORMALIZE is set, this range is
 *  ignored and the entire graph will be mapped onto graph area, this flag also
 *  overrides flag @ref FSL_FLAG_UI_GRAPH_CLIP (which clips data to this range).
 *
 *  @return non-zero on failure and @ref fsl_err is set accordingly.
 */
FSLAPI u32 fsl_ui_element_graph_range_set_func(fsl_ui_element *element, f32 min, f32 max);

/**
 *  @brief set line thickness for a graph-based element.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @return non-zero on failure and @ref fsl_err is set accordingly.
 */
FSLAPI u32 fsl_ui_element_graph_thickness_set_func(fsl_ui_element *element, f32 thickness);

/**
 *  @brief push a value onto a graph buffer for a graph-based element.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @return non-zero on failure and @ref fsl_err is set accordingly.
 */
FSLAPI u32 fsl_ui_element_graph_push_func(fsl_ui_element *element, f32 value);

/**
 *  @brief reset a graph's window and cursor for a graph-based element.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @return non-zero on failure and @ref fsl_err is set accordingly.
 */
FSLAPI u32 fsl_ui_element_graph_reset_func(fsl_ui_element *element);

/**
 *  @brief set an event action callback for `element`. (e.g., button press,
 *  button hover)
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param element element to enable action callback for.
 *  @param event_type type of event that will trigger `func`.
 *  @param func function to call on `event_type` trigger.
 *  @param data data to pass in to `func` on `event_type` trigger.
 *
 *  @return non-zero on failure and @ref fsl_err is set accordingly.
 */
FSLAPI u32 fsl_ui_element_event_callback_set_func(fsl_ui_element *element,
        fsl_ui_event_type event_type, fsl_ui_event_func func, void *data);

/**
 *  @brief set a bake-notify callback for `element`.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param element element to enable bake-notify callback for.
 *  @param func function to call inside @ref fsl_ui_element_draw().
 *  @param data data to pass in to `func` on invocation.
 *  @param override replace default bake notification function for the element.
 *
 *  @return non-zero on failure and @ref fsl_err is set accordingly.
 */
FSLAPI u32 fsl_ui_element_bake_notify_callback_set_func(fsl_ui_element *element,
        fsl_ui_bake_notify_func func, void *data, b8 override);

/**
 *  @brief set a bake callback for `element`.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param element element to enable bake callback for.
 *  @param func function to call inside @ref fsl_ui_element_bake().
 *  @param data data to pass in to `func` on invocation.
 *
 *  @param is_post invoke `func` before or after default bake function for the
 *  element.
 *
 *  @return non-zero on failure and @ref fsl_err is set accordingly.
 */
FSLAPI u32 fsl_ui_element_bake_callback_set_func(fsl_ui_element *element,
        fsl_ui_bake_func func, void *data, b8 is_post);

/**
 *  @brief set a draw callback for `element`.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param element element to enable draw callback for.
 *  @param func function to call inside @ref fsl_ui_element_draw().
 *  @param data data to pass in to `func` on invocation.
 *
 *  @return non-zero on failure and @ref fsl_err is set accordingly.
 */
FSLAPI u32 fsl_ui_element_draw_callback_set_func(fsl_ui_element *element,
        fsl_ui_draw_func func, void *data);

/**
 *  @brief attach a UI element to another (e.g., button in a menu).
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  `child` will draw using `parent` baked transform + its own baked transform.
 *
 *  @param parent element to attach to.
 *  @param child element to attach.
 *
 *  @return non-zero on failure and @ref fsl_err is set accordingly.
 */
FSLAPI u32 fsl_ui_element_attach_func(fsl_ui_element *parent, fsl_ui_element *child);

/**
 *  @brief detach a UI element from its parent (e.g., button in a menu).
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param child element to detach from their parent.
 *
 *  @return non-zero on failure and @ref fsl_err is set accordingly.
 */
FSLAPI u32 fsl_ui_element_detach_func(fsl_ui_element *child);

/**
 *  @brief bake/refresh a UI element's parameters to prepare for rendering.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @remark called automatically from @ref ui_element_draw() if transform dirty.
 *
 *  @return non-zero on failure and @ref fsl_err is set accordingly.
 */
FSLAPI u32 fsl_ui_element_bake_func(fsl_ui_element *element);

/**
 *  @brief draw a UI element on screen.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @remark function @ref fsl_ui_element_bake() must be called to
 *  prepare/refresh parameters for rendering.
 *
 *  @return non-zero on failure and @ref fsl_err is set accordingly.
 */
FSLAPI u32 fsl_ui_element_draw_func(fsl_ui_element *element);

#endif /* FSL_UI_ELEMENT_H */
