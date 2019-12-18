#ifndef ACCELERATION_STRUCTURES_H
#define ACCELERATION_STRUCTURES_H

#include "CatmullRom.h"
#include "BoundingVolumes.h"
#include "SplineCollDet.h"
#include "RodSurface.h"
#include <thread>
#include "ThreadPool.h"
#include <mutex>



#define EPSILON 0.000001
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
	std::vector<Eigen::Vector3f> splinePoints;
	float r0,r1;
	float radiusRod;
	float controlRadi[4];
	
	SplineModel* splineModel;
	unsigned int startCPIndex;
	std::vector<std::vector<std::pair<Eigen::Vector3f,Eigen::Vector3f>>> radiusLines;

	RodSurface* rodSurface;
	
	//CatmullRom* object;
};

struct NodeV6
{
	TYPE type;
	NodeV6* left;
	NodeV6* right;
	Sphere bv;
	std::vector<Eigen::Vector3f> controlPoints;
	std::vector<Eigen::Vector3f> splinePoints;
	float radiusRod;
	//float controlRadi[4];
	
	SplineModelV6* splineModel;
	unsigned int startCPIndex;
	std::vector<std::vector<std::pair<Eigen::Vector3f,Eigen::Vector3f>>> radiusLines;

	RodSurfaceV6* rodSurface;
};

struct NodeV7
{
	TYPE type;
	NodeV7* left;
	NodeV7* right;
	AABB bv;
	std::vector<Eigen::Vector3f> controlPoints;
	std::vector<Eigen::Vector3f> splinePoints;
	float radiusRod;
	//float controlRadi[4];
	
	SplineModelV6* splineModel;
	unsigned int startCPIndex;
	std::vector<std::vector<std::pair<Eigen::Vector3f,Eigen::Vector3f>>> radiusLines;

	RodSurfaceV6* rodSurface;
};

struct CollisionResult
{
	std::vector<Eigen::Vector3f> linePoints;
	std::unordered_map<Eigen::Vector3f*, std::pair<float, Eigen::Vector3f*>> map;
	std::unordered_map<Eigen::Vector3f*, float> posRadius;

	std::unordered_map<Eigen::Vector3f*, std::vector<std::pair<Eigen::Vector3f, Eigen::Vector3f>>> colonRadiiMap;

	float subRadius;
	float endoRadius;

	std::mutex mutex;
	ThreadPool pool {8};
	//thread_pool pool;	

	std::unordered_map<NodeV7*, std::vector<NodeV7*>> pairsToBeSampled;
	void SetLeavesEndo(const std::vector<NodeV7*>& nodes);
	void DistPairsSampleInParallel();
	void DistPairsSampleInParallelHelp(const unsigned int begin, const unsigned int end, const unsigned size);

	std::vector<Eigen::Vector3f>& CalcCollisionPoints();
	std::vector<Eigen::Vector3f>& CalcCollisionPointsCircle();
	std::vector<Eigen::Vector3f>& CalcCollisionPointsBilinear();
};

void SphereEnclosingSpheres(Sphere s0, Sphere s1, Sphere& s);
void AABBEnclosingAABBs(const AABB& a0, const AABB& a1, AABB& a);
void CalculateAABBMinMax(const std::vector<const std::vector<Eigen::Vector3f>*>& points,
		Eigen::Vector3f& min, Eigen::Vector3f& max);

// Spline - Spline (catmull)
void ConstructLeavesCatmullRom(CatmullRom& spline, std::vector<Node*>& leaves);
Node* BottomUpBVTree(std::vector<Node*>& leaves);
void BVHCollision(Node* a, Node* b, CollisionResult& result);
void GenerateSphereFromTree(Node* root, std::vector<Mesh>& meshes);
void GenerateSphereFromLeaves(std::vector<Node*> leaves, std::vector<Mesh>& meshes);

// Spline (catmull) - Circle surface
void ConstructLeavesCircleSurface(RodSurface& rodSurface, std::vector<Node*>& leaves);
void BVHCollisionCircleSurface(Node* a, Node* b, CollisionResult& result);
void LinearInterpolateRadiusAndHash(float* controlRadi, std::vector<Eigen::Vector3f>& splinePoints,
		int nSegments, std::unordered_map<Eigen::Vector3f*, float>& posRadius);

// Spline (catmull) - Bilinear surface
void ConstructLeavesBilinearSurface(RodSurface& rodSurface, std::vector<Node*>& leaves);
void BVHCollisionBilinearSurface(Node* a, Node* b, CollisionResult& result);
void LinearInterpolateRadiusBilinear(const SplineModel* splineModel, const unsigned int startCPIndex,
	std::unordered_map<Eigen::Vector3f*, std::vector<std::pair<Eigen::Vector3f,Eigen::Vector3f>>>& colonRadiiMap,
	std::vector<Eigen::Vector3f>& splinePoints, const unsigned int nSegments);


NodeV6* BottomUpBVTreeV6(std::vector<NodeV6*>& leaves);
void ConstructLeavesBilinearSurfaceV6(RodSurfaceV6& rodSurface, std::vector<NodeV6*>& leaves);
void BVHCollisionBilinearSurfaceV6(NodeV6* a, NodeV6* b, CollisionResult& result);
void LinearInterpolateRadiusBilinearV6(const SplineModelV6* splineModel, const unsigned int startCPIndex,
	std::unordered_map<Eigen::Vector3f*, std::vector<std::pair<Eigen::Vector3f,Eigen::Vector3f>>>& colonRadiiMap,
	std::vector<Eigen::Vector3f>& splinePoints, const unsigned int nSegments);
void GenerateSphereFromLeavesV6(std::vector<NodeV6*> leaves, std::vector<Mesh>& meshes);
void GenerateSphereFromTreeV6(NodeV6* root, std::vector<Mesh>& meshes);


NodeV7* BottomUpBVTreeV7(std::vector<NodeV7*>& leaves);
void ConstructLeavesBilinearSurfaceV7(RodSurfaceV6& rodSurface, std::vector<NodeV7*>& leaves);
void BVHCollisionBilinearSurfaceV7(NodeV7* a, NodeV7* b, CollisionResult& result);
void LinearInterpolateRadiusBilinearV7(const SplineModelV6* splineModel, const unsigned int startCPIndex,
	std::unordered_map<Eigen::Vector3f*, std::vector<std::pair<Eigen::Vector3f,Eigen::Vector3f>>>& colonRadiiMap,
	std::vector<Eigen::Vector3f>& splinePoints, const unsigned int nSegments);
void GenerateAABBFromLeavesV7(std::vector<NodeV7*> leaves, std::vector<Mesh>& meshes);
void GenerateAABBFromTreeV7(NodeV7* root, std::vector<Mesh>& meshes);
void BVHCollisionBilinearSurfaceParallelV7(NodeV7* a, NodeV7* b, CollisionResult& result);


void MostSeparatedPointsOnAABB(int& min, int&max, std::vector<Eigen::Vector3f>& pt);
void SphereFromDistantPoints(Sphere &s, std::vector<Eigen::Vector3f>& pt);
void SphereOfSphereAndPt(Sphere &s, Eigen::Vector3f &p);
void RitterSphere(Sphere &s, std::vector<Eigen::Vector3f>& pt);




#endif
