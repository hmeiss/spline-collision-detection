#include "Bezier.h"
#include <iostream>

Bezier::Bezier(Eigen::Vector3f p0, Eigen::Vector3f p1, Eigen::Vector3f p2, Eigen::Vector3f p3) :
	m_p0(p0), m_p1(p1), m_p2(p2), m_p3(p3), m_vertices{p0,p1,p2,p3}, m_nSegments(30)
{
	m_model = Eigen::Affine3f::Identity();
	//Init();
}

Bezier::~Bezier()
{
}

Eigen::Vector3f getPointOnBezier(float delta, int i, Eigen::Vector3f P0, Eigen::Vector3f P1, Eigen::Vector3f P2, Eigen::Vector3f P3)
{
    float t = delta * float(i);
    float t2 = t * t;
    float one_minus_t = 1.0 - t;
    float one_minus_t2 = one_minus_t * one_minus_t;
    return (P0 * one_minus_t2 * one_minus_t + P1 * 3.0 * t * one_minus_t2 + P2 * 3.0 * t2 * one_minus_t + P3 * t2 * t);
}

void Bezier::InterpolateSpline()
{
	float delta = 1.0 / float(m_nSegments);
	for(int i=0;i<=m_nSegments;i++)
	{
		m_splinePoints.emplace_back(getPointOnBezier(delta, i, m_p0, m_p1, m_p2, m_p3));
	}
}

void Bezier::BufferSpline()
{
	glGenVertexArrays(1, &m_VAO_Line);
	GLuint VBO;
	glGenBuffers(1, &VBO);
	glBindVertexArray(m_VAO_Line);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, 3 * sizeof(float)*m_splinePoints.size(), m_splinePoints[0].data(), GL_STATIC_DRAW);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat), (GLvoid*)0);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
}

void Bezier::DrawSpline(Eigen::Matrix4f viewProjection)
{
	Eigen::Matrix4f mvp = viewProjection * m_model.matrix();
	glUniformMatrix4fv(m_mvpID, 1, GL_FALSE, mvp.data());

	glUniform4fv(m_colorID, 1, m_color.data());

	glBindVertexArray(m_VAO_Line);
	glDrawArrays(GL_LINE_STRIP, 0, m_splinePoints.size());
	glBindVertexArray(0);
}

/*
 * Move circle along sampled spline points and generate triangles (unindexed)
 */
void Bezier::InterpolateRod()
{
	Circle circle(1.0);
	circle.InterpolateCircle();

	std::vector<Eigen::Vector3f> circlePointsTransformed;
	circlePointsTransformed.reserve(circle.m_circlePoints.size());

	for (int i=1; i<m_splinePoints.size(); i++)
	{
		Eigen::Vector3f t = (m_splinePoints[i] - m_splinePoints[i-1]).normalized();			
		Eigen::Vector3f bi = t.cross(Eigen::Vector3f(0, 1, 0)).normalized();
		Eigen::Vector3f other = t.cross(bi).normalized();
		Eigen::Matrix3f basis;
		basis.col(0) = bi;
		basis.col(1) = t;
		basis.col(2) = other;
		for (int j=1; j<circle.m_circlePoints.size(); j++)
		{
			Eigen::Vector3f P1 = basis * circle.m_circlePoints[j-1] + m_splinePoints[i-1];
			Eigen::Vector3f P2 = basis * circle.m_circlePoints[j-1] + m_splinePoints[i];
			Eigen::Vector3f P3 = basis * circle.m_circlePoints[j] + m_splinePoints[i-1];
			Eigen::Vector3f P4 = basis * circle.m_circlePoints[j] + m_splinePoints[i];

			//Eigen::Vector3f newP = basis * cP + m_splinePoints[i];
			//circlePointsTransformed.push_back(newP);
			
			m_triangleVerticesRod.push_back(P1);
			m_triangleVerticesRod.push_back(P2);
			m_triangleVerticesRod.push_back(P3);

			m_triangleVerticesRod.push_back(P2);
			m_triangleVerticesRod.push_back(P4);
			m_triangleVerticesRod.push_back(P3);
		}
	}
}

void Bezier::BufferRod()
{
	glGenVertexArrays(1, &m_VAO_Rod);
	GLuint VBO;
	glGenBuffers(1, &VBO);
	glBindVertexArray(m_VAO_Rod);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, 3 * sizeof(float) * m_triangleVerticesRod.size(), m_triangleVerticesRod[0].data(), GL_STATIC_DRAW);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat), (GLvoid*)0);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
}

void Bezier::DrawRod(Eigen::Matrix4f viewProjection)
{
	Eigen::Matrix4f mvp = viewProjection * m_model.matrix();
	glUniformMatrix4fv(m_mvpID, 1, GL_FALSE, mvp.data());

	glUniform4fv(m_colorID, 1, m_color.data());

	glBindVertexArray(m_VAO_Rod);
	glDrawArrays(GL_TRIANGLES, 0, m_triangleVerticesRod.size());
	glBindVertexArray(0);
}
