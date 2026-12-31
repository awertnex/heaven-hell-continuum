#version 430 core

#include "voxel_common.glsl.h"

layout (location = 0) in vec3 a_pos;
layout (location = 1) in vec3 a_normal;
layout (location = 2) in vec2 a_uv;
layout (location = 3) in mat4 a_transform;
layout (location = 7) in uint a_data;

layout(std430, binding = 0) readonly buffer ssbo_texture_indices
{
    uint texture_index_buf[];
};

uniform mat4 mat_perspective;
out vec4 pos;
out vec2 uv;
out vec3 normal;
out flat uint texture_id;

void main()
{
    uint block_id = a_data & MASK_BLOCK_ID;

    pos = vec4(a_pos, 1.0);
    uv = a_uv;
    normal = a_normal;
    texture_id = texture_index_buf[block_id * BLOCK_FACES_MAX];

    gl_Position = a_transform * pos;
}
