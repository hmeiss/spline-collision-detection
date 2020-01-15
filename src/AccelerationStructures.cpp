#include "AccelerationStructures.h"
#include <iostream>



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

void SphereEnclosingSpheres(Sphere s0, Sphere s1, Sphere& s)
{
	Eigen::Vector3f d = s1.pos - s0.pos;
	float dist2 = d.squaredNorm();
	float sr = s1.r - s0.r;
	if (sr*sr >= dist2)
	{
		if (s1.r >= s0.r)
			s = s1;
		else
			s = s0;
	}
	else
	{
		float dist = std::sqrt(dist2);
		s.r = (dist + s0.r + s1.r) * 0.5f;
		s.pos = s0.pos;
		if (dist > EPSILON)
			s.pos += ((s.r - s0.r) / dist) * d;
	}
}

void AABBEnclosingAABBs(const AABB& a0, const AABB& a1, AABB& a)
{
	a.min[0] = std::min(a0.min[0], a1.min[0]);
	a.min[1] = std::min(a0.min[1], a1.min[1]);
	a.min[2] = std::min(a0.min[2], a1.min[2]);
	a.max[0] = std::max(a0.max[0], a1.max[0]);
	a.max[1] = std::max(a0.max[1], a1.max[1]);
	a.max[2] = std::max(a0.max[2], a1.max[2]);
}

std::vector<Eigen::Vector3f>& CollisionResult::CalcCollisionPoints()
{
	linePoints.clear();
	float d2 = subRadius * subRadius;
	for (auto it=map.begin();it!=map.end();it++)
	{
		if (it->second.first > d2)
		{
			linePoints.push_back(*(it->first));
			linePoints.push_back(*(it->second.second));
		}
	}
	return linePoints;
}

std::vector<Eigen::Vector3f>& CollisionResult::CalcCollisionPointsCircle()
{
	linePoints.clear();
	//float d2 = subRadius * subRadius;
	// iterate Endo->Colon points
	for (auto it=map.begin();it!=map.end();it++)
	{
		float d2 = endoRadius - posRadius[it->second.second];
		//std::cout << "found" << std::endl;
		//float d2 = endoRadius - 0.05f;
		//float d2 = endoRadius - search->second; 
		d2 = d2 * d2;
		//if (it->second.first < d2)
		if (it->second.first > d2)
		{
			linePoints.push_back(*(it->first));
			linePoints.push_back(*(it->second.second));
		}
		//else
		//	std::cout << "not found" << std::endl;
	}
	//std::cout << "map size: " << map.size() << std::endl;
	//std::cout << "d2: " << endoRadius << std::endl;
	return linePoints;
}

std::vector<Eigen::Vector3f>& CollisionResult::CalcCollisionPointsBilinear()
{
	//linePoints.clear();
	//float d2 = subRadius * subRadius;
	// iterate Endo->Colon points
	
	//DistSampleBilinearCPU(a->splinePoints, a->radiusRod, b->radiusLines, result.linePoints);
	const float radius2 = endoRadius * endoRadius;
	auto it = map.begin();
	const unsigned int circleSegments = colonRadiiMap[it->second.second].size();
	for ( ;it!=map.end();it++)
	{
		std::vector<std::pair<Eigen::Vector3f,Eigen::Vector3f>>& radiusLines = colonRadiiMap[it->second.second];
		for (unsigned int j=0; j<circleSegments; j++)
		{
			//const float dist = DistancePointLineSquared(radiusLines[i][j].first, radiusLines[i][j].second, splinePoints[i]);
			const Eigen::Vector3f& v = radiusLines[j].second - radiusLines[j].first;
			const Eigen::Vector3f& w = *(it->first) - radiusLines[j].first;
			float c1,c2;
			Eigen::Vector3f Pb (1,1,1);
			float dist;
			const Eigen::Vector3f* shortestPointToLine;
			if ( (c1 = w.dot(v)) <= 0.0f )
			{
				dist = (*(it->first)-radiusLines[j].first).squaredNorm();
				shortestPointToLine = &radiusLines[j].first; 
			}	
			else if ( (c2 = v.dot(v)) <= c1 )
			{
				//return (p-lineP1).squaredNorm();
				dist = (*(it->first)-radiusLines[j].second).squaredNorm(); 
				shortestPointToLine = &radiusLines[j].second; 
			}
			else
			{
				const float b = c1 / c2;
				Pb = radiusLines[j].first + b*v;
				dist = (*(it->first)-Pb).squaredNorm();
				shortestPointToLine = &Pb;
			}

			if (dist < radius2) // Collision
			//if (dist < radiusRod) // Collision
			{
				linePoints.push_back(*(it->first));
				linePoints.push_back(*shortestPointToLine);
			}
		}
	}
	//const unsigned int splineSegments = splinePoints.size();
	//for (unsigned int i=0; i<splineSegments; i++)
	//{
	//}
	//std::cout << "map size: " << map.size() << std::endl;
	//std::cout << "d2: " << endoRadius << std::endl;
	return linePoints;
}

void CollisionResult::SetLeavesEndo(const std::vector<NodeV7*>& nodes)
{
	const size_t size = nodes.size();
	pairsToBeSampled.reserve(size);

	for (size_t i=0;i<size;i++)
		pairsToBeSampled[nodes[i]] = std::vector<NodeV7*>();
}

void CollisionResult::DistPairsSampleInParallel()
{
	std::vector<std::thread> v;
	v.reserve(pairsToBeSampled.size());
	//std::cout << pairsToBeSampled.size() << std::endl;
		//DistSampleCPU(a->splinePoints, b->splinePoints, a->radiusRod, result.map); 
	//for (auto it=pairsToBeSampled.begin();it!=pairsToBeSampled.end();it++)
	//	v.emplace_back(&CollisionResult::DistPairsSampleInParallelHelp, this, std::ref(it->first), std::ref(it->second));
	const size_t size = pairsToBeSampled.size();
	//auto result = 
	//pool.enqueue(&CollisionResult::DistPairsSampleInParallelHelp, 0, 0,0);
	//auto re1 = pool.enqueue([=] () {DistPairsSampleInParallelHelp(0,size/2,size);});
	//auto re2 = pool.enqueue([=] () {DistPairsSampleInParallelHelp(size/2,size,size);});

	auto re1 = pool.enqueue([=] () {DistPairsSampleInParallelHelp(0,size/4,size);});
	auto re2 = pool.enqueue([=] () {DistPairsSampleInParallelHelp(size/4,2*size/4,size);});
	auto re3 = pool.enqueue([=] () {DistPairsSampleInParallelHelp(2*size/4,3*size/4,size);});
	auto re4 = pool.enqueue([=] () {DistPairsSampleInParallelHelp(3*size/4,size,size);});

	//auto re1 = pool.enqueue_task([=] () {DistPairsSampleInParallelHelp(0,size/4,size);});
	//auto re2 = pool.enqueue_task([=] () {DistPairsSampleInParallelHelp(size/4,2*size/4,size);});
	//auto re3 = pool.enqueue_task([=] () {DistPairsSampleInParallelHelp(2*size/4,3*size/4,size);});
	//auto re4 = pool.enqueue_task([=] () {DistPairsSampleInParallelHelp(3*size/4,size,size);});
	//v.emplace_back(&CollisionResult::DistPairsSampleInParallelHelp, this, 0, size/2, size);
	//v.emplace_back(&CollisionResult::DistPairsSampleInParallelHelp, this, size/2, size, size);
	//for (std::thread& t : v)
	//	t.join();	
	re1.get();
	re2.get();
	re3.get();
	re4.get();

}

