#version 330 core

in vec2 v_UV;

uniform vec4 u_Color;
uniform vec2 u_Size;
uniform float u_Radius;

out vec4 FragColor;

void main()
{
    vec2 localPos = v_UV * u_Size;
    vec2 halfSize = u_Size * 0.5;
    vec2 d = abs(localPos - halfSize) - (halfSize - vec2(u_Radius));
    float distanceToEdge = length(max(d, 0.0)) + min(max(d.x, d.y), 0.0) - u_Radius;
    float aa = max(fwidth(distanceToEdge), 0.75);
    float alpha = 1.0 - smoothstep(0.0, aa, distanceToEdge);

    FragColor = vec4(u_Color.rgb, u_Color.a * alpha);
}