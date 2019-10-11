#ifndef BEZIER_H
#define BEZIER_H

#include <string>
#include <vector>
#include <GL/glew.h>
#include <Eigen/Dense>

#include "Circle.h"
#include "NewtonSolver.h"

class Bezier
{
public:
  Bezier(Eigen::Vector3f p0, Eigen::Vector3f p1, Eigen::Vector3f p2, Eigen::Vector3f p3);
  ~Bezier();


	Eigen::Vector3f m_p0;
 	Eigen::Vector3f m_p1;
 	Eigen::Vector3f m_p2;
 	Eigen::Vector3f m_p3;

	GLuint m_VAO_Line;
	GLuint m_VAO_Rod;
	GLuint m_mvpID;
	GLuint m_colorID;

	Eigen::Affine3f m_model;
	Eigen::Vector4f m_color;

	std::vector<Eigen::Vector3f> m_splinePoints;
	int m_nSegments;

	std::vector<Eigen::Vector3f> m_triangleVerticesRod;
	std::vector<Eigen::Vector3f> m_triangleNormalsRod;
	std::vector<unsigned int> m_triangleIndicesRod;
	float m_radiusRod;

	Eigen::Vector3f operator()(float t);
	unsigned int AddUniqueElement(std::vector<Eigen::Vector3f>& vertices, std::vector<Eigen::Vector3f>& normals, Eigen::Vector3f& e);

	void InterpolateSpline();
	void BufferSpline();
	void DrawSpline(Eigen::Matrix4f viewProjection);

	void InterpolateRod();
	void BufferRod();
	void DrawRod(Eigen::Matrix4f viewProjection);
};

#endif
