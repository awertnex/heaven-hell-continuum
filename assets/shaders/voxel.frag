#version 430 core

#include "color_common.glsl.h"
#include "voxel_common.glsl.h"
#include "voxel_common.frag"

out vec4 color;

void main()
{
	shader_parameters_init();
	color = voxel_color_compose(
		global_illumination +
		albedo.rgb *
		(color_block_light + color_flashlight)
	);
}
