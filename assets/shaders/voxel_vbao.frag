#version 430 core

#include "color_common.glsl.h"
#include "voxel_common.glsl.h"
#include "voxel_common.frag"

#define BAKED_AO_INTENSITY 0.23
#define BAKED_AO_SHARPNESS 4.0
#define BAKED_AO_SUNLIGHT_RESPONSE 0.4
#define BAKED_AO_SPOTLIGHT_RESPONSE 2.3

in float ao_weights[4];
out vec4 color;

float bimix(float weights[4], vec2 t)
{
	vec2 w = 1.0 - t;
	return
		weights[0] * w.x * w.y +
		weights[1] * t.x * w.y +
		weights[2] * w.x * t.y +
		weights[3] * t.x * t.y;
}

void main()
{
	shader_parameters_init();

	float baked_ao = mix(0.0, 1.0, bimix(ao_weights, uv));
	baked_ao = 1.0 - pow(baked_ao, BAKED_AO_SHARPNESS) * BAKED_AO_INTENSITY;

	/* make sun-light erase baked-ao */
	baked_ao +=
		(1.0 - baked_ao) *
		sun_direction *
		BAKED_AO_SUNLIGHT_RESPONSE;

	/* make flashlight erase baked-ao */
	baked_ao += clamp(
		(1.0 - baked_ao) *
		((color_flashlight.r + color_flashlight.g + color_flashlight.b) /
		 3.0 / flashlight.intensity) *
		BAKED_AO_SPOTLIGHT_RESPONSE,
		0.0, 1.0);

	color = voxel_color_compose(
		global_illumination +
		albedo.rgb *
		baked_ao *
		(color_block_light + color_flashlight)
	);
}
