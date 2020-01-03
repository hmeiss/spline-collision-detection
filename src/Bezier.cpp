#include "Bezier.h"
#include <iostream>

//Bezier::Bezier(Eigen::Vector3f p0, Eigen::Vector3f p1, Eigen::Vector3f p2, Eigen::Vector3f p3) :
//	m_p0(p0), m_p1(p1), m_p2(p2), m_p3(p3), m_nSegments(30), m_radiusRod(0.1)
//{
//	m_model = Eigen::Affine3f::Identity();
//}
//
//Bezier::~Bezier()
//{
//}
//
//Eigen::Vector3f Bezier::operator()(float t)
//{
//    float t2 = t * t;
//    float one_minus_t = 1.0 - t;
//    float one_minus_t2 = one_minus_t * one_minus_t;
//    return (m_p0 * one_minus_t2 * one_minus_t + m_p1 * 3.0 * t * one_minus_t2 + m_p2 * 3.0 * t2 * one_minus_t + m_p3 * t2 * t);
//}
//
//void Bezier::InterpolateSpline()
//{
//	float delta = 1.0 / float(m_nSegments);
//	for(int i=0;i<=m_nSegments;i++)
//	{
//		m_splinePoints.emplace_back((*this)(delta * i));
//	}
//}
//
//void Bezier::BufferSpline()
//{
//	glGenVertexArrays(1, &m_VAO_Line);
//	GLuint VBO;
//	glGenBuffers(1, &VBO);
//	glBindVertexArray(m_VAO_Line);
//	glBindBuffer(GL_ARRAY_BUFFER, VBO);
//	glBufferData(GL_ARRAY_BUFFER, 3 * sizeof(float)*m_splinePoints.size(), m_splinePoints[0].data(), GL_STATIC_DRAW);
//	glEnableVertexAttribArray(0);
//	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat), (GLvoid*)0);
//	glBindBuffer(GL_ARRAY_BUFFER, 0);
//	glBindVertexArray(0);
//}
//
//void Bezier::DrawSpline(Camera& camera)
//{
//	Eigen::Matrix4f mvp = camera.MVP * m_model.matrix();
//	glUniformMatrix4fv(m_mvpID, 1, GL_FALSE, mvp.data());
//	Eigen::Matrix4f modelview = camera.view * m_model.matrix();
//	glUniformMatrix4fv(m_mvID, 1, GL_FALSE, modelview.data());
//	Eigen::Matrix4f normalMatrix = (modelview.inverse()).transpose();
//	glUniformMatrix4fv(m_normalID, 1, GL_FALSE, normalMatrix.data());
//
//	glUniform4fv(m_colorID, 1, m_color.data());
//
//	glBindVertexArray(m_VAO_Line);
//	glDrawArrays(GL_LINE_STRIP, 0, m_splinePoints.size());
//	glBindVertexArray(0);
//}
//
////void CalcGradient(std::vector<Eigen::Vector3f>& pointsIn, std::vector<Eigen::Vector3f>& pointsOut)
////{
////	// Calc gradient between first,last (n-2 points)
////	size_t n = pointsIn.size();
////	for (int i=1; i<n-1; i++)
////	{
////		pointsOut.emplace_back(pointsIn[i+1] - pointsIn[i-1]);
////	}
////	// Now add gradient for first and last point 
////	pointsOut.insert(pointsOut.begin(), pointsIn[1]-pointsIn[0]);
////	pointsOut.push_back(pointsIn[n-1]-pointsIn[n-2]);
////}
//
///*
// * Move circle along sampled spline points and generate triangles (unindexed)
// */
//void Bezier::InterpolateRod()
//{
//	Circle circle(m_radiusRod);
//	circle.InterpolateCircle();
//
//	std::vector<Eigen::Vector3f> gradient;
//	gradient.reserve(m_splinePoints.size());
//	CalcGradient(m_splinePoints, gradient);
//
//	//for (int i=1; i<m_splinePoints.size(); i++)
//	//{
//	//	//Eigen::Vector3f t = (m_splinePoints[i] - m_splinePoints[i-1]).normalized();			
//	//	Eigen::Vector3f t = (gradient[i]).normalized();	
//	//	Eigen::Vector3f bi = (t.cross(Eigen::Vector3f(0, 1, 0))).normalized();
//	//	Eigen::Vector3f other = (t.cross(bi)).normalized();
//	//	Eigen::Matrix3f basisCurrent;
//	//	basisCurrent.col(0) = bi;
//	//	basisCurrent.col(1) = t;
//	//	basisCurrent.col(2) = other;
//
//	//	t = (gradient[i-1]).normalized();			
//	//	bi = (t.cross(Eigen::Vector3f(0, 1, 0))).normalized();
//	//	other = (t.cross(bi)).normalized();
//	//	Eigen::Matrix3f basisLast;
//	//	basisLast.col(0) = bi;
//	//	basisLast.col(1) = t;
//	//	basisLast.col(2) = other;
//	//	for (int j=1; j<circle.m_circlePoints.size(); j++)
//	//	{
//	//		Eigen::Vector3f P1 = basisLast * circle.m_circlePoints[j-1] + m_splinePoints[i-1];
//	//		Eigen::Vector3f P2 = basisCurrent * circle.m_circlePoints[j-1] + m_splinePoints[i];
//	//		Eigen::Vector3f P3 = basisLast * circle.m_circlePoints[j] + m_splinePoints[i-1];
//	//		Eigen::Vector3f P4 = basisCurrent * circle.m_circlePoints[j] + m_splinePoints[i];
//
//	//		m_triangleVerticesRod.push_back(P1);
//	//		m_triangleVerticesRod.push_back(P2);
//	//		m_triangleVerticesRod.push_back(P3);
//
//	//		m_triangleVerticesRod.push_back(P2);
//	//		m_triangleVerticesRod.push_back(P4);
//	//		m_triangleVerticesRod.push_back(P3);
//	//	}
//	//}
//	//
//	
//	//std::vector<Eigen::Vector3f> uniqueVertices;
//	//uniqueVertices.reserve(m_splinePoints.size() * circle.m_circlePoints.size());
//	//
//	//for (int i=0; i<m_splinePoints.size(); i++)
//	//{
//	//	//Eigen::Vector3f t = (m_splinePoints[i] - m_splinePoints[i-1]).normalized();			
//	//	Eigen::Vector3f t = (gradient[i]).normalized();	
//	//	Eigen::Vector3f bi = (t.cross(Eigen::Vector3f(0, 1, 0))).normalized();
//	//	Eigen::Vector3f other = (t.cross(bi)).normalized();
//	//	Eigen::Matrix3f basisCurrent;
//	//	basisCurrent.col(0) = bi;
//	//	basisCurrent.col(1) = t;
//	//	basisCurrent.col(2) = other;
//
//	//	for (int j=0; j<circle.m_circlePoints.size(); j++)
//	//	{
//	//		Eigen::Vector3f P1 = basisCurrent * circle.m_circlePoints[j] + m_splinePoints[i];
//	//		uniqueVertices.push_back(P1);
//	//	}
//	//}
//
//	//for (int i=0; i<m_splinePoints.size(); i++)
//	//{
//	//	for (int j=0; j<circle.m_circlePoints.size(); j++)	
//	//	{
//	//	}
//	//}
//	
//	m_triangleVerticesRod.clear();
//	m_triangleNormalsRod.clear();
//	
//	for (int i=1; i<m_splinePoints.size(); i++)
//	{
//		//Eigen::Vector3f t = (m_splinePoints[i] - m_splinePoints[i-1]).normalized();			
//		Eigen::Vector3f t = (gradient[i]).normalized();	
//		Eigen::Vector3f bi = (t.cross(Eigen::Vector3f(0, 1, 0))).normalized();
//		Eigen::Vector3f other = (t.cross(bi)).normalized();
//		Eigen::Matrix3f basisCurrent;
//		basisCurrent.col(0) = bi;
//		basisCurrent.col(1) = t;
//		basisCurrent.col(2) = other;
//
//		t = (gradient[i-1]).normalized();			
//		bi = (t.cross(Eigen::Vector3f(0, 1, 0))).normalized();
//		other = (t.cross(bi)).normalized();
//		Eigen::Matrix3f basisLast;
//		basisLast.col(0) = bi;
//		basisLast.col(1) = t;
//		basisLast.col(2) = other;
//
//		for (int j=1; j<circle.m_circlePoints.size(); j++)
//		{
//			// 4 Vertices
//			Eigen::Vector3f P1 = basisLast * circle.m_circlePoints[j-1] + m_splinePoints[i-1];
//			Eigen::Vector3f P2 = basisCurrent * circle.m_circlePoints[j-1] + m_splinePoints[i];
//			Eigen::Vector3f P3 = basisLast * circle.m_circlePoints[j] + m_splinePoints[i-1];
//			Eigen::Vector3f P4 = basisCurrent * circle.m_circlePoints[j] + m_splinePoints[i];
//
//			unsigned int index1 = AddUniqueElement(m_trianglePositionsRod, m_triangleNormalsRod, P1);
//			unsigned int index2 = AddUniqueElement(m_trianglePositionsRod, m_triangleNormalsRod, P2);
//			unsigned int index3 = AddUniqueElement(m_trianglePositionsRod, m_triangleNormalsRod, P3);
//			unsigned int index4 = AddUniqueElement(m_trianglePositionsRod, m_triangleNormalsRod, P4);
//
//			// P2--P4
//			// | \ |
//			// |  \|
//			// P1--P3 
//			//
//			// Triangle 1
//			//m_triangleVerticesRod.push_back(P3);
//			//m_triangleVerticesRod.push_back(P1);
//			//m_triangleVerticesRod.push_back(P2);
//			m_triangleIndicesRod.push_back(index2);
//			m_triangleIndicesRod.push_back(index1);
//			m_triangleIndicesRod.push_back(index3);
//			// add normal to p3, p1, p2
//			Eigen::Vector3f normal = (P1-P2).cross(P3-P2);
//			m_triangleNormalsRod[index2] += normal;
//			m_triangleNormalsRod[index1] += normal;
//			m_triangleNormalsRod[index3] += normal;
//
//			//Eigen::Vector3f normal = (P1-P2).cross(P3-P2);
//			//Vertex v;
//			//v.position = P2;
//			//v.normal += normal;
//			//v.texCoord = Eigen::Vector2f(0.0, 1.0);
//			//m_triangleVerticesRod.push_back(v);
//
//			//v.position = P1;
//			//v.normal += normal;
//			//v.texCoord = Eigen::Vector2f(0.0, 0.0);
//			//m_triangleVerticesRod.push_back(v);
//
//			//v.position = P3;
//			//v.normal += normal;
//			//v.texCoord = Eigen::Vector2f(1.0, 0.0);
//			//m_triangleVerticesRod.push_back(v);
//			// Triangle 2
//			//m_triangleVerticesRod.push_back(P3);
//			//m_triangleVerticesRod.push_back(P2);
//			//m_triangleVerticesRod.push_back(P4);
//			m_triangleIndicesRod.push_back(index4);
//			m_triangleIndicesRod.push_back(index2);
//			m_triangleIndicesRod.push_back(index3);
//			// add normal to p3, p2, p4
//			normal = (P2-P4).cross(P3-P4);
//			m_triangleNormalsRod[index4] += normal;
//			m_triangleNormalsRod[index2] += normal;
//			m_triangleNormalsRod[index3] += normal;
//
//
//			//if (m_triangleTexCoordsRod[index1][0] < 0)
//			//	m_triangleTexCoordsRod[index1] = Eigen::Vector2f(0.0, 0.0);
//			//if (m_triangleTexCoordsRod[index2][0] < 0)
//			//	m_triangleTexCoordsRod[index2] = Eigen::Vector2f(0.0, 1.0);
//			//if (m_triangleTexCoordsRod[index3][0] < 0)
//			//	m_triangleTexCoordsRod[index2] = Eigen::Vector2f(1.0, 0.0);
//			//if (m_triangleTexCoordsRod[index4][0] < 0)
//			//	m_triangleTexCoordsRod[index2] = Eigen::Vector2f(1.0, 0.0);
//		}
//	}
//
//	//for (int i=0;i<m_triangleNormalsRod.size();i++)
//	//	m_triangleNormalsRod[i] = m_triangleNormalsRod[i].normalized();
//	//
//	for (int i=0;i<m_triangleIndicesRod.size();i+=6)
//	{
//		Vertex v;
//		v.position = m_trianglePositionsRod[m_triangleIndicesRod[i]];
//		v.normal = m_triangleNormalsRod[m_triangleIndicesRod[i]];
//		v.texCoord = Eigen::Vector2f(0.0, 1.0);
//		m_triangleVerticesRod.push_back(v);
//
//		v.position = m_trianglePositionsRod[m_triangleIndicesRod[i+1]];
//		v.normal = m_triangleNormalsRod[m_triangleIndicesRod[i+1]];
//		v.texCoord = Eigen::Vector2f(0.0, 0.0);
//		m_triangleVerticesRod.push_back(v);
//
//		v.position = m_trianglePositionsRod[m_triangleIndicesRod[i+2]];
//		v.normal = m_triangleNormalsRod[m_triangleIndicesRod[i+2]];
//		v.texCoord = Eigen::Vector2f(1.0, 0.0);
//		m_triangleVerticesRod.push_back(v);
//
//		v.position = m_trianglePositionsRod[m_triangleIndicesRod[i+3]];
//		v.normal = m_triangleNormalsRod[m_triangleIndicesRod[i+3]];
//		v.texCoord = Eigen::Vector2f(1.0, 1.0);
//		m_triangleVerticesRod.push_back(v);
//
//		v.position = m_trianglePositionsRod[m_triangleIndicesRod[i+4]];
//		v.normal = m_triangleNormalsRod[m_triangleIndicesRod[i+4]];
//		v.texCoord = Eigen::Vector2f(0.0, 1.0);
//		m_triangleVerticesRod.push_back(v);
//
//		v.position = m_trianglePositionsRod[m_triangleIndicesRod[i+5]];
//		v.normal = m_triangleNormalsRod[m_triangleIndicesRod[i+5]];
//		v.texCoord = Eigen::Vector2f(1.0, 0.0);
//		m_triangleVerticesRod.push_back(v);
//	}
//
//
//	//for (Eigen::Vector3f v : m_triangleNormalsRod)
//	//	std::cout << v << std::endl;		
//	std::cout << m_trianglePositionsRod.size() << std::endl;
//	std::cout << m_triangleIndicesRod.size() << std::endl;
//	std::cout << m_triangleVerticesRod.size() << std::endl;
//}
//
//bool compareVertices(Eigen::Vector3f v1, Eigen::Vector3f v2)
//{
//	return v1.isApprox(v2);
//}
//
//inline unsigned int Bezier::AddUniqueElement(std::vector<Eigen::Vector3f>& vertices,
//		std::vector<Eigen::Vector3f>& normals, Eigen::Vector3f& e)
//{
//	auto comp = [&e](Eigen::Vector3f v)
//	{
//			return e.isApprox(v);
//	};
//
//	auto iterator = find_if(vertices.begin(), vertices.end(), comp);
//	if (iterator == vertices.end())
//	{
//		vertices.push_back(e);
//		normals.push_back(Eigen::Vector3f(0.0, 0.0, 0.0));
//		return vertices.size() - 1;
//	}
//	else
//		return std::distance(vertices.begin(), iterator);
//}
//
//void Bezier::BufferRod()
//{
//	glGenVertexArrays(1, &m_VAO_Rod);
//	GLuint VBO, VBO_Elem, VBO_Normals;
//	glGenBuffers(1, &VBO);
//	//glGenBuffers(1, &VBO_Elem);
//	//glGenBuffers(1, &VBO_Normals);
//	glBindVertexArray(m_VAO_Rod);
//
//	//glBindBuffer(GL_ARRAY_BUFFER, VBO);
//	//glBufferData(GL_ARRAY_BUFFER, 3 * sizeof(float) * m_trianglePositionsRod.size(), m_trianglePositionsRod[0].data(), GL_STATIC_DRAW);
//	//glEnableVertexAttribArray(0);
//	//glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat), (GLvoid*)0);
//
//	//glBindBuffer(GL_ARRAY_BUFFER, VBO_Normals);
//	//glEnableVertexAttribArray(1);
//	//glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat), (GLvoid*)0);
//	//glBufferData(GL_ARRAY_BUFFER, 3 * sizeof(float) * m_triangleNormalsRod.size(), m_triangleNormalsRod[0].data(), GL_STATIC_DRAW);
//
//	//glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, VBO_Elem);
//	//glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(unsigned int) * m_triangleIndicesRod.size(), m_triangleIndicesRod.data(), GL_STATIC_DRAW);
//	
//
//	glBindBuffer(GL_ARRAY_BUFFER, VBO);
//	glBufferData(GL_ARRAY_BUFFER, m_triangleVerticesRod.size() * sizeof(Vertex), m_triangleVerticesRod[0].position.data(), GL_STATIC_DRAW);
//	// vertex position
//	glEnableVertexAttribArray(0);
//	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (GLvoid*)0);
//	// vertex normal
//	glEnableVertexAttribArray(1);
//	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (GLvoid*)offsetof(Vertex, normal));
//	// vertex texture coords
//	glEnableVertexAttribArray(2);
//	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (GLvoid*)offsetof(Vertex, texCoord));
//
//	glBindBuffer(GL_ARRAY_BUFFER, 0);
//	glBindVertexArray(0);
//
//	std::cout << sizeof(Vertex) <<std::endl;
//}
//
//void Bezier::DrawRod(Camera& camera)
//{
//	Eigen::Matrix4f mvp = camera.MVP * m_model.matrix();
//	glUniformMatrix4fv(m_mvpID, 1, GL_FALSE, mvp.data());
//	Eigen::Matrix4f modelview = camera.view * m_model.matrix();
//	glUniformMatrix4fv(m_mvID, 1, GL_FALSE, modelview.data());
//	Eigen::Matrix4f normalMatrix = (modelview.inverse()).transpose();
//	glUniformMatrix4fv(m_normalID, 1, GL_FALSE, normalMatrix.data());
//
//	glUniform4fv(m_colorID, 1, m_color.data());
//
//	Eigen::Vector4f lightPos(10.0, 10.0, 10.0, 1.0);
//	Eigen::Vector4f l = camera.view * lightPos;
//	//Eigen::Vector3f lightEye(l[0],l[1],l[2]);
//	Eigen::Vector3f lightEye = Eigen::Vector3f(l[0],l[1],l[2]) / l[3];
//	glUniform3fv(m_lightID, 1, lightEye.data());
//
//	glBindVertexArray(m_VAO_Rod);
//	glDrawArrays(GL_TRIANGLES, 0, m_triangleVerticesRod.size());
//	//glDrawElements(GL_TRIANGLES, m_triangleIndicesRod.size(), GL_UNSIGNED_INT, 0);
//	glBindVertexArray(0);
//}
