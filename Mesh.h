#ifndef MESH_H
#define MESH_H

#include <vector>
#include <Eigen/Dense>
#include "Camera.h"

struct Vertex
{
	Eigen::Vector3f position;
	Eigen::Vector3f normal;
	Eigen::Vector2f texCoord;
};

class Mesh
{
public:
	std::vector<Vertex> m_vertices;
	Eigen::Affine3f m_model;
	Eigen::Vector4f m_color;

	GLuint m_VAO;
	GLuint m_mvpID;
	GLuint m_mvID;
	GLuint m_normalID;
	GLuint m_colorID;
	GLuint m_lightID;

	Mesh();
	void Buffer();
	void Draw(Camera& camera);
};

class Line
{
public:
	std::vector<Eigen::Vector3f> m_positions;
	int m_maxVertices;

	GLuint m_VAO_Line;
	GLuint m_VBO;
	GLuint m_mvpID;
	GLuint m_colorID;

	Eigen::Affine3f m_model;
	Eigen::Vector4f m_color;

	Line(int maxVertices = 30, std::vector<Eigen::Vector3f> positions = {});

	//void BufferLine();
	void Draw(Camera& camera);
};


void GenerateSphereMesh(Mesh& mesh, float radius, int sectorCount, int stackCount);

#endif