void CollisionResult::DistPairsSampleInParallelHelp(const unsigned int begin, const unsigned int end, const unsigned size)
{
	//for (NodeV7* bb : b)
	//std::cout << pairsToBeSampled.size() << std::endl;
	
	auto it=pairsToBeSampled.begin();
	std::advance(it, begin);
	for (unsigned int i=begin; i<end; i++)
	{
		for (NodeV7* b : it->second)
			DistSampleCPUParallel(it->first->splinePoints, b->splinePoints, map, mutex); 
		++it;
	}
	//for (auto it=pairsToBeSampled.begin();it!=pairsToBeSampled.end();it++)
	
}

//void CollisionResult::FilterCollisionPoints()
//{
//	for (int i=0; i<linePoints.size(); i++)
//	{
//		for (int j=0; j<linePoints.size(); j++)
//		{
//			if (i != j)
//			{
//
//			}
//		}
//	}
//}

//void ConstructLeavesCatmullRom(CatmullRom& spline, std::vector<Node*>& leaves)
//{
//	Node* nodes = new Node[spline.m_controlPoints.size() - 3];
//
//	for (int i=0; i<spline.m_controlPoints.size()-3; i++)
//	{
//		Eigen::Vector3f p0,p1,p2,p3;
//		//p0 = spline.m_model * spline.m_controlPoints[i];
//		//p1 = spline.m_model * spline.m_controlPoints[i+1];
//		//p2 = spline.m_model * spline.m_controlPoints[i+2];
//		//p3 = spline.m_model * spline.m_controlPoints[i+3];
//		p0 = spline.m_controlPoints[i];
//		p1 = spline.m_controlPoints[i+1];
//		p2 = spline.m_controlPoints[i+2];
//		p3 = spline.m_controlPoints[i+3];
//
//		nodes[i].controlPoints.push_back(p0);
//		nodes[i].controlPoints.push_back(p1);
//		nodes[i].controlPoints.push_back(p2);
//		nodes[i].controlPoints.push_back(p3);
//		nodes[i].radiusRod = spline.m_radiusRod;
//
//		nodes[i].type = LEAF;
//		nodes[i].left = NULL;
//		nodes[i].right = NULL;
//
//		Eigen::Vector3f h = (p2-p1) * 0.5;
//		nodes[i].bv.pos = h + p1;
//		nodes[i].bv.r = h.norm();
//
//		leaves.push_back(&nodes[i]);
//	}
//}

//Node* BottomUpBVTree(std::vector<Node*>& leaves)
//{
//	int numObjects = leaves.size();
//	bool left = true;
//	int li = 0;
//	int ri = numObjects - 1;
//
//	std::vector<Node*>* tmp1 = new std::vector<Node*>;
//	std::vector<Node*>* tmp2 = new std::vector<Node*>;
//	tmp1->reserve(leaves.size());
//	tmp2->reserve(leaves.size());
//	*tmp1 = leaves;
//	while (numObjects > 1)
//	{
//		for (int i=0; i<tmp1->size();i+=2)
//		{
//			if (i+1 < tmp1->size())
//			{
//				Node* newPair = new Node;
//				newPair->type = NODE;
//				newPair->left = (*tmp1)[i];
//				newPair->right = (*tmp1)[i+1];
//				SphereEnclosingSpheres((*tmp1)[i]->bv, (*tmp1)[i+1]->bv, newPair->bv);
//				tmp2->push_back(newPair);
//			}
//			else
//			{
//				tmp2->push_back((*tmp1)[i]);
//			}
//		}
//		numObjects = tmp2->size();
//		std::vector<Node*>* x = tmp1;
//		tmp1 = tmp2;
//		tmp2 = x;
//		tmp2->clear();
//		//while (li < numObjects / 2)
//		//{
//		//	newPair->left = leaves[li];
//		//	newPair->right = leaves[li+1];
//		//	SphereEnclosingSpheres(leaves[li]->bv, leaves[li+1]->bv, newPair->bv);
//		//	leaves[li+1] = newPair;
//		//	li++;
//		//}
//	}
//	// At the end both "pointers" (li,ri) point at the same index
//	
//	Node* ret = (*tmp1)[0];
//	delete tmp1;
//	delete tmp2;
//
//	return ret;
//}


//NodeV6* BottomUpBVTreeV6(std::vector<NodeV6*>& leaves)
//{
//	int numObjects = leaves.size();
//	bool left = true;
//	int li = 0;
//	int ri = numObjects - 1;
//
//	std::vector<NodeV6*>* tmp1 = new std::vector<NodeV6*>;
//	std::vector<NodeV6*>* tmp2 = new std::vector<NodeV6*>;
//	tmp1->reserve(leaves.size());
//	tmp2->reserve(leaves.size());
//	*tmp1 = leaves;
//	while (numObjects > 1)
//	{
//		for (int i=0; i<tmp1->size();i+=2)
//		{
//			if (i+1 < tmp1->size())
//			{
//				NodeV6* newPair = new NodeV6;
//				newPair->type = NODE;
//				newPair->left = (*tmp1)[i];
//				newPair->right = (*tmp1)[i+1];
//				SphereEnclosingSpheres((*tmp1)[i]->bv, (*tmp1)[i+1]->bv, newPair->bv);
//				tmp2->push_back(newPair);
//			}
//			else
//			{
//				tmp2->push_back((*tmp1)[i]);
//			}
//		}
//		numObjects = tmp2->size();
//		std::vector<NodeV6*>* x = tmp1;
//		tmp1 = tmp2;
//		tmp2 = x;
//		tmp2->clear();
//		//while (li < numObjects / 2)
//		//{
//		//	newPair->left = leaves[li];
//		//	newPair->right = leaves[li+1];
//		//	SphereEnclosingSpheres(leaves[li]->bv, leaves[li+1]->bv, newPair->bv);
//		//	leaves[li+1] = newPair;
//		//	li++;
//		//}
//	}
//	// At the end both "pointers" (li,ri) point at the same index
//	
//	NodeV6* ret = (*tmp1)[0];
//	delete tmp1;
//	delete tmp2;
//
//	return ret;
//}

NodeV7* SplineCollDet::BottomUpBVTreeV7(std::vector<NodeV7*>& leaves, std::vector<NodeV7>& nodes)
{
	int numObjects = leaves.size();
	//bool left = true;
	//int li = 0;
	//int ri = numObjects - 1;

	nodes.clear();
	nodes.resize(numObjects - 1);

	std::vector<NodeV7*>* tmp1 = &bvhBuild1;
	std::vector<NodeV7*>* tmp2 = &bvhBuild2;
	tmp1->clear();
	tmp2->clear();
	tmp1->reserve(leaves.size());
	tmp2->reserve(leaves.size());
	*tmp1 = leaves;
	unsigned int nodeCounter = 0;
	while (numObjects > 1)
	{
		for (int i=0; i<tmp1->size();i+=2)
		{
			if (i+1 < tmp1->size())
			{
				//NodeV7* newPair = new NodeV7;
				NodeV7& newPair = nodes[nodeCounter++];
				newPair.type = NODE;
				newPair.left = (*tmp1)[i];
				newPair.right = (*tmp1)[i+1];
				//SphereEnclosingSpheres((*tmp1)[i]->bv, (*tmp1)[i+1]->bv, newPair->bv);
				AABBEnclosingAABBs((*tmp1)[i]->bv, (*tmp1)[i+1]->bv, newPair.bv);
				tmp2->push_back(&newPair);
			}
			else
			{
				tmp2->push_back((*tmp1)[i]);
			}
		}
		numObjects = tmp2->size();
		std::vector<NodeV7*>* x = tmp1;
		tmp1 = tmp2;
		tmp2 = x;
		tmp2->clear();
		//while (li < numObjects / 2)
		//{
		//	newPair->left = leaves[li];
		//	newPair->right = leaves[li+1];
		//	SphereEnclosingSpheres(leaves[li]->bv, leaves[li+1]->bv, newPair->bv);
		//	leaves[li+1] = newPair;
		//	li++;
		//}
	}
	// At the end both "pointers" (li,ri) point at the same index
	
	NodeV7* ret = (*tmp1)[0];
	//delete tmp1;
	//delete tmp2;

	return ret;
}


