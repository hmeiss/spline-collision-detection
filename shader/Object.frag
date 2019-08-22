#version 330 core

uniform vec4 ObjectColor;

out vec4 color;

void main()
{
	//color = vec3(0.8, 0.4, 0.0);
	color = ObjectColor;
}

