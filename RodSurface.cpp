#include "RodSurface.h"
#include "SplineHelper.h"
#include <cstdlib>
#include <ctime>
#include <iostream>

float RandomNumber(float Min, float Max)
{
	return ((float(std::rand()) / float(RAND_MAX)) * (Max - Min)) + Min;
}

void RodSurface::SetRodRadiusSegments(float minRadius, float maxRadius, int nSegments)
{
	//m_circle.m_radius = radius;
	m_minRadius = minRadius;
	m_maxRadius = maxRadius;
	m_circle.m_nSegments = nSegments;
	m_circle.InterpolateCircle();
}

void RodSurface::GenerateRandomSurface()
{
	//std::srand(std::time(nullptr));

	//std::vector<Eigen::Vector3f> tangents(m_spline.m_splinePoints.size());
	size_t size = m_spline.m_controlPoints.size();
	std::vector<Eigen::Vector3f> tangents;
	std::vector<Eigen::Vector3f> normals;
	std::vector<Eigen::Vector3f> bi;
	tangents.reserve(size);
	normals.reserve(size);
	bi.reserve(size);

	CalcGradient(m_spline.m_controlPoints, tangents);

	normals.emplace_back((tangents[0].cross(Eigen::Vector3f(0, 1, 0))).normalized());
	bi.emplace_back((tangents[0].cross(normals[0])).normalized());

	ParallelTransportAlgorithm(tangents, normals, bi);

	m_surface.m_mesh.m_vertices.clear();
	m_surface.m_mesh.m_indices.clear();
	
	float duv_x = 1.0f / (m_circle.m_circlePoints.size() - 1.0f);  
	float duv_y = 1.0f / (m_spline.m_controlPoints.size() - 1.0f);  

	//std::cout << "duv_x: " << duv_x << " | duv_y: " << duv_y << std::endl;
	
	// Strech sin/cos function
	float stretchInY = 0.05f;
	float stretchInX = 1.5f;

	//m_minRadius = 0.025f;
	//m_maxRadius = 0.05f;
	m_controlRadi.clear();
	m_controlRadi.reserve(m_spline.m_controlPoints.size());
	//std::cout << m_minRadius << std::endl;
	float deltaRadius = m_maxRadius - m_minRadius;
	

	// Calc all vertices
	for (int i=0; i<m_spline.m_controlPoints.size(); i++)
	{
		Eigen::Matrix3f basis;
		basis.col(0) = normals[i];
		basis.col(1) = tangents[i];
		basis.col(2) = bi[i];
		for (int j=0; j<m_circle.m_circlePoints.size(); j++)
		{
			// 1 Vertex
			Vertex v;
			v.normal = basis * m_circle.m_circlePoints[j]; // 0.05f circle
			//std::cout << v.normal.norm() << std::endl;
			float radius = m_minRadius + std::pow(std::sin(static_cast<float>(i) * M_PI/4), 2) * deltaRadius;
			v.normal = v.normal	* radius; // 0.05f * radius;
			//std::cout << v.normal.norm() << std::endl;
			//float radius = 0.05f;
			m_controlRadi.push_back(radius);
			//v.normal = basis * m_circle.m_circlePoints[j] * RandomNumber(0.9f, 1.0f);
			//v.normal = basis * m_circle.m_circlePoints[j];
			//v.normal = v.normal	+ v.normal * 0.3 * std::cos(static_cast<float>(i) * stretchInX);
			
			//v.normal = v.normal	+ v.normal * 0.05 * std::sin(static_cast<float>(i) * 0.1) * std::cos(static_cast<float>(i) * stretchInX);
			
			//v.normal = v.normal	+ v.normal * stretchInY * std::cos(static_cast<float>(i) * stretchInX);
			//v.normal = v.normal	+ v.normal * 0.1 * std::cos(static_cast<float>(i) * 0.5f);
			
			//v.normal = v.normal	+ (v.normal * stretchInY * std::cos(static_cast<float>(i) * stretchInX)) + (v.normal * 0.05 * std::cos(static_cast<float>(i) * 0.7f));

			//v.normal = v.normal	+ v.normal * stretchInY * std::cos(static_cast<float>(i) * stretchInX);
			//v.normal = v.normal	+ v.normal * 0.3 * std::cos(static_cast<float>(i) * 0.02f);

			v.position = v.normal + m_spline.m_controlPoints[i];
			v.normal.normalize();
			v.texCoord = Eigen::Vector2f(duv_x * j, duv_y * i);

			m_surface.m_mesh.m_vertices.push_back(v);
		}
	}

	// Calc indices as quads
	for (int i=1; i<m_spline.m_controlPoints.size(); i++)
	{
		for (int j=1; j<m_circle.m_circlePoints.size(); j++)
		{
			// P4--P2
			// | \ |
			// |  \|
			// P3--P1 
			//
			// 4 Indices
			unsigned int i1,i2,i3,i4;
			i1 = i * m_circle.m_circlePoints.size() + j;
			i2 = i * m_circle.m_circlePoints.size() + (j-1);
			i3 = (i-1) * m_circle.m_circlePoints.size() + (j-1);
			i4 = (i-1) * m_circle.m_circlePoints.size() + j;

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


	//for (int i=1; i<m_spline.m_splinePoints.size(); i++)
	//{
	//	//Eigen::Vector3f t = (gradient[i]).normalized();	
	//	//Eigen::Vector3f bi = (t.cross(Eigen::Vector3f(0, 1, 0))).normalized();
	//	//Eigen::Vector3f other = (t.cross(bi)).normalized();
	//	//Eigen::Matrix3f basisCurrent;
	//	//basisCurrent.col(0) = bi;
	//	//basisCurrent.col(1) = t;
	//	//basisCurrent.col(2) = other;

	//	//t = (gradient[i-1]).normalized();			
	//	//bi = (t.cross(Eigen::Vector3f(0, 1, 0))).normalized();
	//	//other = (t.cross(bi)).normalized();
	//	//Eigen::Matrix3f basisLast;
	//	//basisLast.col(0) = bi;
	//	//basisLast.col(1) = t;
	//	//basisLast.col(2) = other;

	//	Eigen::Vector3f V1;
	//	t0 = (gradient[i-1]).normalized();			
	//	Eigen::Vector3f t1 = (gradient[i]).normalized();			
	//	Eigen::Vector3f B = t0.cross(t1);
	//	// Calc new 
	//	if (B.squaredNorm() == 0)
	//	{
	//		V1 = V0;	
	//	}
	//	else
	//	{
	//		B.normalize();
	//		float phi = std::acos(t0.dot(t1));	
	//		V1 = Eigen::AngleAxisf(phi, B) * V0;
	//	}
	//	// Set old
	//	Eigen::Matrix3f basisLast;
	//	Eigen::Vector3f other = V0.cross(t0);
	//	basisLast.col(0) = V0.normalized();
	//	basisLast.col(1) = t0;
	//	basisLast.col(2) = other.normalized();

	//	// Set new
	//	other = V1.cross(t1);
	//	Eigen::Matrix3f basisCurrent;
	//	basisCurrent.col(0) = V1.normalized();
	//	basisCurrent.col(1) = t1;
	//	basisCurrent.col(2) = other.normalized();

	//	V0 = V1;

	//	float currentUV_Y = duv_y * i;
	//	float lastUV_Y = duv_y * (i-1);

	//	for (int j=1; j<m_circle.m_circlePoints.size(); j++)
	//	{
	//		float currentUV_X = duv_x * j;
	//		float lastUV_X = duv_x * (j-1);

	//		// 4 Vertices
	//		Vertex V1,V2,V3,V4;

	//		//V1.position = basisLast * circle.m_circlePoints[j-1] + m_splinePoints[i-1];
	//		//V2.position = basisCurrent * circle.m_circlePoints[j-1] + m_splinePoints[i];
	//		//V3.position = basisLast * circle.m_circlePoints[j] + m_splinePoints[i-1];
	//		//V4.position = basisCurrent * circle.m_circlePoints[j] + m_splinePoints[i];
	//		
	//		V1.normal = basisLast * m_circle.m_circlePoints[j-1];
	//		V2.normal = basisCurrent * m_circle.m_circlePoints[j-1];
	//		V3.normal = basisLast * m_circle.m_circlePoints[j];
	//		V4.normal = basisCurrent * m_circle.m_circlePoints[j];

	//		V1.position = V1.normal + m_spline.m_splinePoints[i-1];
	//		V2.position = V2.normal + m_spline.m_splinePoints[i];
	//		V3.position = V3.normal + m_spline.m_splinePoints[i-1];
	//		V4.position = V4.normal + m_spline.m_splinePoints[i];

	//		V1.normal.normalize();
	//		V2.normal.normalize();
	//		V3.normal.normalize();
	//		V4.normal.normalize();

	//		//unsigned int index1 = AddUniqueElement(m_trianglePositionsRod, m_triangleNormalsRod, P1);
	//		//unsigned int index2 = AddUniqueElement(m_trianglePositionsRod, m_triangleNormalsRod, P2);
	//		//unsigned int index3 = AddUniqueElement(m_trianglePositionsRod, m_triangleNormalsRod, P3);
	//		//unsigned int index4 = AddUniqueElement(m_trianglePositionsRod, m_triangleNormalsRod, P4);

	//		V1.texCoord = Eigen::Vector2f(lastUV_X, lastUV_Y);
	//		V2.texCoord = Eigen::Vector2f(lastUV_X, currentUV_Y);
	//		V3.texCoord = Eigen::Vector2f(currentUV_X, lastUV_Y);
	//		V4.texCoord = Eigen::Vector2f(currentUV_X, currentUV_Y);

	//		//V1.texCoord = Eigen::Vector2f(1, 1);
	//		//V2.texCoord = Eigen::Vector2f(1, 1);
	//		//V3.texCoord = Eigen::Vector2f(1, 1);
	//		//V4.texCoord = Eigen::Vector2f(1, 1);

	//		unsigned int index1 = AddUniqueElement(m_surface.m_mesh.m_vertices, V1);
	//		unsigned int index2 = AddUniqueElement(m_surface.m_mesh.m_vertices, V2);
	//		unsigned int index3 = AddUniqueElement(m_surface.m_mesh.m_vertices, V3);
	//		unsigned int index4 = AddUniqueElement(m_surface.m_mesh.m_vertices, V4);

	//		// P2--P4
	//		// | \ |
	//		// |  \|
	//		// P1--P3 
	//		// P4--P2
	//		// | \ |
	//		// |  \|
	//		// P3--P1 
	//		//
	//		//// Triangle 1
	//		//m_triangleIndicesRod.push_back(index2);
	//		//m_triangleIndicesRod.push_back(index1);
	//		//m_triangleIndicesRod.push_back(index3);
	//		//// add normal to p3, p1, p2
	//		//Eigen::Vector3f normal = (V1.position-V2.position).cross(V3.position-V2.position);
	//		//m_triangleVerticesRod[index2].normal += normal;
	//		//m_triangleVerticesRod[index1].normal += normal;
	//		//m_triangleVerticesRod[index3].normal += normal;

	//		//// Triangle 2
	//		//m_triangleIndicesRod.push_back(index4);
	//		//m_triangleIndicesRod.push_back(index2);
	//		//m_triangleIndicesRod.push_back(index3);
	//		//// add normal to p3, p2, p4
	//		//normal = (V2.position-V4.position).cross(V3.position-V4.position);
	//		//m_triangleVerticesRod[index4].normal += normal;
	//		//m_triangleVerticesRod[index2].normal += normal;
	//		//m_triangleVerticesRod[index3].normal += normal;
	//		//
	//		// Quad
	//		m_surface.m_mesh.m_indices.push_back(index1);
	//		m_surface.m_mesh.m_indices.push_back(index2);
	//		m_surface.m_mesh.m_indices.push_back(index4);
	//		m_surface.m_mesh.m_indices.push_back(index3);

	//	}
	//}

	// Correct seem normals
	//for (int i=0; i<m_splinePoints.size(); i++)
	//{
	//	int i0, i1;
	//	if (i==1)	
	//		i0 = 1;
	//	else
	//		i0= i * circle.m_circlePoints.size();

	//	if (i==0)
	//		i1 = (circle.m_circlePoints.size()-1) * 2;
	//	else if (i==1)
	//		i1 = circle.m_circlePoints.size() * 2 -1;
	//	else
	//		i1 = i * circle.m_circlePoints.size() + (circle.m_circlePoints.size()-1);

	//	m_triangleVerticesRod[i1].normal = m_triangleVerticesRod[i0].normal;

	//	//Eigen::Vector2f a0 a1; 
	//	//if (i==1)	
	//	//	a0 = m_triangleVerticesRod[1].texCoord;
	//	//else
	//	//	a0= m_triangleVerticesRod[i * circle.m_circlePoints.size()].texCoord;

	//	//if (i==0)
	//	//	a1 = m_triangleVerticesRod[(circle.m_circlePoints.size()-1) * 2].texCoord;
	//	//else if (i==1)
	//	//	a1 = m_triangleVerticesRod[circle.m_circlePoints.size() * 2 -1].texCoord;
	//	//else
	//	//	a1 = m_triangleVerticesRod[i * circle.m_circlePoints.size() + (circle.m_circlePoints.size()-1)].texCoord;
	//	//std::cout << a[0] << " " << a[1] << std::endl;
	//}


	//for (int i=0;i<m_triangleNormalsRod.size();i++)
	//	m_triangleNormalsRod[i] = m_triangleNormalsRod[i].normalized();
	//
	//for (int i=0;i<m_triangleVerticesRod.size();i++)
	//	m_triangleVerticesRod[i].normal = m_triangleVerticesRod[i].normal.normalized();
	
	
	//for (int i=0;i<m_triangleVerticesRod.size();i++)
	//	std::cout << m_triangleVerticesRod[i].texCoord[0] << " | " << m_triangleVerticesRod[i].texCoord[1] << std::endl;

	//for (int i=0;i<m_triangleIndicesRod.size();i+=6)
	//{
	//	Vertex v;
	//	v.position = m_trianglePositionsRod[m_triangleIndicesRod[i]];
	//	v.normal = m_triangleNormalsRod[m_triangleIndicesRod[i]];
	//	v.texCoord = Eigen::Vector2f(0.0, 1.0);
	//	m_triangleVerticesRod.push_back(v);

	//	v.position = m_trianglePositionsRod[m_triangleIndicesRod[i+1]];
	//	v.normal = m_triangleNormalsRod[m_triangleIndicesRod[i+1]];
	//	v.texCoord = Eigen::Vector2f(0.0, 0.0);
	//	m_triangleVerticesRod.push_back(v);

	//	v.position = m_trianglePositionsRod[m_triangleIndicesRod[i+2]];
	//	v.normal = m_triangleNormalsRod[m_triangleIndicesRod[i+2]];
	//	v.texCoord = Eigen::Vector2f(1.0, 0.0);
	//	m_triangleVerticesRod.push_back(v);

	//	v.position = m_trianglePositionsRod[m_triangleIndicesRod[i+3]];
	//	v.normal = m_triangleNormalsRod[m_triangleIndicesRod[i+3]];
	//	v.texCoord = Eigen::Vector2f(1.0, 1.0);
	//	m_triangleVerticesRod.push_back(v);

	//	v.position = m_trianglePositionsRod[m_triangleIndicesRod[i+4]];
	//	v.normal = m_triangleNormalsRod[m_triangleIndicesRod[i+4]];
	//	v.texCoord = Eigen::Vector2f(0.0, 1.0);
	//	m_triangleVerticesRod.push_back(v);

	//	v.position = m_trianglePositionsRod[m_triangleIndicesRod[i+5]];
	//	v.normal = m_triangleNormalsRod[m_triangleIndicesRod[i+5]];
	//	v.texCoord = Eigen::Vector2f(1.0, 0.0);
	//	m_triangleVerticesRod.push_back(v);
	//}


	//for (Eigen::Vector3f v : m_triangleNormalsRod)
	//	std::cout << v << std::endl;		
	//std::cout << m_trianglePositionsRod.size() << std::endl;
	//std::cout << "Indices nr: " << m_triangleIndicesRod.size() << std::endl;
	//std::cout << "Vertices nr: " << m_triangleVerticesRod.size() << std::endl;
	
	m_surface.m_mesh.Buffer();

}

inline unsigned int RodSurface::AddUniqueElement(std::vector<Vertex>& vertices,
		Vertex& e)
{
	auto comp = [&e](Vertex& v)
	{
		//return e.position.isApprox(v.position);
		return e.position.isApprox(v.position) && e.texCoord.isApprox(v.texCoord);
		//return  e.texCoord.isApprox(v.texCoord);
	};

	auto iterator = find_if(vertices.begin(), vertices.end(), comp);
	if (iterator == vertices.end())
	{
		//e.normal = Eigen::Vector3f(0.0, 0.0, 0.0);
		vertices.push_back(e);
		return vertices.size() - 1;
	}
	else
		return std::distance(vertices.begin(), iterator);
}

void RodSurface::Draw(Camera& camera)
{
	m_surface.Draw(camera);
}