//Node* BottomUpBVTree(std::vector<Node*>& leaves)
//{
//	int numObjects = leaves.size();
//	bool left = true;
//	int li = 0;
//	int ri = numObjects - 1;
//
//	while (numObjects > 1)
//	{
//		Node* newPair = new Node;
//		newPair->type = NODE;
//		if (left)
//		{
//			newPair->left = leaves[li];
//			newPair->right = leaves[li+1];
//			SphereEnclosingSpheres(leaves[li]->bv, leaves[li+1]->bv, newPair->bv);
//			leaves[li+1] = newPair;
//			li++;
//		}
//		else
//		{
//			newPair->left = leaves[ri];
//			newPair->right = leaves[ri-1];
//			SphereEnclosingSpheres(leaves[ri]->bv, leaves[ri-1]->bv, newPair->bv);  
//			leaves[ri-1] = newPair;
//			ri--;
//		}
//		numObjects--;
//		left = !left;
//	}
//	// At the end both "pointers" (li,ri) point at the same index
//	return leaves[li];
//}

//void BVHCollision(Node* a, Node* b, CollisionResult& result)
//{
//	if (!TestSpheres(a->bv,b->bv))
//		return;
//	if (a->type == LEAF && b->type == LEAF)
//	{
//		if (a->splinePoints.empty())
//			CatmullRom::Evaluate(a->controlPoints, a->splinePoints, 10, 1.0);
//		if (b->splinePoints.empty())
//			CatmullRom::Evaluate(b->controlPoints, b->splinePoints, 10, 1.0);
//		DistSampleCPU(a->splinePoints, b->splinePoints, a->radiusRod - b->radiusRod, result.map); 
//		//DistSampleCPU_old(a->splinePoints, b->splinePoints, a->radiusRod - b->radiusRod, result.linePoints); 
//		//std::cout << ": " << result.linePoints.size() << std::endl;
//	}
//	else
//	{
//		if (a->type == LEAF)
//		{
//			//if (b->left != NULL)
//				BVHCollision(a, b->left, result);
//			//if (b->right != NULL)
//				BVHCollision(a, b->right, result);
//		}
//		else
//		{
//			//if (a->left != NULL)
//				BVHCollision(a->left, b, result);
//			//if (a->right != NULL)
//				BVHCollision(a->right, b, result);
//		}
//	}
//}


//void GenerateSphereFromTree(Node* root, std::vector<Mesh>& meshes)
//{
//	if (root == NULL)
//	{
//		std::cout << "NULL should not happen" << std::endl;
//		return;
//	}
//	Mesh tmp;
//	meshes.push_back(tmp);
//	Mesh& mesh = meshes.back();
//	mesh.m_model = Eigen::Translation3f(root->bv.pos);
//	//mesh.m_model = Eigen::Translation3f(3,0,0);
//	GenerateSphereMesh(mesh, root->bv.r, 20, 20);
//	if (root->type == LEAF)
//	{
//		return;
//	}
//	GenerateSphereFromTree(root->left, meshes);
//	GenerateSphereFromTree(root->right, meshes);
//}
//
//
//void GenerateSphereFromTreeV6(NodeV6* root, std::vector<Mesh>& meshes)
//{
//	if (root == NULL)
//	{
//		std::cout << "NULL should not happen" << std::endl;
//		return;
//	}
//	Mesh tmp;
//	meshes.push_back(tmp);
//	Mesh& mesh = meshes.back();
//	mesh.m_model = Eigen::Translation3f(root->bv.pos);
//	//mesh.m_model = Eigen::Translation3f(3,0,0);
//	GenerateSphereMesh(mesh, root->bv.r, 20, 20);
//	if (root->type == LEAF)
//	{
//		return;
//	}
//	GenerateSphereFromTreeV6(root->left, meshes);
//	GenerateSphereFromTreeV6(root->right, meshes);
//}



//void GenerateSphereFromLeaves(std::vector<Node*> leaves, std::vector<Mesh>& meshes)
//{
//	for (Node* leaf : leaves)
//	{
//		Mesh tmp;
//		meshes.push_back(tmp);
//		Mesh& mesh = meshes.back();
//		mesh.m_model = Eigen::Translation3f(leaf->bv.pos);
//		//mesh.m_model = Eigen::Translation3f(5,0,0);
//		GenerateSphereMesh(mesh, leaf->bv.r, 20, 20);
//	}
//}
//
//void GenerateSphereFromLeavesV6(std::vector<NodeV6*> leaves, std::vector<Mesh>& meshes)
//{
//	for (NodeV6* leaf : leaves)
//	{
//		Mesh tmp;
//		meshes.push_back(tmp);
//		Mesh& mesh = meshes.back();
//		mesh.m_model = Eigen::Translation3f(leaf->bv.pos);
//		//mesh.m_model = Eigen::Translation3f(5,0,0);
//		GenerateSphereMesh(mesh, leaf->bv.r, 20, 20);
//	}
//}


// Compute indices to the two most separated points of the (up to) six points
// defining the AABB encompassing the point set. Return these as min and max.
void MostSeparatedPointsOnAABB(int &min, int &max, std::vector<Eigen::Vector3f>& pt)
{
	// First find most extreme points along principal axes
	int minx = 0, maxx = 0, miny = 0, maxy = 0, minz = 0, maxz = 0;
	for (int i = 1; i < pt.size(); i++) {
		if (pt[i][0] < pt[minx][0]) minx = i;
		if (pt[i][0] > pt[maxx][0]) maxx = i;
		if (pt[i][1] < pt[miny][1]) miny = i;
		if (pt[i][1] > pt[maxy][1]) maxy = i;
		if (pt[i][2] < pt[minz][2]) minz = i;
		if (pt[i][2] > pt[maxz][2]) maxz = i;
	}
	// Compute the squared distances for the three pairs of points
	float dist2x = (pt[maxx] - pt[minx]).dot(pt[maxx] - pt[minx]);
	float dist2y = (pt[maxy] - pt[miny]).dot(pt[maxy] - pt[miny]);
	float dist2z = (pt[maxz] - pt[minz]).dot(pt[maxz] - pt[minz]);
	// Pick the pair (min,max) of points most distant
	min = minx;
	max = maxx;
	if (dist2y > dist2x && dist2y > dist2z) {
		max = maxy;
		min = miny;
	}
	if (dist2z > dist2x && dist2z > dist2y) {
		max = maxz;
		min = minz;
	}
}

