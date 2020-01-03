#include "RodSurface.h"
#include "SplineHelper.h"
#include <cstdlib>
#include <iostream>


//void RodSurface::SetRodCircleSegments(const int nSegments)
//{
//	m_circle.m_nSegments = nSegments;
//	m_circle.InterpolateCircle();
//}
//
//void RodSurface::GenerateRandomSurface()
//{
//	//std::srand(std::time(nullptr));
//	//std::srand(1338);
//	//int random_variable = std::rand();
//	//std::cout << random_variable << std::endl;
//	//std::cout << std::rand() << std::endl;
//	//RandomNumber();
//
//	//std::vector<Eigen::Vector3f> tangents(m_spline.m_splinePoints.size());
//	size_t size = m_spline.m_controlPoints.size();
//	std::vector<Eigen::Vector3f> tangents;
//	std::vector<Eigen::Vector3f> normals;
//	std::vector<Eigen::Vector3f> bi;
//	tangents.reserve(size);
//	normals.reserve(size);
//	bi.reserve(size);
//
//	CalcGradient(m_spline.m_controlPoints, tangents);
//
//	normals.emplace_back((tangents[0].cross(Eigen::Vector3f(0, 1, 0))).normalized());
//	bi.emplace_back((tangents[0].cross(normals[0])).normalized());
//
//	ParallelTransportAlgorithm(tangents, normals, bi);
//
//	m_surface.m_mesh.m_vertices.clear();
//	m_surface.m_mesh.m_indices.clear();
//	
//	float duv_x = 1.0f / (m_circle.m_circlePoints.size() - 1.0f);  
//	float duv_y = 1.0f / (m_spline.m_controlPoints.size() - 1.0f);  
//
//	//std::cout << "duv_x: " << duv_x << " | duv_y: " << duv_y << std::endl;
//	
//
//	m_controlRadi.clear();
//	m_controlRadi.reserve(m_spline.m_controlPoints.size());
//	float deltaRadius = m_maxRadius - m_minRadius;
//	
//	const size_t nCircleSegments = m_splineModel.controlRadii[0].size();
//
//	m_splineModel.controlRadiiPos.clear();
//	m_splineModel.controlRadiiPos.resize(m_spline.m_controlPoints.size());
//	// Calc all vertices
//	for (int i=0; i<m_spline.m_controlPoints.size(); i++)
//	{
//		Eigen::Matrix3f basis;
//		basis.col(0) = normals[i];
//		basis.col(1) = tangents[i];
//		basis.col(2) = bi[i];
//		for (int j=0; j<nCircleSegments + 1; j++)
//		{
//			// 1 Vertex
//			Vertex v;
//			v.normal = basis * m_circle.m_circlePoints[j]; // 0.05f circle
//			if (j < nCircleSegments)
//				v.normal = v.normal	* m_splineModel.controlRadii[i][j]; // 0.05f * radius;
//			else
//				v.normal = v.normal	* m_splineModel.controlRadii[i][0]; // 0.05f * radius;
//
//			v.position = v.normal + m_spline.m_controlPoints[i];
//			v.normal.normalize();
//			v.texCoord = Eigen::Vector2f(duv_x * j, duv_y * i);
//
//			m_surface.m_mesh.m_vertices.push_back(v);
//			m_splineModel.controlRadiiPos[i].push_back(v.position);
//		}
//	}
//
//	// Calc indices as quads
//	for (int i=1; i<m_spline.m_controlPoints.size(); i++)
//	{
//		for (int j=1; j<m_circle.m_circlePoints.size(); j++)
//		{
//			// P4--P2
//			// | \ |
//			// |  \|
//			// P3--P1 
//			//
//			// 4 Indices
//			unsigned int i1,i2,i3,i4;
//			i1 = i * m_circle.m_circlePoints.size() + j;
//			i2 = i * m_circle.m_circlePoints.size() + (j-1);
//			i3 = (i-1) * m_circle.m_circlePoints.size() + (j-1);
//			i4 = (i-1) * m_circle.m_circlePoints.size() + j;
//
//			// Quad
//			m_surface.m_mesh.m_indices.push_back(i1);
//			m_surface.m_mesh.m_indices.push_back(i2);
//			m_surface.m_mesh.m_indices.push_back(i3);
//			m_surface.m_mesh.m_indices.push_back(i4);
//
//			//m_surface.m_mesh.m_indices.push_back(i4);
//			//m_surface.m_mesh.m_indices.push_back(i3);
//			//m_surface.m_mesh.m_indices.push_back(i2);
//			//m_surface.m_mesh.m_indices.push_back(i1);
//		}
//	}
//	m_surface.m_mesh.Buffer();
//}
//
//inline unsigned int RodSurface::AddUniqueElement(std::vector<Vertex>& vertices,
//		Vertex& e)
//{
//	auto comp = [&e](Vertex& v)
//	{
//		//return e.position.isApprox(v.position);
//		return e.position.isApprox(v.position) && e.texCoord.isApprox(v.texCoord);
//		//return  e.texCoord.isApprox(v.texCoord);
//	};
//
//	auto iterator = find_if(vertices.begin(), vertices.end(), comp);
//	if (iterator == vertices.end())
//	{
//		//e.normal = Eigen::Vector3f(0.0, 0.0, 0.0);
//		vertices.push_back(e);
//		return vertices.size() - 1;
//	}
//	else
//		return std::distance(vertices.begin(), iterator);
//}
//
//void RodSurface::Draw(Camera& camera)
//{
//	m_surface.Draw(camera);
//}





