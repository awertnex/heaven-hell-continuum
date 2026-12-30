#ifndef HHC_CHUNKING_INTERNAL_H
#define HHC_CHUNKING_INTERNAL_H

#include "deps/fossil/common/types.h"

#include "../terrain/terrain.h"

#include "chunk_work.h"
#include "chunking.h"

/* ---- section: definitions ------------------------------------------------ */

/**
 *  @brief count of temporary static buffers in a @ref chunk_work_func function.
 */
#define BLOCK_BUFFERS_MAX 2

/* ---- section: block flag ------------------------------------------------- */

/*  63 [00000000 00000000 00000000 00000000] 32;
 *  31 [00000000 00000000 00000000 00000001] 00; */
#define FLAG_BLOCK_FACE_PX	0x0000000000000001

/*  63 [00000000 00000000 00000000 00000000] 32;
 *  31 [00000000 00000000 00000000 00000010] 00; */
#define FLAG_BLOCK_FACE_NX	0x0000000000000002

/*  63 [00000000 00000000 00000000 00000000] 32;
 *  31 [00000000 00000000 00000000 00000100] 00; */
#define FLAG_BLOCK_FACE_PY	0x0000000000000004

/*  63 [00000000 00000000 00000000 00000000] 32;
 *  31 [00000000 00000000 00000000 00001000] 00; */
#define FLAG_BLOCK_FACE_NY	0x0000000000000008

/*  63 [00000000 00000000 00000000 00000000] 32;
 *  31 [00000000 00000000 00000000 00010000] 00; */
#define FLAG_BLOCK_FACE_PZ	0x0000000000000010

/*  63 [00000000 00000000 00000000 00000000] 32;
 *  31 [00000000 00000000 00000000 00100000] 00; */
#define FLAG_BLOCK_FACE_NZ	0x0000000000000020

/**
 *  @brief run-length encoding, for chunk serialization.
 *
 *  63 [00000000 00000000 00000000 00000000] 32;
 *  31 [00000000 00000000 10000000 00000000] 00; */
#define FLAG_BLOCK_RLE		0x0000000000008000

/* ---- section: block shift ------------------------------------------------ */

#define SHIFT_BLOCK_FACE_PX	0
#define SHIFT_BLOCK_FACE_NX	1
#define SHIFT_BLOCK_FACE_PY	2
#define SHIFT_BLOCK_FACE_NY	3
#define SHIFT_BLOCK_FACE_PZ	4
#define SHIFT_BLOCK_FACE_NZ	5
#define SHIFT_BLOCK_RLE		15

/* ---- section: chunk ------------------------------------------------------ */

struct buf_shift_context;

typedef void chunk_work_func(struct chunk *chunk, chunk_work_budget budget,
	struct chunk_receipt *receipt);

typedef u32 hhc_mirror_index_get_func(const i32 *pos, const u32 *size);

/**
 *  @brief a block and all six neighbors surrounding it.
 */
struct block_neighbors {
	u16 *b, *px, *nx, *py, *ny, *pz, *nz;
}; /* block_neighbors */

/**
 *  @brief a block and all 27 neighbors surrounding it.
 */
struct block_neighbors_full {
	u16 *b[3][3][3];
}; /* block_neighbors_full */

/**
 *  @brief a chunk and all six neighbors surrounding it.
 */
struct chunk_neighbors {
	struct chunk *ch, *px, *nx, *py, *ny, *pz, *nz;
}; /* chunk_neighbors */

/**
 *  @brief a chunk and all 27 neighbors surrounding it.
 */
struct chunk_neighbors_full {
	struct chunk *ch[3][3][3];
}; /* chunk_neighbors_full */

/**
 *  @brief chunk buffer, raw chunk data.
 */
struct chunk_buffer {
	struct fsl_mem_handle handle;
	struct chunk *p; /* cached pointer from `handle` */
	u32 cursor; /* position of first empty slot in `p` */
}; /* chunk_buffer */

