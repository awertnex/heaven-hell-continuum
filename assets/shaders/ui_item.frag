#version 430 core

#include "color_common.glsl.h"
#include "voxel_common.glsl.h"

#define GLOBAL_ILLUMINATION 0.7
#define SUN_INFLUENCE 8.7
#define COLOR_RICHNESS 0.3

#extension GL_ARB_bindless_texture: require

layout(std430, binding = 1) readonly buffer ssbo_textures {
	sampler2D texture_buf[];
};

uniform sampler2D texture_block;
in vec4 pos;
in vec2 uv;
in vec3 normal;
in flat uint texture_id;
out vec4 color;

/* color used in the first cube of the game */
vec3 base_color = vec3(0.89, 0.83, 0.81);
vec3 sun_rotation = vec3(-0.533, -0.370, 0.761);
float sun_direction = clamp(dot(normal, sun_rotation), 0.0, 1.0);

void main()
{
	vec4 albedo = texture(texture_buf[texture_id], uv);
	vec3 global_illumination = albedo.rgb * GLOBAL_ILLUMINATION;
	float sun_light = sun_direction * SUN_INFLUENCE;

	vec3 color_final =
		global_illumination +
		albedo.rgb *
		sun_light;

	color_final = reinhard_tone_mapping(color_final, WHITE_POINT);
	color_final = color_enrich(color_final, COLOR_RICHNESS);

	color = vec4(color_final * albedo.a, albedo.a);
}
