#include "AccelerationStructures.h"


int TestAABBs(AABB& a, AABB& b)
{
	// Exit with no intersection if separated along an axis
	if (a.max[0] < b.min[0] || a.min[0] > b.max[0]) return 0;
	if (a.max[1] < b.min[1] || a.min[1] > b.max[1]) return 0;
	if (a.max[2] < b.min[2] || a.min[2] > b.max[2]) return 0;
	// Overlapping on all axes means AABBs are intersecting
	return 1;
}

int TestAABBs(AABB a, AABB b, const Eigen::Affine3f& ma, const Eigen::Affine3f& mb)
{
	a.min = ma * a.min;
	a.max = ma * a.max;
	b.min = mb * b.min;
	b.max = mb * b.max;
	// Exit with no intersection if separated along an axis
	if (a.max[0] < b.min[0] || a.min[0] > b.max[0]) return 0;
	if (a.max[1] < b.min[1] || a.min[1] > b.max[1]) return 0;
	if (a.max[2] < b.min[2] || a.min[2] > b.max[2]) return 0;
	// Overlapping on all axes means AABBs are intersecting
	return 1;
}

int TestSpheres(Sphere a, Sphere b, const Eigen::Affine3f& ma, const Eigen::Affine3f& mb)
{
	a.pos = ma * a.pos;
	b.pos = mb * b.pos;
	float dist2 = (a.pos-b.pos).squaredNorm();
	float radiusSum = a.r + b.r;
	return dist2 <= radiusSum * radiusSum;
}

int ComputeHashBucketIndex(Cell cellPos)
{
	const int h1 = 0x8da6b343; // Large multiplicative constants;
	const int h2 = 0xd8163841; // here arbitrarily chosen primes
	const int h3 = 0xcb1ab31f;
	int n = h1 * cellPos.x + h2 * cellPos.y + h3 * cellPos.z;
	n = n % NUM_BUCKETS;
	if (n < 0) n += NUM_BUCKETS;
	return n;
}
