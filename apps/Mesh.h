#ifndef MESH_H
#define MESH_H

#include <vector>
#include <Eigen/Dense>
#include "Camera.h"
#include "BoundingVolumes.h"
#include "AccelerationStructures.h"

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
	std::vector<unsigned int> m_indices;
	Eigen::Affine3f m_model {Eigen::Affine3f::Identity()};
	Eigen::Vector4f m_color = {Eigen::Vector4f(1.f,0.f,0.f,1.f)};

	GLuint m_VAO {0};
	GLuint m_VBOs[2] = {0,0};
	GLuint m_mvpID {0};
	GLuint m_mvID {0};
	GLuint m_normalID {0};
	GLuint m_colorID {0};
	GLuint m_lightID {0};

	GLenum m_primitiveMode = GL_TRIANGLES;

	unsigned int m_vertexBufferSize {0};

	//Mesh();
	void Buffer();
	void CreateBuffer();
	void Draw(Camera& camera);
};

class Line
{
public:
	std::vector<Eigen::Vector3f> m_vertices;
	int m_maxVertices;

	GLuint m_VAO;
	GLuint m_VBO;
	GLuint m_mvpID;
	GLuint m_colorID;

	GLenum m_primitiveMode;

	unsigned int m_vertexBufferSize;

	Eigen::Affine3f m_model;
	Eigen::Vector4f m_color;

	Line(int maxVertices = 30, std::vector<Eigen::Vector3f> vertices = {});

	//void BufferLine();
	void Buffer();
	void CreateBuffer();
	void Draw(Camera& camera);
};


void GenerateSphereMesh(Mesh& mesh, float radius, int sectorCount, int stackCount);
void GenerateAABBMesh(Mesh& mesh, const AABB& aabb);

void GenerateAABBFromLeavesV7(std::vector<NodeV7*> leaves, std::vector<Mesh>& meshes);
void GenerateAABBFromTreeV7(NodeV7* root, std::vector<Mesh>& meshes);


#endif
