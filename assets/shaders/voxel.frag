#version 430 core

#include "color_common.glsl.h"
#include "voxel_common.glsl.h"
#include "voxel_common.frag"

out vec4 color;

void main()
{
	color = voxel_color();
}
