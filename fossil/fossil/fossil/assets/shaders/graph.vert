#version 430 core

layout (location = 0) in vec2 a_pos;

uniform vec2 zoom_window;

void main()
{
    gl_Position = vec4(a_pos, 0.0, 1.0);
}