//void RodSurfaceV6::SetRodCircleSegments(const int nSegments)
//{
//	m_circle.m_nSegments = nSegments;
//	m_circle.InterpolateCircle();
//}

void RodSurfaceV6::GenerateRandomSurface()
{
	////std::vector<Eigen::Vector3f> tangents(m_spline.m_splinePoints.size());
	//size_t size = m_spline.m_controlPoints.size();
	//std::vector<Eigen::Vector3f> tangents;
	//std::vector<Eigen::Vector3f> normals;
	//std::vector<Eigen::Vector3f> bi;
	//tangents.reserve(size);
	//normals.reserve(size);
	//bi.reserve(size);

	//CalcGradient(m_spline.m_controlPoints, tangents);

	//normals.emplace_back((tangents[0].cross(Eigen::Vector3f(0, 1, 0))).normalized());
	//bi.emplace_back((tangents[0].cross(normals[0])).normalized());

	//ParallelTransportAlgorithm(tangents, normals, bi);

	//m_surface.m_mesh.m_vertices.clear();
	//m_surface.m_mesh.m_indices.clear();
	//
	//float duv_x = 1.0f / (m_circle.m_circlePoints.size() - 1.0f);  
	//float duv_y = 1.0f / (m_spline.m_controlPoints.size() - 1.0f);  

	////std::cout << "duv_x: " << duv_x << " | duv_y: " << duv_y << std::endl;
	//

	//m_controlRadi.clear();
	//m_controlRadi.reserve(m_spline.m_controlPoints.size());
	//float deltaRadius = m_maxRadius - m_minRadius;
	//
	//const size_t nCircleSegments = m_splineModel.controlRadii[0].size();

	//m_splineModel.controlRadiiPos.clear();
	//m_splineModel.controlRadiiPos.resize(m_spline.m_controlPoints.size());
	//// Calc all vertices
	//for (int i=0; i<m_spline.m_controlPoints.size(); i++)
	//{
	//	Eigen::Matrix3f basis;
	//	basis.col(0) = normals[i];
	//	basis.col(1) = tangents[i];
	//	basis.col(2) = bi[i];
	//	for (int j=0; j<nCircleSegments + 1; j++)
	//	{
	//		// 1 Vertex
	//		Vertex v;
	//		v.normal = basis * m_circle.m_circlePoints[j]; // 0.05f circle
	//		if (j < nCircleSegments)
	//			v.normal = v.normal	* m_splineModel.controlRadii[i][j]; // 0.05f * radius;
	//		else
	//			v.normal = v.normal	* m_splineModel.controlRadii[i][0]; // 0.05f * radius;

	//		v.position = v.normal + m_spline.m_controlPoints[i];
	//		v.normal.normalize();
	//		v.texCoord = Eigen::Vector2f(duv_x * j, duv_y * i);

	//		m_surface.m_mesh.m_vertices.push_back(v);
	//		m_splineModel.controlRadiiPos[i].push_back(v.position);
	//	}
	//}

	//// Calc indices as quads
	//for (int i=1; i<m_spline.m_controlPoints.size(); i++)
	//{
	//	for (int j=1; j<m_circle.m_circlePoints.size(); j++)
	//	{
	//		// P4--P2
	//		// | \ |
	//		// |  \|
	//		// P3--P1 
	//		//
	//		// 4 Indices
	//		unsigned int i1,i2,i3,i4;
	//		i1 = i * m_circle.m_circlePoints.size() + j;
	//		i2 = i * m_circle.m_circlePoints.size() + (j-1);
	//		i3 = (i-1) * m_circle.m_circlePoints.size() + (j-1);
	//		i4 = (i-1) * m_circle.m_circlePoints.size() + j;

	//		// Quad
	//		m_surface.m_mesh.m_indices.push_back(i1);
	//		m_surface.m_mesh.m_indices.push_back(i2);
	//		m_surface.m_mesh.m_indices.push_back(i3);
	//		m_surface.m_mesh.m_indices.push_back(i4);

	//		//m_surface.m_mesh.m_indices.push_back(i4);
	//		//m_surface.m_mesh.m_indices.push_back(i3);
	//		//m_surface.m_mesh.m_indices.push_back(i2);
	//		//m_surface.m_mesh.m_indices.push_back(i1);
	//	}
	//}
	//m_surface.m_mesh.Buffer();
}

