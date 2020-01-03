#ifndef CIRCLE_H
#define CIRCLE_H

#define _USE_MATH_DEFINES
#include <cmath>
#include <string>
#include <vector>
#include <GL/glew.h>
#include <Eigen/Dense>

class Circle
{
public:
  Circle(float radius);
  ~Circle();

	GLuint m_VAO;
	GLuint m_mvpID;
	GLuint m_colorID;

	Eigen::Affine3f m_model;
	std::vector<float> m_color;

	std::vector<Eigen::Vector3f> m_circlePoints;
	int m_nSegments;
	float m_radius;

	void InterpolateCircle();
	void BufferCircle();
	void DrawCircle(Eigen::Matrix4f viewProjection);

};

#endif
