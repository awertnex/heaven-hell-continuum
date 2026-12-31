#version 430 core

#include "voxel_common.glsl.h"

layout (location = 0) in uint a_data;
layout (location = 1) in uint a_light;

layout(std430, binding = 0) readonly buffer ssbo_texture_indices {
    uint texture_index_buf[];
};

uniform mat4 mat_perspective;
out vec4 pos;
out vec2 uv;
out vec3 normal;
out flat uint texture_id;

const vec3 pos_buf[4] = vec3[](
	vec3(0.5, -0.5, -0.5),
	vec3(0.5, -0.5, 0.5),
	vec3(0.5, 0.5, 0.5),
	vec3(0.5, 0.5, -0.5)
);

vec3 pos_fixup = vec3(0.5, 0.5, 0.5);

const vec2 uv_buf[4] = vec2[](
	vec2(0.0, 1.0),
	vec2(0.0, 0.0),
	vec2(1.0, 0.0),
	vec2(1.0, 1.0)
);

vec3 normal_buf[BLOCK_FACES_MAX] = vec3[](
	vec3(1.0, 0.0, 0.0),
	vec3(-1.0, 0.0, 0.0),
	vec3(0.0, 1.0, 0.0),
	vec3(0.0, -1.0, 0.0),
	vec3(0.0, 0.0, 1.0),
	vec3(0.0, 0.0, -1.0)
);

const mat3 orientation_tab[BLOCK_FACES_MAX] = mat3[](
	mat3( /* px */
		1.0, 0.0, 0.0,
		0.0, 1.0, 0.0,
		0.0, 0.0, 1.0
	),
	mat3( /* nx */
		-1.0, 0.0, 0.0,
		0.0, -1.0, 0.0,
		0.0, 0.0, 1.0
	),
	mat3( /* py */
		0.0, 1.0, 0.0,
		-1.0, 0.0, 0.0,
		0.0, 0.0, 1.0
	),
	mat3( /* ny */
		0.0, -1.0, 0.0,
		1.0, 0.0, 0.0,
		0.0, 0.0, 1.0
	),
	mat3( /* pz */
		0.0, 0.0, 1.0,
		0.0, 1.0, 0.0,
		-1.0, 0.0, 0.0
	),
	mat3( /* nz */
		0.0, 0.0, -1.0,
		0.0, 1.0, 0.0,
		1.0, 0.0, 0.0
	)
);

void main()
{
	uint quad_id = (a_data >> SHIFT_QUAD_ID) & MASK_QUAD_ID;
	uint block_id = (a_data >> SHIFT_QUAD_TEXTURE_ID) & MASK_BLOCK_ID;
	vec3 pos_voxel = vec3(
		float((a_data >> SHIFT_QUAD_X) & MASK_QUAD_POS),
		float((a_data >> SHIFT_QUAD_Y) & MASK_QUAD_POS),
		float((a_data >> SHIFT_QUAD_Z) & MASK_QUAD_POS)
	);

	pos = vec4(pos_voxel + orientation_tab[quad_id] * pos_buf[gl_VertexID], 1.0);
	uv = uv_buf[gl_VertexID];
	normal = normal_buf[quad_id];
	texture_id = texture_index_buf[block_id * BLOCK_FACES_MAX + quad_id];

	gl_Position = mat_perspective * pos;
}
