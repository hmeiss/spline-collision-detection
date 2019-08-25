#include <string>
#include <vector>
#include <GL/glew.h>
#include <Eigen/Dense>

class Bezier
{
public:
  Bezier(Eigen::Vector4f p0, Eigen::Vector4f p1, Eigen::Vector4f p2, Eigen::Vector4f p3);
  ~Bezier();

	void Draw(Eigen::Matrix4f viewProjection);

	Eigen::Vector4f m_p0;
 	Eigen::Vector4f m_p1;
 	Eigen::Vector4f m_p2;
 	Eigen::Vector4f m_p3;

	GLuint m_VAO;
	GLuint m_mvpID;
	GLuint m_colorID;

	Eigen::Affine3f m_model;
	std::vector<Eigen::Vector4f> m_vertices;
	std::vector<float> m_color;

	void Init();
};
