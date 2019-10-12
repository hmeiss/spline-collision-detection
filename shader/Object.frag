#version 330 core

uniform vec4 ObjectColor;

in vec3 normalInterp;
in vec3 vertPos;

//uniform int mode;

uniform vec3 LightPos;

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
                      specular * specColor, 1.0);
}