void SphereFromDistantPoints(Sphere &s, std::vector<Eigen::Vector3f>& pt)
{
	// Find the most separated point pair defining the encompassing AABB
	int min, max;
	MostSeparatedPointsOnAABB(min, max, pt);
	// Set up sphere to just encompass these two points
	s.pos = (pt[min] + pt[max]) * 0.5f;
	s.r = (pt[max] - s.pos).dot(pt[max] - s.pos);
	s.r = std::sqrt(s.r);
}

// Given Sphere s and Point p, update s (if needed) to just encompass p
void SphereOfSphereAndPt(Sphere &s, Eigen::Vector3f &p)
{
	// Compute squared distance between point and sphere center
	Eigen::Vector3f d = p - s.pos;
	float dist2 = d.dot(d);
	// Only update s if point p is outside it
	if (dist2 > s.r * s.r) {
		float dist = std::sqrt(dist2);
		float newRadius = (s.r + dist) * 0.5f;
		float k = (newRadius - s.r) / dist;
		s.r = newRadius;
		s.pos += d * k;
	}
}

void RitterSphere(Sphere &s, std::vector<Eigen::Vector3f>& pt)
{
	// Get sphere encompassing two approximately most distant points
	SphereFromDistantPoints(s, pt);
	// Grow sphere to include all points
	for (int i = 0; i < pt.size(); i++)
		SphereOfSphereAndPt(s, pt[i]);
}


//void ConstructLeavesCircleSurface(RodSurface& rodSurface, std::vector<Node*>& leaves)
//{
//	Node* nodes = new Node[rodSurface.m_spline.m_controlPoints.size() - 3];
//
//	int nCirclePoints = rodSurface.m_circle.m_circlePoints.size();
//
//	for (int i=0; i<rodSurface.m_spline.m_controlPoints.size()-3; i++)
//	{
//		Eigen::Vector3f p0,p1,p2,p3;
//		//p0 = spline.m_model * spline.m_controlPoints[i];
//		//p1 = spline.m_model * spline.m_controlPoints[i+1];
//		//p2 = spline.m_model * spline.m_controlPoints[i+2];
//		//p3 = spline.m_model * spline.m_controlPoints[i+3];
//		p0 = rodSurface.m_spline.m_controlPoints[i];
//		p1 = rodSurface.m_spline.m_controlPoints[i+1];
//		p2 = rodSurface.m_spline.m_controlPoints[i+2];
//		p3 = rodSurface.m_spline.m_controlPoints[i+3];
//
//		nodes[i].controlPoints.push_back(p0);
//		nodes[i].controlPoints.push_back(p1);
//		nodes[i].controlPoints.push_back(p2);
//		nodes[i].controlPoints.push_back(p3);
//		//nodes[i].radiusRod = spline.m_radiusRod;
//		nodes[i].radiusRod = 0;
//
//		nodes[i].type = LEAF;
//		nodes[i].left = NULL;
//		nodes[i].right = NULL;
//
//		Eigen::Vector3f h = (p2-p1) * 0.5;
//		nodes[i].bv.pos = h + p1;
//		//nodes[i].bv.pos = (p1+p2) * 0.5;
//		nodes[i].bv.r = h.norm();
//
//		// tmp/quick solution
//		nodes[i].rodSurface = &rodSurface;
//		nodes[i].controlRadi[0] = rodSurface.m_splineModel.controlRadii[i][0];
//		nodes[i].controlRadi[1] = rodSurface.m_splineModel.controlRadii[i+1][0];
//		nodes[i].controlRadi[2] = rodSurface.m_splineModel.controlRadii[i+2][0];
//		nodes[i].controlRadi[3] = rodSurface.m_splineModel.controlRadii[i+3][0];
//		//nodes[i].spline
//
//		//for (int j=0; j<nCirclePoints; j++)
//		//{
//		//	nodes[i].splinePoints.push_back(rodSurface.m_surface.m_mesh.m_vertices[(i+1) * nCirclePoints + j].position);
//		//	nodes[i].splinePoints.push_back(rodSurface.m_surface.m_mesh.m_vertices[(i+2) * nCirclePoints + j].position);
//		//}
//
//		//for (int j=1; j<nCirclePoints; j++)
//		//{
//		//	//nodes[i].splinePoints.push_back(rodSurface.m_surface.m_mesh.m_vertices[(i+1) * nCirclePoints + j].position);
//		//	//nodes[i].splinePoints.push_back(rodSurface.m_surface.m_mesh.m_vertices[(i+2) * nCirclePoints + j].position);
//
//		//	BilinearSurface::BilinearInterpolate(rodSurface.m_surface.m_mesh.m_vertices[(i+1) * nCirclePoints + j-1].position,
//		//		rodSurface.m_surface.m_mesh.m_vertices[(i+1) * nCirclePoints + j].position,
//		//		rodSurface.m_surface.m_mesh.m_vertices[(i+2) * nCirclePoints + j-1].position,
//		//		rodSurface.m_surface.m_mesh.m_vertices[(i+2) * nCirclePoints + j].position,
//		//		100.0f, 100.0f, nodes[i].splinePoints);
//		//}
//
//		leaves.push_back(&nodes[i]);
//	}
//}


//void ConstructLeavesBilinearSurface(RodSurface& rodSurface, std::vector<Node*>& leaves)
//{
//	Node* nodes = new Node[rodSurface.m_spline.m_controlPoints.size() - 3];
//
//	int nCirclePoints = rodSurface.m_circle.m_circlePoints.size();
//
//	for (int i=0; i<rodSurface.m_spline.m_controlPoints.size()-3; i++)
//	{
//		Eigen::Vector3f p0,p1,p2,p3;
//		//p0 = spline.m_model * spline.m_controlPoints[i];
//		//p1 = spline.m_model * spline.m_controlPoints[i+1];
//		//p2 = spline.m_model * spline.m_controlPoints[i+2];
//		//p3 = spline.m_model * spline.m_controlPoints[i+3];
//		p0 = rodSurface.m_spline.m_controlPoints[i];
//		p1 = rodSurface.m_spline.m_controlPoints[i+1];
//		p2 = rodSurface.m_spline.m_controlPoints[i+2];
//		p3 = rodSurface.m_spline.m_controlPoints[i+3];
//
//		nodes[i].controlPoints.push_back(p0);
//		nodes[i].controlPoints.push_back(p1);
//		nodes[i].controlPoints.push_back(p2);
//		nodes[i].controlPoints.push_back(p3);
//		//nodes[i].radiusRod = spline.m_radiusRod;
//		nodes[i].radiusRod = 0;
//
//		nodes[i].type = LEAF;
//		nodes[i].left = NULL;
//		nodes[i].right = NULL;
//
//		Eigen::Vector3f h = (p2-p1) * 0.5;
//		nodes[i].bv.pos = h + p1;
//		//nodes[i].bv.pos = (p1+p2) * 0.5;
//		nodes[i].bv.r = h.norm();
//
//		// tmp/quick solution
//		nodes[i].rodSurface = &rodSurface;
//		nodes[i].splineModel = &rodSurface.m_splineModel;
//		nodes[i].startCPIndex = i;
//		//nodes[i].controlRadi[0] = rodSurface.m_splineModel.controlRadii[i][0];
//		//nodes[i].controlRadi[1] = rodSurface.m_splineModel.controlRadii[i+1][0];
//		//nodes[i].controlRadi[2] = rodSurface.m_splineModel.controlRadii[i+2][0];
//		//nodes[i].controlRadi[3] = rodSurface.m_splineModel.controlRadii[i+3][0];
//		//nodes[i].spline
//
//		//for (int j=0; j<nCirclePoints; j++)
//		//{
//		//	nodes[i].splinePoints.push_back(rodSurface.m_surface.m_mesh.m_vertices[(i+1) * nCirclePoints + j].position);
//		//	nodes[i].splinePoints.push_back(rodSurface.m_surface.m_mesh.m_vertices[(i+2) * nCirclePoints + j].position);
//		//}
//
//		//for (int j=1; j<nCirclePoints; j++)
//		//{
//		//	//nodes[i].splinePoints.push_back(rodSurface.m_surface.m_mesh.m_vertices[(i+1) * nCirclePoints + j].position);
//		//	//nodes[i].splinePoints.push_back(rodSurface.m_surface.m_mesh.m_vertices[(i+2) * nCirclePoints + j].position);
//
//		//	BilinearSurface::BilinearInterpolate(rodSurface.m_surface.m_mesh.m_vertices[(i+1) * nCirclePoints + j-1].position,
//		//		rodSurface.m_surface.m_mesh.m_vertices[(i+1) * nCirclePoints + j].position,
//		//		rodSurface.m_surface.m_mesh.m_vertices[(i+2) * nCirclePoints + j-1].position,
//		//		rodSurface.m_surface.m_mesh.m_vertices[(i+2) * nCirclePoints + j].position,
//		//		100.0f, 100.0f, nodes[i].splinePoints);
//		//}
//
//		leaves.push_back(&nodes[i]);
//	}
//}


