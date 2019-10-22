#include "Mesh.h"


Line::Line(int maxVertices, std::vector<Eigen::Vector3f> positions) : 
	m_maxVertices(maxVertices), m_positions(positions)
{
	m_model = Eigen::Affine3f::Identity();

	int n = m_positions.size();
	if (m_maxVertices < n)
		m_maxVertices = n;

	glGenVertexArrays(1, &m_VAO_Line);
	glGenBuffers(1, &m_VBO);
	glBindVertexArray(m_VAO_Line);
	glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
	if (n > 0)
		glBufferData(GL_ARRAY_BUFFER, 3 * sizeof(float) * m_maxVertices, m_positions[0].data(), GL_DYNAMIC_DRAW);
	else
		glBufferData(GL_ARRAY_BUFFER, 3 * sizeof(float) * m_maxVertices, NULL, GL_DYNAMIC_DRAW);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat), (GLvoid*)0);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
}

void Line::Draw(Camera& camera)
{
	Eigen::Matrix4f mvp = camera.MVP * m_model.matrix();
	glUniformMatrix4fv(m_mvpID, 1, GL_FALSE, mvp.data());
	//Eigen::Matrix4f modelview = camera.view * m_model.matrix();
	//glUniformMatrix4fv(m_mvID, 1, GL_FALSE, modelview.data());
	//Eigen::Matrix4f normalMatrix = (modelview.inverse()).transpose();
	//glUniformMatrix4fv(m_normalID, 1, GL_FALSE, normalMatrix.data());

	glUniform4fv(m_colorID, 1, m_color.data());

	//glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
	//glBufferSubData(GL_ARRAY_BUFFER, 0, 3 * sizeof(float) * m_lines.size(), m_lines.data());
	//glBindBuffer(GL_ARRAY_BUFFER, 0);

	glBindVertexArray(m_VAO_Line);
	glDrawArrays(GL_LINES, 0, m_positions.size());
	glBindVertexArray(0);
}
