#include <string>
#include <GL/glew.h>

class ShaderManager
{
public:
  ShaderManager();
  ~ShaderManager();

  void CompileShaders(const std::string& vertexShaderFilepath,
      const std::string& fragmentShaderFilepath,
			const std::string& geometryShaderFilepath = "");

  void LinkShaders();

  void AddAttribute(const std::string& attributeName);

  GLint GetUniformLocation(const std::string& uniformName);

  void Use();
  void UnUse();
private:

  int m_numAttributes;

  void CompileShader(const std::string& filePath, GLuint id);

  GLuint m_programID;

  GLuint m_vertexShaderID;
  GLuint m_fragmentShaderID;
  GLuint m_geometryShaderID;
};