//void ConstructLeavesBilinearSurfaceV6(RodSurfaceV6& rodSurface, std::vector<NodeV6*>& leaves)
//{
//	const size_t numControlPoints = rodSurface.m_splineModel.controlPoints.size();
//	NodeV6* nodes = new NodeV6[numControlPoints - 3];
//
//	for (int i=0; i<numControlPoints-3; i++)
//	{
//		Eigen::Vector3f p0,p1,p2,p3;
//		p0 = rodSurface.m_splineModel.controlPoints[i];
//		p1 = rodSurface.m_splineModel.controlPoints[i+1];
//		p2 = rodSurface.m_splineModel.controlPoints[i+2];
//		p3 = rodSurface.m_splineModel.controlPoints[i+3];
//
//		nodes[i].controlPoints.push_back(p0);
//		nodes[i].controlPoints.push_back(p1);
//		nodes[i].controlPoints.push_back(p2);
//		nodes[i].controlPoints.push_back(p3);
//		//nodes[i].radiusRod = spline.m_radiusRod;
//		nodes[i].radiusRod = rodSurface.m_uniformRadius;
//
//		nodes[i].type = LEAF;
//		nodes[i].left = NULL;
//		nodes[i].right = NULL;
//
//		Eigen::Vector3f h = (p2-p1) * 0.5;
//		nodes[i].bv.pos = h + p1;
//		//nodes[i].bv.pos = (p1+p2) * 0.5;
//		nodes[i].bv.r = h.norm();
//
//		// tmp/quick solution
//		nodes[i].rodSurface = &rodSurface;
//		nodes[i].splineModel = &rodSurface.m_splineModel;
//		nodes[i].startCPIndex = i;
//
//		leaves.push_back(&nodes[i]);
//	}
//}

void SplineCollDet::ConstructLeavesBilinearSurfaceV7(SplineModel& splineModel, std::vector<NodeV7>& leaves)
{
	const size_t numControlPoints = splineModel.controlPoints.size();
	//NodeV7* nodes = new NodeV7[numControlPoints - 3];
	leaves.clear();
	leaves.resize(numControlPoints - 3);

	for (int i=0; i<numControlPoints-3; i++)
	{
		Eigen::Vector3f p0,p1,p2,p3;
		p0 = splineModel.controlPoints[i];
		p1 = splineModel.controlPoints[i+1];
		p2 = splineModel.controlPoints[i+2];
		p3 = splineModel.controlPoints[i+3];

		leaves[i].controlPoints.clear();
		leaves[i].controlPoints.reserve(4);
		leaves[i].controlPoints.push_back(p0);
		leaves[i].controlPoints.push_back(p1);
		leaves[i].controlPoints.push_back(p2);
		leaves[i].controlPoints.push_back(p3);
		leaves[i].radiusRod = splineModel.uniformRadius;

		leaves[i].type = LEAF;
		leaves[i].left = NULL;
		leaves[i].right = NULL;

		//Eigen::Vector3f h = (p2-p1) * 0.5;
		//nodes[i].bv.pos = h + p1;
		//nodes[i].bv.pos = (p1+p2) * 0.5;
		//nodes[i].bv.r = h.norm();

		// Interpolate linear/bilinear
		std::vector<const std::vector<Eigen::Vector3f>*> points;
		points.push_back(&splineModel.controlRadiiPos[i+1]);
		points.push_back(&splineModel.controlRadiiPos[i+2]);
		CalculateAABBMinMax(points, leaves[i].bv.min, leaves[i].bv.max);

		// tmp/quick solution
		//nodes[i].rodSurface = &rodSurface;
		leaves[i].splineModel = &splineModel;
		leaves[i].startCPIndex = i;

		//leaves.push_back(&nodes[i]);
	}
}

void CalculateAABBMinMax(const std::vector<const std::vector<Eigen::Vector3f>*>& points,
		Eigen::Vector3f& min, Eigen::Vector3f& max)
{
	min = max = (*points[0])[0];
	const size_t numPointSets = points.size();
	const size_t numPoints = points[0]->size();
	for (size_t i=0;i<numPointSets;i++)
	{
		for (size_t j=0;j<numPoints;j++)
		{
			if ((*points[i])[j][0] < min[0])
				min[0] = (*points[i])[j][0];
			if ((*points[i])[j][1] < min[1])
				min[1] = (*points[i])[j][1];
			if ((*points[i])[j][2] < min[2])
				min[2] = (*points[i])[j][2];

			if ((*points[i])[j][0] > max[0])
				max[0] = (*points[i])[j][0];
			if ((*points[i])[j][1] > max[1])
				max[1] = (*points[i])[j][1];
			if ((*points[i])[j][2] > max[2])
				max[2] = (*points[i])[j][2];
		}
	}
}	


//// A Endo, B Colon
//void BVHCollisionCircleSurface(Node* a, Node* b, CollisionResult& result)
//{
//	if (!TestSpheres(a->bv,b->bv))
//		return;
//	if (a->type == LEAF && b->type == LEAF)
//	{
//		if (a->splinePoints.empty())
//			CatmullRom::Evaluate(a->controlPoints, a->splinePoints, 10, 1.0);
//		if (b->splinePoints.empty())
//		{
//			CatmullRom::Evaluate(b->controlPoints, b->splinePoints, 10, 1.0); 
//			// liniar interpolate radius segments, + hash (pos, radius)
//			LinearInterpolateRadiusAndHash(b->controlRadi, b->splinePoints, 10, result.posRadius);
//		}
//		//std::cout << "called" << std::endl;
//		DistSampleCPU(a->splinePoints, b->splinePoints, a->radiusRod, result.map); 
//		//DistSampleCPU_old(a->splinePoints, b->splinePoints, a->radiusRod - b->radiusRod, result.linePoints); 
//		//std::cout << ": " << result.linePoints.size() << std::endl;
//	}
//	else
//	{
//		if (a->type == LEAF)
//		{
//			//if (b->left != NULL)
//				BVHCollisionCircleSurface(a, b->left, result);
//			//if (b->right != NULL)
//				BVHCollisionCircleSurface(a, b->right, result);
//		}
//		else
//		{
//			//if (a->left != NULL)
//				BVHCollisionCircleSurface(a->left, b, result);
//			//if (a->right != NULL)
//				BVHCollisionCircleSurface(a->right, b, result);
//		}
//	}
//}

