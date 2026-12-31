#version 430 core

#include "color_common.glsl.h"
#include "voxel_common.glsl.h"

#define GLOBAL_ILLUMINATION 0.6
#define BAKED_AO_INTENSITY 0.4
#define BAKED_AO_SHARPNESS 4.0
#define BAKED_AO_SUNLIGHT_RESPONSE 0.4
#define BAKED_AO_SPOTLIGHT_RESPONSE 2.3
#define SKY_INFLUENCE 1.5
#define SUN_INFLUENCE 1.7
#define MOON_INFLUENCE 0.6
#define FLASHLIGHT_DISTANCE 0.9
#define FLASHLIGHT_COLOR vec3(1.0, 0.8, 0.5)
#define FOG_SOFTNESS 1.0
#define COLOR_RICHNESS 0.2

#extension GL_ARB_bindless_texture: require

layout(location = 0) out vec4 g_pos;
layout(location = 1) out vec4 g_normal;
layout(location = 2) out vec4 g_albedo;

layout(std430, binding = 1) readonly buffer ssbo_textures {
	sampler2D texture_buf[];
};

struct hhc_spotlight {
	vec3 pos;
	vec3 direction;
	float cutoff;
	float feather_factor;
	float intensity;
}; /* hhc_spotlight */

uniform sampler2D texture_block;
uniform float opacity;
uniform vec3 camera_position;
uniform float camera_far;
uniform float camera_near;
uniform int render_distance;
uniform vec3 sun_rotation;
uniform vec3 sky_light;
uniform vec3 moon_light;
uniform hhc_spotlight flashlight;
in vec4 pos;
in vec2 uv;
in vec3 normal;
in vec4 pos_view;
in vec3 normal_view;
in flat uint texture_id;
in float block_light;
in float ao_weights[4];

float sun_direction = clamp(dot(normal, sun_rotation), 0.0, 1.0);
float moon_direction = clamp(dot(-normal, sun_rotation), 0.0, 1.0);

/* ---- implementation ------------------------------------------------------ */

float square_length(vec3 v)
{
	return v.x * v.x + v.y * v.y + v.z * v.z;
}

float bimix(float weights[4], vec2 t)
{
	vec2 w = 1.0 - t;
	return
		weights[0] * w.x * w.y +
		weights[1] * t.x * w.y +
		weights[2] * w.x * t.y +
		weights[3] * t.x * t.y;
}

float fog_linear(float distance, float min, float max)
{
	return 1.0 - clamp((max - distance) / (max - min), 0.0, 1.0);
}

float spotlight_get(hhc_spotlight spotlight, vec3 normal)
{
	vec3 frag_pos = normalize(pos.xyz - spotlight.pos);
	float spot_factor = dot(frag_pos, flashlight.direction);
	float epsilon = spotlight.cutoff - (1.0 - spotlight.feather_factor) * spotlight.cutoff;
	float value = clamp((spot_factor - spotlight.cutoff) / epsilon, 0.0, 1.0);

	return fade_quintic(value) * spotlight.intensity;
}

void main()
{
	float distance = square_length(pos.xyz - flashlight.pos);
	float flashlight_attenuation = 1.0 / pow(sqrt(distance), 1.0 / FLASHLIGHT_DISTANCE);
	float sun_brightness = (sky_light.r + sky_light.g + sky_light.b) / 3.0;
	float moon_brightness = (moon_light.r + moon_light.g + moon_light.b) / 3.0;

	float fog_distance = distance / (float(render_distance) * (1.0 - FOG_SOFTNESS / 1.5));
	float fog_start = render_distance - render_distance * FOG_SOFTNESS;
	float fog_end = render_distance + render_distance * FOG_SOFTNESS;
	float fog_factor = fog_linear(fog_distance, fog_start, fog_end);

	float baked_ao = mix(0.0, 1.0, bimix(ao_weights, uv));
	baked_ao = 1.0 - pow(baked_ao, BAKED_AO_SHARPNESS) * BAKED_AO_INTENSITY;

	vec4 albedo = texture(texture_buf[texture_id], uv);
	vec3 global_illumination = albedo.rgb * GLOBAL_ILLUMINATION;
	vec3 color_sky = sky_light * SKY_INFLUENCE * (sun_brightness + moon_brightness);
	float sun_light = sun_direction * SUN_INFLUENCE * sun_brightness;
	float moon_light = moon_direction * MOON_INFLUENCE * moon_brightness;
	vec3 world_light = color_sky + sun_light + moon_light;
	vec3 color_block_light = block_light * world_light;
	vec3 color_flashlight = spotlight_get(flashlight, normal) *
		FLASHLIGHT_COLOR * flashlight_attenuation;

	/* make sun-light erase baked-ao */
	baked_ao +=
		(1.0 - baked_ao) *
		(sun_light / (SUN_INFLUENCE * sun_brightness)) *
		BAKED_AO_SUNLIGHT_RESPONSE;

	/* make flashlight erase baked-ao */
	baked_ao += clamp(
		(1.0 - baked_ao) *
		((color_flashlight.r + color_flashlight.g + color_flashlight.b) /
		 3.0 / flashlight.intensity) *
		BAKED_AO_SPOTLIGHT_RESPONSE,
		0.0, 1.0);

	vec3 color_composite =
		global_illumination +
		albedo.rgb *
		baked_ao *
		(color_block_light + color_flashlight);

	vec3 color_final = mix(color_composite, sky_light, fog_factor);

	color_final = reinhard_tone_mapping(color_final, WHITE_POINT);
	color_final = color_enrich(color_final, COLOR_RICHNESS);

	g_pos = pos_view;
	g_normal = vec4(normalize(normal_view), 1.0);
	g_albedo = vec4(color_final * albedo.a * opacity, albedo.a * opacity);
}
