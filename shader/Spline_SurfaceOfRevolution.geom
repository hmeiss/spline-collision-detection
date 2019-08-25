#version 330

layout(lines_adjacency) in;
layout(triangle_strip, max_vertices = 1024) out;

uniform mat4 ModelViewProjection;

//out vec4 vertex;


const int nSegments = 15;
const int nSegmentsSurface = 5;
const float PI = 3.14159263;

vec4 toBezier(float delta, int i, vec4 P0, vec4 P1, vec4 P2, vec4 P3)
{
    float t = delta * float(i);
    float t2 = t * t;
    float one_minus_t = 1.0 - t;
    float one_minus_t2 = one_minus_t * one_minus_t;
    return (P0 * one_minus_t2 * one_minus_t + P1 * 3.0 * t * one_minus_t2 + P2 * 3.0 * t2 * one_minus_t + P3 * t2 * t);
}


mat4 rotationnMatrix(vec3 axis, float angle)
{
    axis = normalize(axis);
    float s = sin(angle);
    float c = cos(angle);
    float oc = 1.0 - c;
    
    return mat4(oc * axis.x * axis.x + c,           oc * axis.x * axis.y - axis.z * s,  oc * axis.z * axis.x + axis.y * s,  0.0,
                oc * axis.x * axis.y + axis.z * s,  oc * axis.y * axis.y + c,           oc * axis.y * axis.z - axis.x * s,  0.0,
                oc * axis.z * axis.x - axis.y * s,  oc * axis.y * axis.z + axis.x * s,  oc * axis.z * axis.z + c,           0.0,
                0.0,                                0.0,                                0.0,                                1.0);
}

void main(void)
{
	vec4 b[4];
	b[0] = gl_in[0].gl_Position;
	b[1] = gl_in[1].gl_Position;
	b[2] = gl_in[2].gl_Position;
	b[3] = gl_in[3].gl_Position;

	float delta = 1.0 / float(nSegments);

	for(int i=0;i<nSegments;i++)
	{
		vec4 orig0 = toBezier(delta, i, b[0], b[1], b[2], b[3]);
		vec4 orig1 = toBezier(delta, i+1, b[0], b[1], b[2], b[3]);

		for (int j=0;j<nSegmentsSurface;j++)	
		{
			float phi1 = float(j)*((360.0/float(nSegmentsSurface))*(PI/180.0));
			float phi2 = float(j+1)*((360.0/float(nSegmentsSurface))*(PI/180.0));
			// Rotate with offset 
			//vec4 p0 = vec4(orig0.x, orig0.y * cos(phi1), orig0.z * sin(phi1), orig0.w); 
			//vec4 p1 = vec4(orig1.x, orig1.y * cos(phi1), orig1.z * sin(phi1), orig1.w); 
			//vec4 p2 = vec4(orig0.x, orig0.y * cos(phi2), orig0.z * sin(phi2), orig0.w); 
			//vec4 p3 = vec4(orig1.x, orig1.y * cos(phi2), orig1.z * sin(phi2), orig1.w); 
			mat4 m1 = rotationnMatrix(vec3(1.0, 0.0, 0.0), phi1);
			mat4 m2 = rotationnMatrix(vec3(1.0, 0.0, 0.0), phi2);
			vec4 p0 = m1 * orig0;
			vec4 p1 = m1 * orig1;
			vec4 p2 = m2 * orig0;
			vec4 p3 = m2 * orig1;



			// Build 2 triangles of 4 points
			gl_Position = ModelViewProjection * p0;
			EmitVertex();
			gl_Position = ModelViewProjection * p1;
			EmitVertex();
			gl_Position = ModelViewProjection * p2;
			EmitVertex();
			EndPrimitive();

			gl_Position = ModelViewProjection * p2;
			EmitVertex();
			gl_Position = ModelViewProjection * p3;
			EmitVertex();
			gl_Position = ModelViewProjection * p1;
			EmitVertex();
			EndPrimitive();
		}
	}
}
