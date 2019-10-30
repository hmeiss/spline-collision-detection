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

void ConstructLeavesCatmullRom(CatmullRom& spline, std::vector<Node*>& leaves)
{
	Node* nodes = new Node[spline.m_controlPoints.size() - 3];

	for (int i=0; i<spline.m_controlPoints.size()-3; i++)
	{
		Eigen::Vector3f p0,p1,p2,p3;
		//p0 = spline.m_model * spline.m_controlPoints[i];
		//p1 = spline.m_model * spline.m_controlPoints[i+1];
		//p2 = spline.m_model * spline.m_controlPoints[i+2];
		//p3 = spline.m_model * spline.m_controlPoints[i+3];
		p0 = spline.m_controlPoints[i];
		p1 = spline.m_controlPoints[i+1];
		p2 = spline.m_controlPoints[i+2];
		p3 = spline.m_controlPoints[i+3];

		nodes[i].controlPoints.push_back(p0);
		nodes[i].controlPoints.push_back(p1);
		nodes[i].controlPoints.push_back(p2);
		nodes[i].controlPoints.push_back(p3);
		nodes[i].radiusRod = spline.m_radiusRod;

		nodes[i].type = LEAF;
		nodes[i].left = NULL;
		nodes[i].right = NULL;

		Eigen::Vector3f h = (p2-p1) * 0.5;
		nodes[i].bv.pos = h + p1;
		nodes[i].bv.r = h.norm();

		leaves.push_back(&nodes[i]);
	}
}

Node* BottomUpBVTree(std::vector<Node*>& leaves)
{
	int numObjects = leaves.size();
	bool left = true;
	int li = 0;
	int ri = numObjects - 1;

	std::vector<Node*>* tmp1 = new std::vector<Node*>;
	std::vector<Node*>* tmp2 = new std::vector<Node*>;
	tmp1->reserve(leaves.size());
	tmp2->reserve(leaves.size());
	*tmp1 = leaves;
	while (numObjects > 1)
	{
		for (int i=0; i<tmp1->size();i+=2)
		{
			if (i+1 < tmp1->size())
			{
				Node* newPair = new Node;
				newPair->type = NODE;
				newPair->left = (*tmp1)[i];
				newPair->right = (*tmp1)[i+1];
				SphereEnclosingSpheres((*tmp1)[i]->bv, (*tmp1)[i+1]->bv, newPair->bv);
				tmp2->push_back(newPair);
			}
			else
			{
				tmp2->push_back((*tmp1)[i]);
			}
		}
		numObjects = tmp2->size();
		std::vector<Node*>* x = tmp1;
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
	
	Node* ret = (*tmp1)[0];
	delete tmp1;
	delete tmp2;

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

void BVHCollision(Node* a, Node* b, CollisionResult& result)
{
	if (!TestSpheres(a->bv,b->bv))
		return;
	if (a->type == LEAF && b->type == LEAF)
	{
		if (a->splinePoints.empty())
			CatmullRom::Evaluate(a->controlPoints, a->splinePoints, 10, 1.0);
		if (b->splinePoints.empty())
			CatmullRom::Evaluate(b->controlPoints, b->splinePoints, 10, 1.0);
		DistSampleCPU(a->splinePoints, b->splinePoints, a->radiusRod - b->radiusRod, result.map); 
		//DistSampleCPU_old(a->splinePoints, b->splinePoints, a->radiusRod - b->radiusRod, result.linePoints); 
		//std::cout << ": " << result.linePoints.size() << std::endl;
	}
	else
	{
		if (a->type == LEAF)
		{
			//if (b->left != NULL)
				BVHCollision(a, b->left, result);
			//if (b->right != NULL)
				BVHCollision(a, b->right, result);
		}
		else
		{
			//if (a->left != NULL)
				BVHCollision(a->left, b, result);
			//if (a->right != NULL)
				BVHCollision(a->right, b, result);
		}
	}
}


void GenerateSphereFromTree(Node* root, std::vector<Mesh>& meshes)
{
	if (root == NULL)
	{
		std::cout << "NULL should not happen" << std::endl;
		return;
	}
	Mesh tmp;
	meshes.push_back(tmp);
	Mesh& mesh = meshes.back();
	mesh.m_model = Eigen::Translation3f(root->bv.pos);
	//mesh.m_model = Eigen::Translation3f(3,0,0);
	GenerateSphereMesh(mesh, root->bv.r, 20, 20);
	if (root->type == LEAF)
	{
		return;
	}
	GenerateSphereFromTree(root->left, meshes);
	GenerateSphereFromTree(root->right, meshes);
}

void GenerateSphereFromLeaves(std::vector<Node*> leaves, std::vector<Mesh>& meshes)
{
	for (Node* leaf : leaves)
	{
		Mesh tmp;
		meshes.push_back(tmp);
		Mesh& mesh = meshes.back();
		mesh.m_model = Eigen::Translation3f(leaf->bv.pos);
		//mesh.m_model = Eigen::Translation3f(3,0,0);
		GenerateSphereMesh(mesh, leaf->bv.r, 20, 20);
	}
}
