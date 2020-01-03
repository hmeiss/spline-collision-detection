#ifndef CATMULLROM_H
#define CATMULLROM_H

#include <string>
#include <vector>
#include <Eigen/Dense>
//#include <GL/glew.h>

//#include "Camera.h"
//#include "Circle.h"
//#include "NewtonSolver.h"
//#include "SplineHelper.h"
//#include "Mesh.h"
//#include "BoundingVolumes.h"

class CatmullRom
{
public:
  //CatmullRom(std::vector<Eigen::Vector3f> controlPoints);
  //~CatmullRom();

	//std::vector<Eigen::Vector3f> m_controlPoints;

	//GLuint m_VAO_Line;
	//GLuint m_VAO_Rod;
	//GLuint m_VBO_Rod[2];
	//GLuint m_mvpID;
	//GLuint m_mvID;
	//GLuint m_normalID;
	//GLuint m_colorID;
	//GLuint m_lightID;

	//unsigned int m_vertexBufferSize;

	//Line m_line;

	//Eigen::Affine3f m_model;
	//Eigen::Vector4f m_color;

	//std::vector<Eigen::Vector3f>& m_splinePoints;

	//int m_nSegments;
	//float m_alpha;

	//std::vector<Eigen::Vector3f> m_trianglePositionsRod;
	//std::vector<Eigen::Vector3f> m_triangleNormalsRod;
	//std::vector<unsigned int> m_triangleIndicesRod;
	//std::vector<Vertex> m_triangleVerticesRod;

	//void SetRodRadius(float radius);
	//float m_radiusRod;
	//Circle m_circle {1.0f};

	////Eigen::Vector3f operator()(float t);
	//unsigned int AddUniqueElement(std::vector<Eigen::Vector3f>& vertices, 
	//		std::vector<Eigen::Vector3f>& normals, 
	//		Eigen::Vector3f& e);
	//unsigned int AddUniqueElement(std::vector<Vertex>& vertices,
	//	Vertex& e);

	//void Evaluate(Eigen::Vector3f P0, Eigen::Vector3f P1, Eigen::Vector3f P2, Eigen::Vector3f P3);
	//void CalculateSegment(int segmentN, std::vector<Eigen::Vector3f>& splinePoints);
	//void CalculateAllBoundingSpheres(std::vector<Sphere>& spheres);

	//void InterpolateSpline();
	//void BufferSpline();
	//void DrawSpline(Camera& camera);

	//void InterpolateRod();
	//void BufferRod();
	//void CreateBufferRod();
	//void DrawRod(Camera& camera);

	static float GetT(float t, float alpha, Eigen::Vector3f p0, Eigen::Vector3f p1);
	static void Evaluate(std::vector<Eigen::Vector3f>& controlPoints,
		std::vector<Eigen::Vector3f>& splinePoints, int nSegments, float alpha);
};

#endif
