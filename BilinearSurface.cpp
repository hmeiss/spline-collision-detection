#include "BilinearSurface.h"

void BilinearSurface::Draw(Camera& camera)
{
	m_mesh.Draw(camera);
}


void BilinearSurface::BilinearInterpolate(const Eigen::Vector3f& p0, const Eigen::Vector3f& p1,
		const Eigen::Vector3f& p2, const Eigen::Vector3f& p3, const float nU, const float nV,
		std::vector<Eigen::Vector3f>& output)
{
	const float dU = 1.0f / nU;
	const float dV = 1.0f / nV;

	for (float u=0.0f; u<1.0f; u+=dU)
	{
		for (float v=0.0f; v<1.0f; v+=dV)
		{
			output.emplace_back(p0*(1-u)*(1-v) + p1*u*(1-v) + p2*(1-u)*v + p3*u*v);
		}
	}
}