/**
 *  @brief chunk-scheduler bucket for a unique distance away from
 *  @ref struct chunk_tab center index.
 */
struct chunk_bucket {
	u32 len;	/* bucket size */
	u32 pos;	/* start position */
	u32 end;	/* end position */

	u32 request;	/* number of requests received */
	u32 count;	/* number of requests considered */
	u32 push;	/* push position within bucket */
	u32 pop;	/* pop position within bucket */
}; /* chunk_bucket */

/**
 *  @brief schedule of chunks to be processed.
 */
struct chunk_scheduler {
	struct fsl_mem_handle handle_p;
	struct fsl_mem_handle handle_bucket;
	struct chunk **p;	/* cached pointer from `handle_p` */
	struct chunk_bucket *bucket; /* cached pointer from `handle_bucket` */
	u32 buckets_max;	/* total number of members in `bucket` */

	u64 count;		/* for debug: number of chunks scheduled */
	u32 priority;		/* for debug: index of current bucket being parsed */
	i64 requests;		/* for debug: number of requests recorded */
}; /* chunk_scheduler */

struct buf_shift_context {
	u32 size[3];
	i32 delta[3]; /* how many shifts should happen and in which direction */
	i32 diff[3]; /* counter delta for the current iteration */
	i32 incr[3];
	u32 axis;

	i32 advance; /* advance units of the current shifting axis */
	i32 advance_inv; /* advance units of the current shifting axis */
	i32 bound; /* ending bound of the current shifting axis */
	i32 bound_inv; /* starting bound of the current shifting axis */
	i32 start[3];
	i32 end[3];

	hhc_mirror_index_get_func *mirror_index_get_func;
}; /* buf_shift_context */

/* ---- section: declarations ----------------------------------------------- */

extern struct chunk_scheduler chunk_sched;

/* ---- section: signatures ------------------------------------------------- */

u32 chunk_draw_init_internal(void);
void chunk_draw_free_internal(void);

/**
 *  @brief allocate a new mesh for a chunk onto a @ref struct chunk_draw or
 *  update existing allocated mesh.
 */
void chunk_draw_push_internal(struct chunk *chunk, u32 *quad_buf, u8 *light_buf,
	u32 buf_len);

void chunk_draw_pop_internal(struct chunk *chunk);

/**
 *  @brief get radius of sphere squared as per internal conventions.
 */
u32 chunk_sphere_bound_get_internal(u32 radius);

struct chunk_neighbors chunk_neighbors_get_internal(struct chunk *chunk);
struct chunk_neighbors_full chunk_neighbors_full_get_internal(struct chunk *chunk);

/**
 *  @brief chunk idle state function, do absolutely nothing.
 */
chunk_work_func chunk_work_idle_func;

/**
 *  @brief load chunk from disk and generate if not found.
 */
chunk_work_func chunk_work_load_func;

/**
 *  @brief generate chunk blocks.
 */
chunk_work_func chunk_work_generate_func;

/**
 *  @brief actually generate chunk blocks, can be called in series.
 *
 *  automatically called from @ref chunk_work_generate_func().
 */
chunk_work_cost chunk_generate_internal(struct terrain_shaper_context *ctx,
	struct terrain_shaper *shaper, u32 shaper_index,
	struct chunk_neighbors_full *cnf,
	chunk_work_budget budget, struct chunk_receipt *receipt);

/**
 *  @brief make chunk mesh and upload to VRAM.
 */
chunk_work_func chunk_work_mesh_func;

/**
 *  @brief calculate chunk lighting and upload to VRAM.
 */
chunk_work_func chunk_work_light_func;

/**
 *  @brief calculate chunk ambient occlusion and upload to VRAM.
 */
chunk_work_func chunk_work_ao_func;

/**
 *  @brief finish chunk work and return to idle state.
 */
chunk_work_func chunk_work_finish_func;

#endif /* HHC_CHUNKING_INTERNAL_H */
