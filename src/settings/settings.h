#ifndef HHC_SETTINGS_H
#define HHC_SETTINGS_H

#include "deps/fossil/common/limits.h"
#include "deps/fossil/common/types.h"

struct setting_handle_header {
	u32 id; /* setting unique ID */
	u64 gen; /* generational index */
}; /* setting_handle_header */

struct setting_handle {
	struct setting_handle_header header;
	char name[FSL_ID_CAP];

	struct /* flag */ {
		b8 initialized;	/* ID and data given */
		b8 dirty;	/* setting has changed */
		b8 applied;	/* change request confirmed */
	} flag;

	void *data;		/* address of setting value */
}; /* setting_handle */

struct settings {

	struct /* gen */ {
		u64 render_distance;
		u64 gui_scale;
		u64 shader_compilation;
	} gen;

	/* ---- internal ---------------------------------------------------- */

	b8 vsync;
	u32 fps;
	f64 time_delta; /* processed delta time (zero when game is paused) */
	f32 lerp_speed;
	u32 chunk_buf_radius;
	u32 chunk_buf_diameter;
	u32 chunk_buf_layer;
	u32 chunk_buf_volume;
	u32 chunk_tab_center;

	f64 reach_distance; /* player reach (arm length) */

	/* ---- controls ---------------------------------------------------- */

	f32 mouse_sensitivity;

	/* ---- video ------------------------------------------------------- */

	f32 gui_scale;
	f32 font_size;
	u64 target_fps; /* in nanoseconds */

	/* ---- graphics ---------------------------------------------------- */

	f32 fov;
	u32 render_distance;
	b8 anti_aliasing;
	u32 ambient_occlusion_version;
	f32 line_width; /* width of line geometry. (e.g., bounding boxes) */
}; /* settings */

extern struct settings settings;

/**
 *  @return non-zero on failure and @ref *GAME_ERR is set accordingly.
 */
u32 settings_init(void);

/**
 *  @brief update delta time and other stuff.
 */
void settings_update(void);

void settings_mouse_sensitivity_set(u32 sensitivity);
void settings_gui_scale_set(u32 scale);
void settings_gui_scale_advance(void);
void settings_render_distance_set(u32 distance);
void settings_anti_aliasing_set(b8 anti_aliasing);

#endif /* HHC_SETTINGS_H */
