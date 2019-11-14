#include <string>
#include <vector>
#include <GL/glew.h>
#include <unordered_map>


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

	std::unordered_map<std::string, GLint> m_uniformIDs;
private:

  int m_numAttributes;

	void MapUniform();

  void CompileShader(const std::string& filePath, GLuint id);

  GLuint m_programID;

	std::vector<GLuint> m_shaderIDs;
};