void LinearInterpolateRadiusAndHash(float* controlRadi, std::vector<Eigen::Vector3f>& splinePoints,
		int nSegments, std::unordered_map<Eigen::Vector3f*, float>& posRadius)
{
	// linear interpolate
	float delta = 1.0f / static_cast<float>(nSegments);

	int intervalIndex = 0;
	for (float t=delta;t<1.0f;t+=delta)
	{
		float radius = (1-t) * controlRadi[1] + t * controlRadi[2];
		posRadius[&(splinePoints[intervalIndex])] = radius;
		++intervalIndex;
	}		
	//std::cout << intervalIndex << std::endl;
}


//// A Endo, B Colon
//void BVHCollisionBilinearSurface(Node* a, Node* b, CollisionResult& result)
//{
//	if (!TestSpheres(a->bv,b->bv))
//		return;
//	if (a->type == LEAF && b->type == LEAF)
//	{
//		if (a->splinePoints.empty())
//			CatmullRom::Evaluate(a->controlPoints, a->splinePoints, 10, 1.0);
//		if (b->splinePoints.empty())
//		{
//			//std::cout << "wad" << std::endl;
//			CatmullRom::Evaluate(b->controlPoints, b->splinePoints, 10, 1.0); 
//			// liniar interpolate radius segments, + hash (pos, radius)
//			//LinearInterpolateRadiusAndHash(b->controlRadi, b->splinePoints, 10, result.posRadius);
//			LinearInterpolateRadiusBilinear(b->splineModel, b->startCPIndex, result.colonRadiiMap, b->splinePoints, 10);
//			//for (int i=0;i<b->radiusLines.size();i++)
//			//{
//			//	for (int j=0;j<b->radiusLines[i].size();j++)
//			//	{
//			//		//std::cout << "wa " << i << " " << j <<  std::endl;
//			//		result.linePoints.push_back(b->radiusLines[i][j].first);
//			//		result.linePoints.push_back(b->radiusLines[i][j].second);
//			//		//std::cout << "l0l" << std::endl;
//			//	}	
//			//}
//		}
//		//std::cout << "called" << std::endl;
//		DistSampleCPU(a->splinePoints, b->splinePoints, a->radiusRod, result.map); 
//
//		//DistSampleBilinearCPU(a->splinePoints, a->radiusRod, b->radiusLines, result.linePoints);
//
//		//std::cout << a->radiusRod << std::endl;
//		//DistSampleCPU_old(a->splinePoints, b->splinePoints, a->radiusRod - b->radiusRod, result.linePoints); 
//		//std::cout << ": " << result.linePoints.size() << std::endl;
//	}
//	else
//	{
//		if (a->type == LEAF)
//		{
//			//if (b->left != NULL)
//				BVHCollisionBilinearSurface(a, b->left, result);
//			//if (b->right != NULL)
//				BVHCollisionBilinearSurface(a, b->right, result);
//		}
//		else
//		{
//			//if (a->left != NULL)
//				BVHCollisionBilinearSurface(a->left, b, result);
//			//if (a->right != NULL)
//				BVHCollisionBilinearSurface(a->right, b, result);
//		}
//	}
//}

//// A Endo, B Colon
//void BVHCollisionBilinearSurfaceV6(NodeV6* a, NodeV6* b, CollisionResult& result)
//{
//	if (!TestSpheres(a->bv,b->bv))
//		return;
//	if (a->type == LEAF && b->type == LEAF)
//	{
//		if (a->splinePoints.empty())
//			CatmullRom::Evaluate(a->controlPoints, a->splinePoints, 10, 1.0);
//		if (b->splinePoints.empty())
//		{
//			//std::cout << "wad" << std::endl;
//			CatmullRom::Evaluate(b->controlPoints, b->splinePoints, 10, 1.0); 
//			// liniar interpolate radius segments, + hash (pos, radius)
//			//LinearInterpolateRadiusAndHash(b->controlRadi, b->splinePoints, 10, result.posRadius);
//			LinearInterpolateRadiusBilinearV6(b->splineModel, b->startCPIndex, result.colonRadiiMap, b->splinePoints, 10);
//			//for (int i=0;i<b->radiusLines.size();i++)
//			//{
//			//	for (int j=0;j<b->radiusLines[i].size();j++)
//			//	{
//			//		//std::cout << "wa " << i << " " << j <<  std::endl;
//			//		result.linePoints.push_back(b->radiusLines[i][j].first);
//			//		result.linePoints.push_back(b->radiusLines[i][j].second);
//			//		//std::cout << "l0l" << std::endl;
//			//	}	
//			//}
//		}
//		//std::cout << "called" << std::endl;
//		DistSampleCPU(a->splinePoints, b->splinePoints, a->radiusRod, result.map); 
//
//		//DistSampleBilinearCPU(a->splinePoints, a->radiusRod, b->radiusLines, result.linePoints);
//
//		//std::cout << a->radiusRod << std::endl;
//		//DistSampleCPU_old(a->splinePoints, b->splinePoints, a->radiusRod - b->radiusRod, result.linePoints); 
//		//std::cout << ": " << result.linePoints.size() << std::endl;
//	}
//	else
//	{
//		if (a->type == LEAF)
//		{
//			//if (b->left != NULL)
//				BVHCollisionBilinearSurfaceV6(a, b->left, result);
//			//if (b->right != NULL)
//				BVHCollisionBilinearSurfaceV6(a, b->right, result);
//		}
//		else
//		{
//			//if (a->left != NULL)
//				BVHCollisionBilinearSurfaceV6(a->left, b, result);
//			//if (a->right != NULL)
//				BVHCollisionBilinearSurfaceV6(a->right, b, result);
//		}
//	}
//}

void BVHCollisionBilinearSurfaceV7(NodeV7* a, NodeV7* b, CollisionResult& result)
{
	if (!TestAABBs(a->bv,b->bv))
		return;
	if (a->type == LEAF && b->type == LEAF)
	{
		if (a->splinePoints.empty())
			CatmullRom::Evaluate(a->controlPoints, a->splinePoints, result.controlPointSegments, 1.0);
		if (b->splinePoints.empty())
		{
			CatmullRom::Evaluate(b->controlPoints, b->splinePoints, result.controlPointSegments, 1.0); 
			LinearInterpolateRadiusBilinearV6(b->splineModel, b->startCPIndex, result.colonRadiiMap, b->splinePoints, result.controlPointSegments);
		}
		DistSampleCPU(a->splinePoints, b->splinePoints, a->radiusRod, result.map); 

		//DistSampleBilinearCPU(a->splinePoints, a->radiusRod, b->radiusLines, result.linePoints);

		//std::cout << a->radiusRod << std::endl;
		//DistSampleCPU_old(a->splinePoints, b->splinePoints, a->radiusRod - b->radiusRod, result.linePoints); 
		//std::cout << ": " << result.linePoints.size() << std::endl;
	}
	else
	{
		if (a->type == LEAF)
		{
			//if (b->left != NULL)
				BVHCollisionBilinearSurfaceV7(a, b->left, result);
			//if (b->right != NULL)
				BVHCollisionBilinearSurfaceV7(a, b->right, result);
		}
		else
		{
			//if (a->left != NULL)
				BVHCollisionBilinearSurfaceV7(a->left, b, result);
			//if (a->right != NULL)
				BVHCollisionBilinearSurfaceV7(a->right, b, result);
		}
	}
}

