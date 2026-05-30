#version 330 core

layout(location = 0) in vec2 a_Position;
layout(location = 1) in vec2 a_TexCoord;

uniform vec2 u_ScreenSize;

out vec2 v_TexCoord;

void main()
{
    vec2 ndc;
    ndc.x = (a_Position.x / u_ScreenSize.x) * 2.0 - 1.0;
    ndc.y = 1.0 - (a_Position.y / u_ScreenSize.y) * 2.0;

    gl_Position = vec4(ndc, 0.0, 1.0);
    v_TexCoord = a_TexCoord;
}
