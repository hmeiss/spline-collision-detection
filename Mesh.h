#ifndef MESH_H
#define MESH_H

#include <Eigen/Dense>

struct Vertex
{
	Eigen::Vector3f position;
	Eigen::Vector3f normal;
	Eigen::Vector2f texCoord;
};

class Mesh
{
	public:
		std::vector<Vertex> vertices;
		
		Mesh();
};

#endif