void BVHCollisionBilinearSurfaceParallelV7(NodeV7* a, NodeV7* b, CollisionResult& result)
{
	if (!TestAABBs(a->bv,b->bv))
		return;
	if (a->type == LEAF && b->type == LEAF)
	{
		if (a->splinePoints.empty())
			CatmullRom::Evaluate(a->controlPoints, a->splinePoints, 10, 1.0);
		if (b->splinePoints.empty())
		{
			//std::cout << "wad" << std::endl;
			CatmullRom::Evaluate(b->controlPoints, b->splinePoints, 10, 1.0); 
			// liniar interpolate radius segments, + hash (pos, radius)
			//LinearInterpolateRadiusAndHash(b->controlRadi, b->splinePoints, 10, result.posRadius);
			LinearInterpolateRadiusBilinearV6(b->splineModel, b->startCPIndex, result.colonRadiiMap, b->splinePoints, 10);
			//for (int i=0;i<b->radiusLines.size();i++)
			//{
			//	for (int j=0;j<b->radiusLines[i].size();j++)
			//	{
			//		//std::cout << "wa " << i << " " << j <<  std::endl;
			//		result.linePoints.push_back(b->radiusLines[i][j].first);
			//		result.linePoints.push_back(b->radiusLines[i][j].second);
			//		//std::cout << "l0l" << std::endl;
			//	}	
			//}
		}
		result.pairsToBeSampled[a].push_back(b);
		//std::cout << "called" << std::endl;
		//DistSampleCPU(a->splinePoints, b->splinePoints, a->radiusRod, result.map); 

		//DistSampleBilinearCPU(a->splinePoints, a->radiusRod, b->radiusLines, result.linePoints);

		//std::cout << a->radiusRod << std::endl;
		//DistSampleCPU_old(a->splinePoints, b->splinePoints, a->radiusRod - b->radiusRod, result.linePoints); 
		//std::cout << ": " << result.linePoints.size() << std::endl;
	}
	else
	{
		if (a->type == LEAF)
		{
			//if (b->left != NULL)
				BVHCollisionBilinearSurfaceParallelV7(a, b->left, result);
			//if (b->right != NULL)
				BVHCollisionBilinearSurfaceParallelV7(a, b->right, result);
		}
		else
		{
			//if (a->left != NULL)
				BVHCollisionBilinearSurfaceParallelV7(a->left, b, result);
			//if (a->right != NULL)
				BVHCollisionBilinearSurfaceParallelV7(a->right, b, result);
		}
	}
}

void MapEndoPointsToColonRadii(std::unordered_map<Eigen::Vector3f*, std::pair<float, Eigen::Vector3f*>>& endoColonMap,
		std::unordered_map<Eigen::Vector3f*, std::vector<std::pair<Eigen::Vector3f, Eigen::Vector3f>>>& colonRadiiMap,
		std::unordered_map<Eigen::Vector3f*, std::vector<std::pair<Eigen::Vector3f, Eigen::Vector3f>>>& endoToColonRadiiMap)
{
	//endo

}


//void LinearInterpolateRadiusBilinear(const SplineModel* splineModel, const unsigned int startCPIndex,
//	std::unordered_map<Eigen::Vector3f*, std::vector<std::pair<Eigen::Vector3f,Eigen::Vector3f>>>& colonRadiiMap,
//	std::vector<Eigen::Vector3f>& splinePoints, const unsigned int nSegments)
//{
//	const float delta = 1.0f / static_cast<float>(nSegments);
//
//	const unsigned int indexP1 = startCPIndex + 1;
//	const unsigned int indexP2 = startCPIndex + 2;
//
//	const unsigned int circleSegments = splineModel->controlRadii[indexP1].size();
//	colonRadiiMap.reserve(nSegments);
//
//	unsigned int intervalIndex = 0;
//	// need to interpolate positions instead of radi
//	for (float t=delta;t<1.0f;t+=delta) // first vec
//	{
//		colonRadiiMap[&(splinePoints[intervalIndex])] = std::vector<std::pair<Eigen::Vector3f,Eigen::Vector3f>>();
//		std::vector<std::pair<Eigen::Vector3f,Eigen::Vector3f>>& array =	colonRadiiMap[&(splinePoints[intervalIndex])];
//		array.reserve(circleSegments);
//		//float previousRadius = (1-t) * splineModel->controlRadii[indexP1][0] + t * splineModel->controlRadii[indexP2][0];
//		Eigen::Vector3f previousRadiusPos = (1-t) * splineModel->controlRadiiPos[indexP1][0] + t * splineModel->controlRadiiPos[indexP2][0];
//		for (unsigned int i=1; i<circleSegments+1; i++) // sec. vec
//		{
//			//float radius = (1-t) * splineModel->controlRadii[indexP1][i] + t * splineModel->controlRadii[indexP2][i];
//			Eigen::Vector3f radiusPos;
//			if (i < circleSegments)
//				radiusPos = (1-t) * splineModel->controlRadiiPos[indexP1][i] + t * splineModel->controlRadiiPos[indexP2][i];
//			else
//				radiusPos = (1-t) * splineModel->controlRadiiPos[indexP1][0] + t * splineModel->controlRadiiPos[indexP2][0];
//
//			//posRadius[&(splinePoints[intervalIndex])] = radius;
//			// need basis
//			// rodSurface.m_surface.m_mesh.m_vertices[(i+1) * nCirclePoints + j-1].position
//			array.emplace_back(std::make_pair(previousRadiusPos, radiusPos));
//			previousRadiusPos = radiusPos;
//		}
//		++intervalIndex;
//	}		
//}


