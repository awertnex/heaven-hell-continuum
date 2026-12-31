#version 430 core

#include "color_common.glsl.h"
#include "voxel_common.glsl.h"
#include "voxel_common.frag"

layout(location = 0) out vec4 g_pos;
layout(location = 1) out vec4 g_normal;
layout(location = 2) out vec4 g_albedo;

in vec4 pos_view;
in vec3 normal_view;

void main()
{
	shader_parameters_init();

	g_pos = pos_view;
	g_normal = vec4(normalize(normal_view), 1.0);
	g_albedo = voxel_color_compose(
		global_illumination +
		albedo.rgb *
		(color_block_light + color_flashlight)
	);
}
