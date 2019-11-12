#version 330 core

uniform vec4 ObjectColor;

//in vec3 normalInterp;
//in vec3 vertPos;
//in vec3 vert;
//in vec2 texCoord;
////in vec3 vertColor;

//out vec4 posWorld_FS_in;
in vec3 normalInterp_FS_in;
in vec3 vertPos_FS_in;
in vec2 texCoord_FS_in;

vec3 normalInterp = normalInterp_FS_in;
vec3 vertPos = vertPos_FS_in;
vec2 texCoord = texCoord_FS_in;


//uniform int mode;
uniform vec3 LightPos;

//float hash(vec3 p)  // replace this by something better
//{
//    p  = fract( p*0.3183099+.1 );
//	p *= 17.0;
//    return fract( p.x*p.y*p.z*(p.x+p.y+p.z) );
//}
//float noise( in vec3 x )
//{
//    vec3 i = floor(x);
//    vec3 f = fract(x);
//    f = f*f*(3.0-2.0*f);
//	
//    return mix(mix(mix( hash(i+vec3(0,0,0)), 
//                        hash(i+vec3(1,0,0)),f.x),
//                   mix( hash(i+vec3(0,1,0)), 
//                        hash(i+vec3(1,1,0)),f.x),f.y),
//               mix(mix( hash(i+vec3(0,0,1)), 
//                        hash(i+vec3(1,0,1)),f.x),
//                   mix( hash(i+vec3(0,1,1)), 
//                        hash(i+vec3(1,1,1)),f.x),f.y),f.z);
//}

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

float rand(vec3 vec)
{
		vec3 smallValue = sin(vec);
    float random = dot(smallValue, vec3(12.9898, 78.233, 37.719));
		random = sin(random) * 143758.5453;
    random = random - floor(random);
    return random;
}


//const vec3 lightPos = vec3(10.0,10.0,10.0);
vec3 ambientColor = vec3(0.1, 0.0, 0.0);
vec3 diffuseColor = vec3(0.5, 0.0, 0.0);
const vec3 specColor = vec3(0.4, 0.4, 0.4);

out vec4 color;

void main()
{
	//color = vec4(0.8, 0.4, 0.0, 1.0);
	//color = ObjectColor;
	ambientColor = vec3(ObjectColor) * 0.5;
	diffuseColor = vec3(ObjectColor);
	//diffuseColor = vec3(ObjectColor) * vec3(noise(texCoord));

  vec3 normal = normalize(normalInterp);
  vec3 lightDir = normalize(LightPos - vertPos);

  float lambertian = max(dot(lightDir,normal), 0.0);
  float specular = 0.0;

  if(lambertian > 0.0) {

    vec3 viewDir = normalize(-vertPos);

    // this is blinn phong
    vec3 halfDir = normalize(lightDir + viewDir);
    float specAngle = max(dot(halfDir, normal), 0.0);
    specular = pow(specAngle, 128.0);
       
    // this is phong (for comparison)
    //if(mode == 2) {
    //  vec3 reflectDir = reflect(-lightDir, normal);
    //  specAngle = max(dot(reflectDir, viewDir), 0.0);
    //  // note that the exponent is different here
    //  specular = pow(specAngle, 4.0);
    //}
  }

  color = vec4(ambientColor +
                      lambertian * diffuseColor +
                      specular * specColor, ObjectColor.a);
	color = color * vec4(vec3(noise(texCoord * 2000.0) * 0.1 + 0.7), ObjectColor.a);
}

