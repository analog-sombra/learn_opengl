#version 330 core

layout(location = 0) in vec2 a_Position;
layout(location = 1) in vec2 a_UV;

uniform vec2 u_ScreenSize;

out vec2 v_UV;

void main()
{
    vec2 ndc = vec2(
        (a_Position.x / u_ScreenSize.x) * 2.0 - 1.0,
        1.0 - (a_Position.y / u_ScreenSize.y) * 2.0);

    v_UV = a_UV;
    gl_Position = vec4(ndc, 0.0, 1.0);
}