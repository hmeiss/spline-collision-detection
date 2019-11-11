#include "Circle.h"
#include <iostream>

Circle::Circle(float radius) :
	m_radius(radius), m_nSegments(30)
{
	m_model = Eigen::Affine3f::Identity();
}

Circle::~Circle()
{
}

//Eigen::Vector3f getPointOnCircle(float delta, int i, Eigen::Vector3f P0, Eigen::Vector3f P1, Eigen::Vector3f P2, Eigen::Vector3f P3)
//{
//    float t = delta * float(i);
//    float t2 = t * t;
//    float one_minus_t = 1.0 - t;
//    float one_minus_t2 = one_minus_t * one_minus_t;
//    return (P0 * one_minus_t2 * one_minus_t + P1 * 3.0 * t * one_minus_t2 + P2 * 3.0 * t2 * one_minus_t + P3 * t2 * t);
//}

void Circle::InterpolateCircle()
{
	m_circlePoints.clear();
	float delta = 2 * M_PI / float(m_nSegments);
	for(int i=0;i<=m_nSegments;i++)
	{
		float angle = delta * i;
		m_circlePoints.emplace_back(Eigen::Vector3f(m_radius * std::sin(angle), 0, -m_radius * std::cos(angle)));
	}
}

void Circle::BufferCircle()
{
	glGenVertexArrays(1, &m_VAO);
	GLuint VBO;
	glGenBuffers(1, &VBO);
	glBindVertexArray(m_VAO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, 3 * sizeof(float)*m_circlePoints.size(), m_circlePoints[0].data(), GL_STATIC_DRAW);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat), (GLvoid*)0);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
}

void Circle::DrawCircle(Eigen::Matrix4f viewProjection)
{
	Eigen::Matrix4f mvp = viewProjection * m_model.matrix();
	glUniformMatrix4fv(m_mvpID, 1, GL_FALSE, mvp.data());

	glUniform4fv(m_colorID, 1, m_color.data());

	glBindVertexArray(m_VAO);
	glDrawArrays(GL_LINE_STRIP, 0, m_circlePoints.size());
	glBindVertexArray(0);
}
