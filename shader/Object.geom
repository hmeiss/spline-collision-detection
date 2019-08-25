#version 330

layout(lines_adjacency) in;
layout(line_strip, max_vertices = 124) out;

//out vec4 vertex;


const int nSegments = 30;

vec4 toBezier(float delta, int i, vec4 P0, vec4 P1, vec4 P2, vec4 P3)
{
    float t = delta * float(i);
    float t2 = t * t;
    float one_minus_t = 1.0 - t;
    float one_minus_t2 = one_minus_t * one_minus_t;
    return (P0 * one_minus_t2 * one_minus_t + P1 * 3.0 * t * one_minus_t2 + P2 * 3.0 * t2 * one_minus_t + P3 * t2 * t);
}


void main(void)
{
	vec4 b[4];
	b[0] = gl_in[0].gl_Position;
	b[1] = gl_in[1].gl_Position;
	b[2] = gl_in[2].gl_Position;
	b[3] = gl_in[3].gl_Position;

	float delta = 1.0 / float(nSegments);
	for(int i=0;i<=nSegments;i++)
	{
		vec4 p = toBezier(delta, i, b[0], b[1], b[2], b[3]);
		gl_Position = p;
		EmitVertex();
	}
	EndPrimitive();
}
