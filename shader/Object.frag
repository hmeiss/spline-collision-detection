#version 330 core

uniform vec4 ObjectColor;

out vec4 color;

void main()
{
	//color = vec4(0.8, 0.4, 0.0, 1.0);
	color = ObjectColor;
}

