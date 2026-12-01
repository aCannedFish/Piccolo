#version 460

layout (location = 0) in vec3 in_color;

layout (location = 0) out vec4 outColor;

// 输出编辑器坐标轴的插值颜色。
void main() 
{
	outColor = vec4(in_color, 1.0);
}