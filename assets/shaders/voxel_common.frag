/*
 * this file is meant to be included by other files, that's why version header
 * is not defined here.
 */

#define GLOBAL_ILLUMINATION 0.2
#define SKY_INFLUENCE 1.5
#define SUN_INFLUENCE 1.64
#define MOON_INFLUENCE 0.6
#define FLASHLIGHT_DISTANCE 0.9
#define FLASHLIGHT_COLOR vec3(1.0, 0.8, 0.5)
#define FOG_SOFTNESS 1.0
#define COLOR_RICHNESS 0.15

#extension GL_ARB_bindless_texture: require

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
in flat uint texture_id;
in float block_light;

float sun_direction = clamp(dot(normal, sun_rotation), 0.0, 1.0);
float moon_direction = clamp(dot(-normal, sun_rotation), 0.0, 1.0);
float sun_brightness = (sky_light.r + sky_light.g + sky_light.b) / 3.0;
float moon_brightness = (moon_light.r + moon_light.g + moon_light.b) / 3.0;

float distance = 0.0;
float flashlight_attenuation = 0.0;
float fog_factor = 0.0;
vec3 color_flashlight = vec3(0.0);

vec4 albedo = texture(texture_buf[texture_id], uv);
vec3 global_illumination = albedo.rgb * GLOBAL_ILLUMINATION;
vec3 color_sky = sky_light * SKY_INFLUENCE * (sun_brightness + moon_brightness);
float sun_light_composite = sun_direction * SUN_INFLUENCE * sun_brightness;
float moon_light_composite = moon_direction * MOON_INFLUENCE * moon_brightness;
vec3 world_light = color_sky + sun_light_composite + moon_light;
vec3 color_block_light = block_light * world_light;

/* ---- implementation ------------------------------------------------------ */

float square_length(vec3 v)
{
	return v.x * v.x + v.y * v.y + v.z * v.z;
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

void shader_parameters_init()
{
	float fog_distance = distance / (float(render_distance) * (1.0 - FOG_SOFTNESS / 1.5));
	float fog_start = render_distance - render_distance * FOG_SOFTNESS;
	float fog_end = render_distance + render_distance * FOG_SOFTNESS;

	distance = square_length(pos.xyz - flashlight.pos);
	flashlight_attenuation = 1.0 / pow(sqrt(distance), 1.0 / FLASHLIGHT_DISTANCE);
	fog_factor = fog_linear(fog_distance, fog_start, fog_end);
	color_flashlight =
		spotlight_get(flashlight, normal) *
		FLASHLIGHT_COLOR *
		flashlight_attenuation;
}

vec4 voxel_color_compose(vec3 color_composite)
{
	vec3 color_final = mix(color_composite, sky_light, fog_factor);

	color_final = reinhard_tone_mapping(color_final, WHITE_POINT);
	color_final = color_enrich(color_final, COLOR_RICHNESS);

	return vec4(color_final * albedo.a * opacity, albedo.a * opacity);
}
