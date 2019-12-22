#ifndef BEZIER_H
#define BEZIER_H

#include <string>
#include <vector>
#include <Eigen/Dense>
//#include <GL/glew.h>

//#include "Camera.h"
//#include "Circle.h"
//#include "NewtonSolver.h"
//#include "SplineHelper.h"
//#include "Mesh.h"
//
//class Bezier
//{
//public:
//  Bezier(Eigen::Vector3f p0, Eigen::Vector3f p1, Eigen::Vector3f p2, Eigen::Vector3f p3);
//  ~Bezier();
//
//
//	Eigen::Vector3f m_p0;
// 	Eigen::Vector3f m_p1;
// 	Eigen::Vector3f m_p2;
// 	Eigen::Vector3f m_p3;
//
//	GLuint m_VAO_Line;
//	GLuint m_VAO_Rod;
//	GLuint m_mvpID;
//	GLuint m_mvID;
//	GLuint m_normalID;
//	GLuint m_colorID;
//	GLuint m_lightID;
//
//	Eigen::Affine3f m_model;
//	Eigen::Vector4f m_color;
//
//	std::vector<Eigen::Vector3f> m_splinePoints;
//	int m_nSegments;
//
//	std::vector<Eigen::Vector3f> m_trianglePositionsRod;
//	std::vector<Eigen::Vector3f> m_triangleNormalsRod;
//	std::vector<unsigned int> m_triangleIndicesRod;
//	std::vector<Vertex> m_triangleVerticesRod;
//	float m_radiusRod;
//
//	Eigen::Vector3f operator()(float t);
//	unsigned int AddUniqueElement(std::vector<Eigen::Vector3f>& vertices, 
//			std::vector<Eigen::Vector3f>& normals, 
//			Eigen::Vector3f& e);
//
//	void InterpolateSpline();
//	void BufferSpline();
//	void DrawSpline(Camera& camera);
//
//	void InterpolateRod();
//	void BufferRod();
//	void DrawRod(Camera& camera);
//};

#endif