void LinearInterpolateRadiusBilinearV6(const SplineModel* splineModel, const unsigned int startCPIndex,
	std::unordered_map<Eigen::Vector3f*, std::vector<std::pair<Eigen::Vector3f,Eigen::Vector3f>>>& colonRadiiMap,
	std::vector<Eigen::Vector3f>& splinePoints, const unsigned int nSegments)
{
	//std::unordered_map<Eigen::Vector3f*, std::vector<std::pair<Eigen::AlignedVector3<float>,Eigen::AlignedVector3<float>>>> colonRadiiMapSIMD;

	const float delta = 1.0f / static_cast<float>(nSegments);

	const unsigned int indexP1 = startCPIndex + 1;
	const unsigned int indexP2 = startCPIndex + 2;

	const unsigned int circleSegments = splineModel->controlRadii[indexP1].size();
	//colonRadiiMap.reserve(nSegments);
	//colonRadiiMap.reserve(nSegments * 1000);

	unsigned int intervalIndex = 1;
	// need to interpolate positions instead of radi
	for (float t=delta;t<1.0f;t+=delta) // first vec
	{
		//colonRadiiMap[&(splinePoints[intervalIndex])] = std::vector<std::pair<Eigen::Vector3f,Eigen::Vector3f>>();
		colonRadiiMap[&(splinePoints[intervalIndex])] = std::vector<std::pair<Eigen::Vector3f,Eigen::Vector3f>>();
		std::vector<std::pair<Eigen::Vector3f,Eigen::Vector3f>>& array =	colonRadiiMap[&(splinePoints[intervalIndex])];
		array.reserve(circleSegments);
		//float previousRadius = (1-t) * splineModel->controlRadii[indexP1][0] + t * splineModel->controlRadii[indexP2][0];
		Eigen::Vector3f previousRadiusPos = (1-t) * splineModel->controlRadiiPos[indexP1][0] + t * splineModel->controlRadiiPos[indexP2][0];
		Eigen::Vector3f firstPos = previousRadiusPos;
		//for (unsigned int i=1; i<circleSegments+1; i++) // sec. vec
		Eigen::Vector3f radiusPos;
		for (unsigned int i=1; i<circleSegments; i++) // sec. vec
		{
			//float radius = (1-t) * splineModel->controlRadii[indexP1][i] + t * splineModel->controlRadii[indexP2][i];
			//if (i < circleSegments)
			radiusPos = (1-t) * splineModel->controlRadiiPos[indexP1][i] + t * splineModel->controlRadiiPos[indexP2][i];
			//else
			//	radiusPos = (1-t) * splineModel->controlRadiiPos[indexP1][0] + t * splineModel->controlRadiiPos[indexP2][0];

			//posRadius[&(splinePoints[intervalIndex])] = radius;
			// need basis
			// rodSurface.m_surface.m_mesh.m_vertices[(i+1) * nCirclePoints + j-1].position
			array.emplace_back(std::make_pair(previousRadiusPos, radiusPos));
			previousRadiusPos = radiusPos;
		}
		//radiusPos = (1-t) * splineModel->controlRadiiPos[indexP1][0] + t * splineModel->controlRadiiPos[indexP2][0];
		array.emplace_back(std::make_pair(previousRadiusPos, firstPos));
		//previousRadiusPos = radiusPos;
		++intervalIndex;
	}	

	colonRadiiMap[&(splinePoints[0])] = std::vector<std::pair<Eigen::Vector3f,Eigen::Vector3f>>();
	std::vector<std::pair<Eigen::Vector3f,Eigen::Vector3f>>& arrayP1 =	colonRadiiMap[&(splinePoints[0])];
	arrayP1.reserve(circleSegments);
	for (unsigned int i=1; i<circleSegments; i++) // sec. vec
	{
		arrayP1.emplace_back(std::make_pair(splineModel->controlRadiiPos[indexP1][i-1], splineModel->controlRadiiPos[indexP1][i]));
	}

	colonRadiiMap[&(splinePoints[intervalIndex])] = std::vector<std::pair<Eigen::Vector3f,Eigen::Vector3f>>();
	std::vector<std::pair<Eigen::Vector3f,Eigen::Vector3f>>& arrayP2 =	colonRadiiMap[&(splinePoints[intervalIndex])];
	arrayP2.reserve(circleSegments);
	for (unsigned int i=1; i<circleSegments; i++) // sec. vec
	{
		arrayP2.emplace_back(std::make_pair(splineModel->controlRadiiPos[indexP2][i-1], splineModel->controlRadiiPos[indexP2][i]));
	}
	

	//const float delta = 1.0f / static_cast<float>(nSegments);

	//const unsigned int indexP1 = startCPIndex + 1;
	//const unsigned int indexP2 = startCPIndex + 2;

	//const unsigned int circleSegments = splineModel->controlRadii[indexP1].size();
	//colonRadiiMap.reserve(nSegments);

	//unsigned int intervalIndex = 0;
	//// need to interpolate positions instead of radi
	//for (float t=delta;t<1.0f;t+=delta) // first vec
	//{
	//	colonRadiiMap[&(splinePoints[intervalIndex])] = std::vector<std::pair<Eigen::Vector3f,Eigen::Vector3f>>();
	//	std::vector<std::pair<Eigen::Vector3f,Eigen::Vector3f>>& array =	colonRadiiMap[&(splinePoints[intervalIndex])];
	//	array.reserve(circleSegments);
	//	//float previousRadius = (1-t) * splineModel->controlRadii[indexP1][0] + t * splineModel->controlRadii[indexP2][0];
	//	Eigen::Vector3f previousRadiusPos = (1-t) * splineModel->controlRadiiPos[indexP1][0] + t * splineModel->controlRadiiPos[indexP2][0];
	//	//for (unsigned int i=1; i<circleSegments+1; i++) // sec. vec
	//	Eigen::Vector3f radiusPos;
	//	for (unsigned int i=1; i<circleSegments; i++) // sec. vec
	//	{
	//		//float radius = (1-t) * splineModel->controlRadii[indexP1][i] + t * splineModel->controlRadii[indexP2][i];
	//		//if (i < circleSegments)
	//			radiusPos = (1-t) * splineModel->controlRadiiPos[indexP1][i] + t * splineModel->controlRadiiPos[indexP2][i];
	//		//else
	//		//	radiusPos = (1-t) * splineModel->controlRadiiPos[indexP1][0] + t * splineModel->controlRadiiPos[indexP2][0];

	//		//posRadius[&(splinePoints[intervalIndex])] = radius;
	//		// need basis
	//		// rodSurface.m_surface.m_mesh.m_vertices[(i+1) * nCirclePoints + j-1].position
	//		array.emplace_back(std::make_pair(previousRadiusPos, radiusPos));
	//		previousRadiusPos = radiusPos;
	//	}
	//	radiusPos = (1-t) * splineModel->controlRadiiPos[indexP1][0] + t * splineModel->controlRadiiPos[indexP2][0];
	//	array.emplace_back(std::make_pair(previousRadiusPos, radiusPos));
	//	previousRadiusPos = radiusPos;
	//	++intervalIndex;
	//}		
}

void SplineCollDet::CollisionCheck(SplineModel& endo, SplineModel& colon)
{

	//leavesA.clear();
	//leavesB.clear();
	r.linePoints.clear();
	r.map.clear();
	r.colonRadiiMap.clear();
	//r.colonRadiiMap.reserve(r.controlPointSegments * colon.controlPoints.size());

	ConstructLeavesBilinearSurfaceV7(endo, leavesA);
	ConstructLeavesBilinearSurfaceV7(colon, leavesB);

	leavesPointer.clear();
	leavesPointer.reserve(leavesA.size());	
	for (NodeV7& pNode : leavesA)
		leavesPointer.push_back(&pNode);	

	NodeV7* rootA = BottomUpBVTreeV7(leavesPointer, nodesA);

	leavesPointer.clear();
	leavesPointer.reserve(leavesB.size());	
	for (NodeV7& pNode : leavesB)
		leavesPointer.push_back(&pNode);	

	NodeV7* rootB = BottomUpBVTreeV7(leavesPointer, nodesB);

	//auto start = std::chrono::high_resolution_clock::now();
	BVHCollisionBilinearSurfaceV7(rootA, rootB, r);
	//auto end = std::chrono::high_resolution_clock::now();
	//std::cout << "Collision check time (micro sec): " << std::chrono::duration_cast<std::chrono::microseconds>(end - start).count() << std::endl;
	//BVHCollisionBilinearSurfaceParallelV7(rootA, rootB, r);
	//r.DistPairsSampleInParallel();

	r.endoRadius = endo.uniformRadius;
	r.CalcCollisionPointsBilinear();

	std::cout << "number of coll points: " << r.linePoints.size() << std::endl;	
}
