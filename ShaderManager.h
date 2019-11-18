#include <string>
#include <vector>
#include <GL/glew.h>
#include <unordered_map>
#include <Eigen/Core>


namespace GLSLShader
{
	enum ShaderType
	{
		VERTEX = GL_VERTEX_SHADER,
		TESS_CONTROL = GL_TESS_CONTROL_SHADER,
		TESS_EVALUATION = GL_TESS_EVALUATION_SHADER,
		GEOMETRY = GL_GEOMETRY_SHADER,
		FRAGMENT = GL_FRAGMENT_SHADER
	};	
};

class ShaderManager
{
public:
  ShaderManager();
  ~ShaderManager();

	void CompileShader(const std::string& shaderFilepath, const GLSLShader::ShaderType type);

  void LinkShaders();

  void AddAttribute(const std::string& attributeName);

  GLint GetUniformLocation(const std::string& uniformName);

  void Use();
  void UnUse();

	void SetUniform(const std::string& uniformName, const float value);	
	void SetUniform(const std::string& uniformName, const Eigen::Vector3f& value);	
	void SetUniform(const std::string& uniformName, const Eigen::Vector4f& value);	
	void SetUniform(const std::string& uniformName, const Eigen::Matrix4f& value);	

	std::unordered_map<std::string, GLint> m_uniformIDs;
private:

  int m_numAttributes;

	void MapUniform();

  void CompileShader(const std::string& filePath, GLuint id);

  GLuint m_programID;

	std::vector<GLuint> m_shaderIDs;
};
