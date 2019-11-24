#ifndef BILINEAR_SURFACE_H
#define BILINEAR_SURFACE_H

#include "Mesh.h"

class BilinearSurface
{
public:

	Mesh m_mesh;

	static void BilinearInterpolate(const Eigen::Vector3f& p0, const Eigen::Vector3f& p1,
			const Eigen::Vector3f& p2, const Eigen::Vector3f& p3, const float nU, const float nV,
			std::vector<Eigen::Vector3f>& output);	

	void Draw(Camera& camera);
};

#endif
