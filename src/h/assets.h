#ifndef HHC_ASSETS_H
#define HHC_ASSETS_H

#include "deps/fossil/common/types.h"

#include "deps/fossil/assets/asset_types.h"
#include "deps/fossil/assets/mesh/mesh.h"
#include "deps/fossil/memory/memory_types.h"
#include "deps/fossil/physics/physics_types.h"
#include "deps/fossil/shaders/shader_types.h"

#include "common.h"

/* ---- section: definitions ------------------------------------------------ */

#define BLOCK_FACES_MAX		6
#define FRICTION_BLOCK_SLIPPERY	0.02
#define FRICTION_BLOCK_WET	0.1
#define FRICTION_BLOCK_HARD	0.6

#define ASSET_STACK_DEFAULT	64
#define ASSET_STACK_TOOL	1

#define ASSET_HEALTH_DIRT	5.0
#define ASSET_HEALTH_WOOD	30.0

struct g_buffer {
	struct fsl_asset_head head;
	GLuint fbo;
	GLuint color_buf_pos;
	GLuint color_buf_normal;
	GLuint color_buf_albedo_specular;
	GLuint rbo;
}; /* g_buffer */

enum block_id {
	BLOCK_NONE,
	BLOCK_GRASS,
	BLOCK_DIRT,
	BLOCK_DIRTUP,
	BLOCK_STONE,
	BLOCK_SAND,
	BLOCK_GLASS,
	BLOCK_WOOD_BIRCH_LOG,
	BLOCK_WOOD_BIRCH_PLANKS,
	BLOCK_WOOD_CHERRY_LOG,
	BLOCK_WOOD_CHERRY_PLANKS,
	BLOCK_WOOD_OAK_LOG,
	BLOCK_WOOD_OAK_PLANKS,
	BLOCK_BLOOD,
	BLOCK_COUNT
}; /* block_id */

enum block_state {
	BLOCK_STATE_NONE,
	BLOCK_STATE_SOLID,
	BLOCK_STATE_COUNT
}; /* block_state */

struct block {
	struct fsl_asset_head head;
	u32 texture_index[BLOCK_FACES_MAX]; /* px, nx, py, ny, pz, nz */
	struct fsl_physics_material physics_material;
	enum block_state state;
	f64 health;
	u32 stack_max;
}; /* block */

/* ---- section: declarations ----------------------------------------------- */

/**
 *  @brief global memory arena, manages all asset data for the game.
 *
 *  @internal
 *
 *  initialized once in @ref assets_init().
 */
extern struct fsl_mem_arena memory_arena_assets_internal;

extern struct fsl_fbo *hhc_fbo_buf;
extern struct fsl_texture *hhc_texture_buf;
extern struct fsl_mesh *hhc_mesh_buf;
extern struct fsl_shader_program *hhc_shader_buf;
extern struct fsl_font *hhc_font_buf[FONT_COUNT];
extern struct block *hhc_block_buf;
extern struct g_buffer g_buf;

/* ---- section: signatures ------------------------------------------------- */

/**
 *  @return non-zero on failure and @ref *GAME_ERR is set accordingly.
 */
u32 assets_init(void);

void assets_free(void);

/**
 *  @brief initialize a rendering G-buffer.
 *
 *  @return non-zero on failure and @ref *GAME_ERR is set accordingly.
 */
u32 g_buffer_init(struct g_buffer *buf, i32 size_x, i32 size_y);

void g_buffer_free(struct g_buffer *buf);

/**
 *  @brief print an array of random vec3 values in range [-1, 1] in GLSL syntax
 *  to stdout.
 *
 *  @param count number of kernel samples to generate, 0 for default count.
 */
void ssao_kernel_samples_generate(u32 count);

/**
 *  @param index index into @ref block_textures.
 *
 *  @return non-zero on failure and @ref *GAME_ERR is set accordingly.
 */
u32 block_texture_init(u32 index,
	const fsl_name *name, const fsl_name_id *name_id, const fsl_file *file);

/**
 *  @return non-zero on failure and @ref *GAME_ERR is set accordingly.
 */
u32 block_init(enum block_id block_id, const fsl_name *name, const fsl_name_id *name_id,
	enum block_state state, const u32 *texture_index,
	f64 friction, f64 bounciness, f64 health, u32 stack_max);

void blocks_init(void);

#endif /* HHC_ASSETS_H */
