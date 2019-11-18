#include "ShaderManager.h"

#include <vector>
#include <iostream>
#include <fstream>

//The : _numAttributes(0) ect. is an Initialization list. It is a better way to Initialize variables, since it avoids an extra copy.
ShaderManager::ShaderManager() :
    m_numAttributes(0), m_programID(0)
{
}

ShaderManager::~ShaderManager()
{
}

void ShaderManager::CompileShader(const std::string& shaderFilepath, const GLSLShader::ShaderType type)
{
  GLuint id = glCreateShader(type);
  if (id == 0)
    std::cout << "Vertex shader failed to be created!" << std::endl;
	else
	{
		m_shaderIDs.push_back(id);
		CompileShader(shaderFilepath, id);
	}
}

void ShaderManager::LinkShaders()
{
  //Vertex and fragment shaders are successfully compiled.
  //Now time to link them together into a program.
  //Get a program object.
  m_programID = glCreateProgram();

  //Attach our shaders to our program
	for (const GLuint& shaderID : m_shaderIDs)
		glAttachShader(m_programID, shaderID);

  //Link our program
  glLinkProgram(m_programID);

  //Note the different functions here: glGetProgram* instead of glGetShader*.
  GLint isLinked = 0;
  glGetProgramiv(m_programID, GL_LINK_STATUS, (int *) &isLinked);
  if (isLinked == GL_FALSE)
  {
    GLint maxLength = 0;
    glGetProgramiv(m_programID, GL_INFO_LOG_LENGTH, &maxLength);

    //The maxLength includes the NULL character
    std::vector<char> errorLog(maxLength);
    glGetProgramInfoLog(m_programID, maxLength, &maxLength, &errorLog[0]);

    //We don't need the program anymore.
    glDeleteProgram(m_programID);

    //print the error log and quit
    std::printf("%s\n", &(errorLog[0]));
    std::cout << "Shaders failed to link!" << std::endl;
  }

  //Always detach shaders after a successful link.
	for (const GLuint& shaderID : m_shaderIDs)
	{
		glDetachShader(m_programID, shaderID);
		glDeleteShader(shaderID);
	}

	MapUniform();
}

//Adds an attribute to our shader. SHould be called between compiling and linking.
void ShaderManager::AddAttribute(const std::string& attributeName)
{
  glBindAttribLocation(m_programID, m_numAttributes++, attributeName.c_str());
}

void ShaderManager::MapUniform()
{
	GLint num; 
	glGetProgramiv(m_programID, GL_ACTIVE_UNIFORMS, &num);

	GLint maxLength;
	glGetProgramiv(m_programID, GL_ACTIVE_UNIFORM_MAX_LENGTH, &maxLength);

	for (int i=num-1; i>=0; i--)
	{
		GLint size;
		GLenum type;
		std::vector<char> uniformName(maxLength);
		glGetActiveUniform(m_programID, i, maxLength, NULL, &size, &type, &uniformName[0]); 

		// Add id
		std::string name(uniformName.data());
		m_uniformIDs[name] = i;
		//std::cout << name << " " << i <<  std::endl;
	}
}

GLint ShaderManager::GetUniformLocation(const std::string& uniformName)
{
  //GLint location = glGetUniformLocation(m_programID, uniformName.c_str());
  //if (location == GL_INVALID_INDEX)
  //{
  //  std::cout << "Uniform " + uniformName + " not found in shader!"
  //      << std::endl;
  //}
	////std::cout << location << std::endl;
  //return location;
	return m_uniformIDs[uniformName];
}

//void ShaderManager::SetUniform(



//enable the shader, and all its attributes
void ShaderManager::Use()
{
  glUseProgram(m_programID);
}

//disable the shader
void ShaderManager::UnUse()
{
  glUseProgram(0);
}

//Compiles a single shader file
void ShaderManager::CompileShader(const std::string& filePath, GLuint id)
{
  //Open the file
  std::ifstream shaderFile(filePath);
  if (shaderFile.fail())
  {
    perror(filePath.c_str());
    std::cout << "Failed to open " + filePath << std::endl;
  }

  //File contents stores all the text in the file
  std::string fileContents = "";
  //line is used to grab each line of the file
  std::string line;

  //Get all the lines in the file and add it to the contents
  while (std::getline(shaderFile, line))
  {
    fileContents += line + "\n";
  }

  shaderFile.close();

  //get a pointer to our file contents c string;
  const char* contentsPtr = fileContents.c_str();
  //tell opengl that we want to use fileContents as the contents of the shader file
  glShaderSource(id, 1, &contentsPtr, nullptr);

  //compile the shader
  glCompileShader(id);

  //check for errors
  GLint success = 0;
  glGetShaderiv(id, GL_COMPILE_STATUS, &success);

  if (success == GL_FALSE)
  {
    GLint maxLength = 0;
    glGetShaderiv(id, GL_INFO_LOG_LENGTH, &maxLength);

    //The maxLength includes the NULL character
    std::vector<char> errorLog(maxLength);
    glGetShaderInfoLog(id, maxLength, &maxLength, &errorLog[0]);

    //Provide the infolog in whatever manor you deem best.
    //Exit with failure.
    glDeleteShader(id); //Don't leak the shader.

    //Print error log and quit
    std::printf("%s\n", &(errorLog[0]));
    std::cout << "Shader " + filePath + " failed to compile" << std::endl;
  }
}

void ShaderManager::SetUniform(const std::string& uniformName, const float value)
{
	glUniform1f(m_uniformIDs[uniformName], value);
}

void ShaderManager::SetUniform(const std::string& uniformName, const Eigen::Vector3f& value)
{
	glUniform3fv(m_uniformIDs[uniformName], 1, value.data());
}	

void ShaderManager::SetUniform(const std::string& uniformName, const Eigen::Vector4f& value)
{
	glUniform4fv(m_uniformIDs[uniformName], 1, value.data());
}	

void ShaderManager::SetUniform(const std::string& uniformName, const Eigen::Matrix4f& value)
{
	glUniformMatrix4fv(m_uniformIDs[uniformName], 1, GL_FALSE, value.data());
}

