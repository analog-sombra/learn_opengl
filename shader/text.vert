#version 330 core

layout(location = 0) in vec4 a_Vertex;

uniform vec2 u_ScreenSize;

out vec2 v_TexCoord;

void main()
{
    vec2 ndc = vec2(
        (a_Vertex.x / u_ScreenSize.x) * 2.0 - 1.0,
        1.0 - (a_Vertex.y / u_ScreenSize.y) * 2.0);

    v_TexCoord = a_Vertex.zw;
    gl_Position = vec4(ndc, 0.0, 1.0);
}