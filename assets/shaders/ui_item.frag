#version 430 core

#extension GL_ARB_bindless_texture: require

layout(std430, binding = 1) readonly buffer ssbo_textures
{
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

void main()
{
    vec4 albedo = texture(texture_buf[texture_id], uv);
    vec4 color_final = albedo.rgb;

    /* reinhard tone mapping */
    color_final /= color_final + vec3(0.3);

    color = vec4(color_final * albedo.a, albedo.a);
}
