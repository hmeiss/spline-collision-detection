#ifndef ACCELERATION_STRUCTURES_H
#define ACCELERATION_STRUCTURES_H

#include "CatmullRom.h"
#include "BoundingVolumes.h"



#define NUM_BUCKETS 1024

struct Cell
{
	Cell(int px, int py, int pz);
	int x, y, z;
};

struct Object
{
	Object* pNextObject;
	Eigen::Vector3f pos;
	float radius;
	int bucket;
	CatmullRom* spline;
};

struct UniformGrid
{
	Object* objectBucket[NUM_BUCKETS];
};

int ComputeHashBucketIndex(Cell cellPos);

typedef enum {NODE, LEAF} TYPE;

struct ObjectBVH
{
	CatmullRom* spline;
};

struct Node
{
	TYPE type;
	Node* left;
	Node* right;
	Sphere bv;
	std::vector<Eigen::Vector3f> controlPoints;
	
	//CatmullRom* object;
};

void ConstructLeavesCatmullRom(CatmullRom& spline, std::vector<*Node>& leaves)
{
	Node* nodes = new Node[m_controlPoints.size() - 3];

	for (int i=0; i<m_controlPoints.size()-3; i++)
	{
		Eigen::Vector3f p0,p1,p2,p3;
		p0 = m_controlPoints[i];
		p1 = m_controlPoints[i+1];
		p2 = m_controlPoints[i+2];
		p3 = m_controlPoints[i+3];

		nodes[i].controlPoints.push_back(p0);
		nodes[i].controlPoints.push_back(p1);
		nodes[i].controlPoints.push_back(p2);
		nodes[i].controlPoints.push_back(p3);

		nodes[i].type = LEAF;
		nodes[i].left = NULL;
		nodes[i].right = NULL;

		Eigen::Vector3f h = (p2-p1) * 0.5;
		nodes[i].bv.pos = h + p1;
		nodes[i].bv.r = h.norm();

		leaves.push_back(nodes[i]);
	}
}


Node* BottomUpBVTree(std::vector<Sphere> spheres)
{
	Node* pNodes = new Node[spheres.size()];

	for (int i=0;i<spheres.size();i++)
	{
		pNodes[i].type = LEAF;
		pNodes[i].object = 
		
	}
	while (numObjects > 1)
	{


	}
}


#endif
