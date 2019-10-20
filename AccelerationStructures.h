#ifndef ACCELERATION_STRUCTURES_H
#define ACCELERATION_STRUCTURES_H

#include "CatmullRom.h"


struct AABB
{
	Eigen::Vector3f min;
	Eigen::Vector3f max;
}

int TestAABBs(AABB& a, AABB& b);

int TestAABBs(AABB a, AABB b, const Eigen::Affine3f& ma, const Eigen::Affine3f& mb);

struct Sphere
{
	Eigen::Vector3f pos;
	float r;
}

int TestSpheres(Sphere a, Sphere b, const Eigen::Affine3f& ma, const Eigen::Affine3f& mb);

struct Cell
{
	Cell(int px, int py, int pz);
	int x, y, z;
}

struct Object
{
	Object* pNextObject;
	Eigen::Vector3f pos;
	float radius;
	int bucket;
	CatmullRom spline;
}

struct UniformGrid
{
	int Object* objectBucket[NUM_BUCKETS];
}

#define NUM_BUCKETS 1024

int ComputeHashBucketIndex(Cell cellPos)
{
	const int32 h1 = 0x8da6b343; // Large multiplicative constants;
	const int32 h2 = 0xd8163841; // here arbitrarily chosen primes
	const int32 h3 = 0xcb1ab31f;
	int n = h1 * cellPos.x + h2 * cellPos.y + h3 * cellPos.z;
	n = n % NUM_BUCKETS;
	if (n < 0) n += NUM_BUCKETS;
	return n;
}


#endif
