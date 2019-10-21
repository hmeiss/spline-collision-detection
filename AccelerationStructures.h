#ifndef ACCELERATION_STRUCTURES_H
#define ACCELERATION_STRUCTURES_H

#include "CatmullRom.h"


struct AABB
{
	Eigen::Vector3f min;
	Eigen::Vector3f max;
};

int TestAABBs(AABB& a, AABB& b);

int TestAABBs(AABB a, AABB b, const Eigen::Affine3f& ma, const Eigen::Affine3f& mb);

struct Sphere
{
	Eigen::Vector3f pos;
	float r;
};

int TestSpheres(Sphere a, Sphere b, const Eigen::Affine3f& ma, const Eigen::Affine3f& mb);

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
	Sphere bv;
	TYPE type;
	int numObjects;
	ObjectBVH* object;
};




#endif
