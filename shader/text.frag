#version 330 core

in vec2 v_TexCoord;

uniform sampler2D u_Text;
uniform vec4 u_TextColor;

out vec4 FragColor;

void main()
{
    float alpha = texture(u_Text, v_TexCoord).r;
    FragColor = vec4(u_TextColor.rgb, u_TextColor.a * alpha);
}