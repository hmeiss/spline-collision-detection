#version 330 core

// Input vertex data, different for all executions of this shader.
in vec3 inVertex;
in vec3 inNormal;
in vec2 inTexCoord;


// Values that stay constant for the whole mesh.
uniform mat4 ModelViewProjection;
uniform mat4 ModelView;
uniform mat4 NormalMatrix;

//out vec4 posWorld;
out vec3 normalInterp;
out vec2 texCoord;
out vec3 vertPos;
//out vec3 vert;
//out vec3 vertColor;

float rand(vec3 vec)
{
		vec3 smallValue = sin(vec);
    float random = dot(smallValue, vec3(12.9898, 78.233, 37.719));
		random = sin(random) * 143758.5453;
    random = random - floor(random);
    return random;
}

void main()
{
	// Output position of the vertex, in clip space : MVP * position
	gl_Position = ModelViewProjection * vec4(inVertex, 1.0);
	//gl_Position = posWorld;
	vertPos = vec3(ModelView * vec4(inVertex, 1.0));
	//vec4 vertPos4 = ModelView * vec4(inVertex, 1.0);
	//vertPos = vec3(vertPos4) / vertPos4.w;
	normalInterp = vec3(NormalMatrix * vec4(inNormal, 0.0));

	//vert = inVertex;
	texCoord = inTexCoord;
	//vertColor = vec3(rand(inVertex));
	//gl_Position = vertexPosition_modelspace;
	//FragPos = vec3(Model * vec4(vertexPosition_modelspace,1));
	//Normal = normalize(NormalMatrix * vertexNormal);
	//Normal = normalize(mat3(transpose(inverse(Model))) * vertexNormal);  
}