void RodSurfaceV6::GenerateSurface()
{
	//std::vector<Eigen::Vector3f> tangents(m_spline.m_splinePoints.size());
	//size_t size = m_spline.m_controlPoints.size();
	//std::vector<Eigen::Vector3f> tangents;
	//std::vector<Eigen::Vector3f> normals;
	//std::vector<Eigen::Vector3f> bi;
	//tangents.reserve(size);
	//normals.reserve(size);
	//bi.reserve(size);

	//CalcGradient(m_spline.m_controlPoints, tangents);

	//normals.emplace_back((tangents[0].cross(Eigen::Vector3f(0, 1, 0))).normalized());
	//bi.emplace_back((tangents[0].cross(normals[0])).normalized());

	//ParallelTransportAlgorithm(tangents, normals, bi);

	m_surface.m_mesh.m_vertices.clear();
	m_surface.m_mesh.m_indices.clear();

	const unsigned int numControlPoints = m_splineModel.controlPoints.size();
	const unsigned int numControlRadii = m_splineModel.controlRadii[0].size();
	
	float duv_x = 1.0f / (numControlRadii - 1.0f);  
	float duv_y = 1.0f / (numControlPoints - 1.0f);  

	//std::cout << "duv_x: " << duv_x << " | duv_y: " << duv_y << std::endl;
	
	//std::cout << numControlPoints << std::endl;
	//std::cout << numControlRadii << std::endl;

	//m_controlRadi.clear();
	//m_controlRadi.reserve(m_spline.m_controlPoints.size());
	//float deltaRadius = m_maxRadius - m_minRadius;
	
	//const size_t nCircleSegments = m_splineModel.controlRadii[0].size();

	m_splineModel.controlRadiiPos.clear();
	m_splineModel.controlRadiiPos.resize(m_splineModel.controlPoints.size());
	// Calc all vertices
	for (unsigned int i=0; i<numControlPoints; ++i)
	{
		for (int j=0; j<numControlRadii + 1; ++j)
		{
			// 1 Vertex
			Vertex v;
			//v.normal = m_splineModel.controlRadii[i][j]; // 0.05f circle
			if (j < numControlRadii)
				v.normal = m_splineModel.controlRadii[i][j]; // 0.05f * radius;
			else
				v.normal = m_splineModel.controlRadii[i][0]; // 0.05f * radius;

			//std::cout << v.normal << std::endl;
			//std::cout << m_splineModel.controlPoints[i] << std::endl;
			v.position = v.normal + m_splineModel.controlPoints[i];
			v.normal.normalize();
			v.texCoord = Eigen::Vector2f(duv_x * j, duv_y * i);

			m_surface.m_mesh.m_vertices.push_back(v);
			m_splineModel.controlRadiiPos[i].push_back(v.position);
		}
	}

	const unsigned int numControlRadiiInc = numControlRadii + 1;
	// Calc indices as quads
	for (unsigned int i=1; i<numControlPoints; ++i)
	{
		for (unsigned int j=1; j<numControlRadiiInc; ++j)
		{
			// P4--P2
			// | \ |
			// |  \|
			// P3--P1 
			//
			// 4 Indices
			unsigned int i1,i2,i3,i4;
			i1 = i * numControlRadiiInc + j;
			i2 = i * numControlRadiiInc + (j-1);
			i3 = (i-1) * numControlRadiiInc + (j-1);
			i4 = (i-1) * numControlRadiiInc + j;

			// Quad
			m_surface.m_mesh.m_indices.push_back(i1);
			m_surface.m_mesh.m_indices.push_back(i2);
			m_surface.m_mesh.m_indices.push_back(i3);
			m_surface.m_mesh.m_indices.push_back(i4);

			//m_surface.m_mesh.m_indices.push_back(i4);
			//m_surface.m_mesh.m_indices.push_back(i3);
			//m_surface.m_mesh.m_indices.push_back(i2);
			//m_surface.m_mesh.m_indices.push_back(i1);
		}
	}
	m_surface.m_mesh.Buffer();

}

void RodSurfaceV6::Draw(Camera& camera)
{
	m_surface.Draw(camera);
}
