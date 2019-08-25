#include "Bezier.h"
#include <iostream>

Bezier::Bezier(Eigen::Vector4f p0, Eigen::Vector4f p1, Eigen::Vector4f p2, Eigen::Vector4f p3) :
	m_p0(p0), m_p1(p1), m_p2(p2), m_p3(p3), m_vertices{p0,p1,p2,p3}
{
	m_model = Eigen::Affine3f::Identity();
	Init();
}

Bezier::~Bezier()
{
}


void Bezier::Init()
{
	glGenVertexArrays(1, &m_VAO);
	GLuint VBO;
	glGenBuffers(1, &VBO);
	glBindVertexArray(m_VAO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, 4 * sizeof(float)*m_vertices.size(), m_vertices[0].data(), GL_STATIC_DRAW);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(GLfloat), (GLvoid*)0);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
}

void Bezier::Draw(Eigen::Matrix4f viewProjection)
{
	Eigen::Matrix4f mvp = viewProjection * m_model.matrix();
	glUniformMatrix4fv(m_mvpID, 1, GL_FALSE, mvp.data());

	glUniform4fv(m_colorID, 1, m_color.data());

	glBindVertexArray(m_VAO);
	glDrawArrays(GL_LINE_STRIP_ADJACENCY, 0, m_vertices.size());
	glBindVertexArray(0);
}
