#version 330 core

uniform vec4 ObjectColor;

//in vec3 normalInterp;
//in vec3 vertPos;
//in vec3 vert;
//in vec2 texCoord;
////in vec3 vertColor;

//in vec4 posWorld_FS_in;
in vec3 normalInterp_FS_in;
in vec3 vertPos_FS_in;
in vec2 texCoord_FS_in;

vec3 normalInterp = normalInterp_FS_in;
vec3 vertPos = vertPos_FS_in;
vec2 texCoord = texCoord_FS_in;


//uniform int mode;
uniform vec3 LightPos;


struct Material {
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float shininess;
}; 

struct Light {
    vec3 position;  
    vec3 direction;
    float cutOff;
    float outerCutOff;
  
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
	
    float constant;
    float linear;
    float quadratic;
};

uniform Material material;
uniform Light light;


vec2 random2(vec2 st){
    st = vec2( dot(st,vec2(127.1,311.7)),
              dot(st,vec2(269.5,183.3)) );
    return -1.0 + 2.0*fract(sin(st)*43758.5453123);
}
// Value Noise by Inigo Quilez - iq/2013
// https://www.shadertoy.com/view/lsf3WH
float noise(vec2 st) {
    vec2 i = floor(st);
    vec2 f = fract(st);

    vec2 u = f*f*(3.0-2.0*f);

    return mix( mix( dot( random2(i + vec2(0.0,0.0) ), f - vec2(0.0,0.0) ),
                     dot( random2(i + vec2(1.0,0.0) ), f - vec2(1.0,0.0) ), u.x),
                mix( dot( random2(i + vec2(0.0,1.0) ), f - vec2(0.0,1.0) ),
                     dot( random2(i + vec2(1.0,1.0) ), f - vec2(1.0,1.0) ), u.x), u.y);
}


//const vec3 lightPos = vec3(10.0,10.0,10.0);
vec3 ambientColor = vec3(0.1, 0.0, 0.0);
vec3 diffuseColor = vec3(0.5, 0.0, 0.0);
const vec3 specColor = vec3(0.4, 0.4, 0.4);

out vec4 color;

void main()
{
	//vec3 lightDir = normalize(light.position - vertPos);

	//// check if lighting is inside the spotlight cone
	//float theta = dot(lightDir, normalize(-light.direction)); 

	//if(theta > light.cutOff) // remember that we're working with angles as cosines instead of degrees so a '>' is used.
	//{    
	//	vec3 Normal =  -1 * normalInterp;	

	//	// ambient
	//	vec3 ambient = light.ambient * material.ambient;

	//	// diffuse 
	//	vec3 norm = normalize(Normal);
	//	float diff = max(dot(norm, lightDir), 0.0);
	//	vec3 diffuse = light.diffuse * diff * material.diffuse;  

	//	// specular
	//	vec3 viewDir = normalize(light.position - vertPos);
	//	vec3 reflectDir = reflect(-lightDir, norm);  
	//	float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
	//	vec3 specular = light.specular * spec * material.specular;  

	//	// attenuation
	//	float distance    = length(light.position - vertPos);
	//	float attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * (distance * distance));    

	//	// ambient  *= attenuation; // remove attenuation from ambient, as otherwise at large distances the light would be darker inside than outside the spotlight due the ambient term in the else branche
	//	diffuse   *= attenuation;
	//	specular *= attenuation;   

	//	vec3 result = ambient + diffuse + specular;
	//	color = vec4(result, 1.0);
	//}
	//else 
	//{
	//	// else, use ambient light so scene isn't completely dark outside the spotlight.
	//	color = vec4(light.ambient * material.diffuse, 1.0);
	//}

	vec3 Normal = -1 * normalInterp;	
	//vec3 Normal =  normalInterp;	

	// ambient
	//vec3 ambient = light.ambient * texture(material.diffuse, TexCoords).rgb;
	vec3 ambient = light.ambient * material.ambient;

	// diffuse 
	vec3 norm = normalize(Normal);
	vec3 lightDir = normalize(light.position - vertPos);
	float diff = max(dot(norm, lightDir), 0.0);
	//vec3 diffuse = light.diffuse * diff * texture(material.diffuse, TexCoords).rgb;  
	vec3 diffuse = light.diffuse * diff * material.diffuse;  

	// specular
	vec3 viewDir = normalize(light.position - vertPos);
	vec3 reflectDir = reflect(-lightDir, norm);  
	float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
	//vec3 specular = light.specular * spec * texture(material.specular, TexCoords).rgb;  
	vec3 specular = light.specular * spec * material.specular;  

	// spotlight (soft edges)
	float theta = dot(lightDir, normalize(-light.direction)); 
	float epsilon = (light.cutOff - light.outerCutOff);
	float intensity = clamp((theta - light.outerCutOff) / epsilon, 0.0, 1.0);
	diffuse  *= intensity;
	specular *= intensity;

	// attenuation
	float distance    = length(light.position - vertPos);
	float attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * (distance * distance));    
	ambient  *= attenuation; 
	diffuse   *= attenuation;
	specular *= attenuation;   

	vec3 result = ambient + diffuse + specular;
	color = vec4(result, 1.0);
	color = color * vec4(vec3(noise(texCoord * 2000.0) * 0.1 + 0.7), 1.0);



	////color = vec4(0.8, 0.4, 0.0, 1.0);
	////color = ObjectColor;
	//ambientColor = vec3(ObjectColor) * 0.5;
	//diffuseColor = vec3(ObjectColor);
	////diffuseColor = vec3(ObjectColor) * vec3(noise(texCoord));

  //vec3 normal = normalize(normalInterp);
  //vec3 lightDir = normalize(LightPos - vertPos);

  //float lambertian = max(dot(lightDir,normal), 0.0);
  //float specular = 0.0;

  //if(lambertian > 0.0) {

  //  vec3 viewDir = normalize(-vertPos);

  //  // this is blinn phong
  //  vec3 halfDir = normalize(lightDir + viewDir);
  //  float specAngle = max(dot(halfDir, normal), 0.0);
  //  specular = pow(specAngle, 128.0);
  //     
  //  // this is phong (for comparison)
  //  //if(mode == 2) {
  //  //  vec3 reflectDir = reflect(-lightDir, normal);
  //  //  specAngle = max(dot(reflectDir, viewDir), 0.0);
  //  //  // note that the exponent is different here
  //  //  specular = pow(specAngle, 4.0);
  //  //}
  //}

  //color = vec4(ambientColor +
  //                    lambertian * diffuseColor +
  //                    specular * specColor, ObjectColor.a);
	//color = color * vec4(vec3(noise(texCoord * 2000.0) * 0.1 + 0.7), ObjectColor.a);
}

