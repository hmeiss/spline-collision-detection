#include "SplineCollDet.h"
#include <iostream>

//BezierDistance::BezierDistance(Bezier& b1, Bezier& b2, unsigned int maxSegments) : 
//	m_bezier1(b1), m_bezier2(b2), t1(0.0f), t2(0.0f)
//{
//	m_model = Eigen::Affine3f::Identity();
//
//	glGenVertexArrays(1, &m_VAO_Line);
//	glGenBuffers(1, &m_VBO);
//	glBindVertexArray(m_VAO_Line);
//	glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
//	glBufferData(GL_ARRAY_BUFFER, 3 * sizeof(float) *2*maxSegments, NULL, GL_DYNAMIC_DRAW);
//	glEnableVertexAttribArray(0);
//	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat), (GLvoid*)0);
//	glBindBuffer(GL_ARRAY_BUFFER, 0);
//	glBindVertexArray(0);
//}
//
//void BezierDistance::DistSampleCPU(int nSegments, float distLarger)
//{
//	float delta = 1.0 / float(nSegments);
//	std::vector<Eigen::Vector3f> pointsB1; 
//	std::vector<Eigen::Vector3f> pointsB2; 
//	pointsB1.reserve(nSegments + 1);
//	pointsB2.reserve(nSegments + 1);
//
//	for (int i=0;i<=nSegments;i++)
//	{
//		pointsB1.push_back(m_bezier1.m_model * m_bezier1(delta * i));
//		pointsB2.push_back(m_bezier2.m_model * m_bezier2(delta * i));
//	}
//
//	for (int i=0;i<=nSegments;i++)
//	{
//		float smallestDist = std::numeric_limits<float>().max();
//		int smallestJ = -1;
//		for (int j=0;j<=nSegments;j++)
//		{
//			float dist = (pointsB1[i]-pointsB2[j]).squaredNorm();
//			if (dist < smallestDist)
//			{
//				smallestDist = dist;
//				smallestJ = j;
//			}
//		}
//		//std::cout << smallestDist << std::endl;
//		if (smallestJ > -1 && smallestDist > distLarger * distLarger)
//			m_results.push_back(std::make_tuple(smallestDist, pointsB1[i], pointsB2[smallestJ]));
//	}
//}
//
//void BezierDistance::FindIntervals(int nBroadSegments, float distLarger, std::vector<float>& intervals)
//{
//	float delta = 1.0 / float(nBroadSegments);
//	std::vector<Eigen::Vector3f> pointsB1; 
//	std::vector<Eigen::Vector3f> pointsB2; 
//	pointsB1.reserve(nBroadSegments + 1);
//	pointsB2.reserve(nBroadSegments + 1);
//
//	for (int i=0;i<=nBroadSegments;i++)
//	{
//		pointsB1.push_back(m_bezier1.m_model * m_bezier1(delta * i));
//		pointsB2.push_back(m_bezier2.m_model * m_bezier2(delta * i));
//	}
//
//	std::vector<std::tuple<bool, float, float>> tmpInterval;
//	tmpInterval.reserve((nBroadSegments + 1) * (nBroadSegments + 1) + 2);
//
//	tmpInterval.push_back(std::make_tuple(false, 0, 0));
//
//	for (int i=0;i<=nBroadSegments;i++)
//	{
//		float smallestDist = std::numeric_limits<float>().max();
//		int smallestJ = -1;
//		for (int j=0;j<=nBroadSegments;j++)
//		{
//			float dist = (pointsB1[i]-pointsB2[j]).squaredNorm();
//			if (dist < smallestDist)
//			{
//				smallestDist = dist;
//				smallestJ = j;
//			}
//		}
//		//std::cout << smallestDist << std::endl;
//		if (smallestJ > -1 && smallestDist > distLarger * distLarger)
//			tmpInterval.push_back(std::make_tuple(true, i*delta, smallestJ*delta));
//		else
//			tmpInterval.push_back(std::make_tuple(false, i*delta, smallestJ*delta));
//	}
//
//	tmpInterval.push_back(std::make_tuple(false, 0, 0));
//
//	for (int i=1;i<tmpInterval.size();i++)
//	{
//		if (std::get<0>(tmpInterval[i]) != std::get<0>(tmpInterval[i-1]))
//		{	
//			intervals.push_back(std::get<1>(tmpInterval[i]));	
//			intervals.push_back(std::get<2>(tmpInterval[i]));	
//		}
//	}
//}
//
//void BezierDistance::DistAdaptiveSampleCPU(int nBroadSegments, int nNarrowSegments, float distLarger)
//{
//	std::vector<float> intervals;
//	FindIntervals(nBroadSegments, distLarger, intervals);
//	//std::cout << intervals.size() << std::endl;
//
//	float delta1 = (intervals[2]-intervals[0]) / float(nNarrowSegments);
//	float delta2 = (intervals[3]-intervals[1]) / float(nNarrowSegments);
//	std::vector<Eigen::Vector3f> pointsB1; 
//	std::vector<Eigen::Vector3f> pointsB2; 
//	pointsB1.reserve(nNarrowSegments + 1);
//	pointsB2.reserve(nNarrowSegments + 1);
//
//	//for (int i=0;i<=nNarrowSegments;i++)
//	//{
//	//	pointsB1.push_back(m_bezier1.m_model * m_bezier1(delta * i));
//	//	pointsB2.push_back(m_bezier2.m_model * m_bezier2(delta * i));
//	//}
//	
//	for (float i=intervals[0];i<=intervals[2];i+=delta1)
//		pointsB1.push_back(m_bezier1.m_model * m_bezier1(i));
//	
//	for (float j=intervals[1];j<=intervals[3];j+=delta2)
//		pointsB2.push_back(m_bezier2.m_model * m_bezier2(j));
//
//	//for (float i=intervals[0];i<=intervals[2];i+=delta1)
//	//{
//	//	float smallestDist = std::numeric_limits<float>().max();
//	//	float smallestJ = -1.0f;
//	//	for (float j=intervals[1];j<=intervals[3];j+=delta2)
//	//	{
//	//		float dist = ((m_bezier1.m_model * m_bezier1(i)) - (m_bezier2.m_model * m_bezier2(j))).squaredNorm();
//	//		if (dist < smallestDist)
//	//		{
//	//			smallestDist = dist;
//	//			smallestJ = j;
//	//		}
//	//	}
//	//	//std::cout << smallestDist << std::endl;
//	//	if (smallestJ > -1 && smallestDist > distLarger * distLarger)
//	//		m_results.push_back(std::make_tuple(smallestDist, (m_bezier1.m_model * m_bezier1(i)), (m_bezier2.m_model * m_bezier2(smallestJ))));
//	//}
//	
//	for (int i=0;i<=nNarrowSegments;i++)
//	{
//		float smallestDist = std::numeric_limits<float>().max();
//		int smallestJ = -1;
//		for (int j=0;j<=nNarrowSegments;j++)
//		{
//			float dist = (pointsB1[i]-pointsB2[j]).squaredNorm();
//			if (dist < smallestDist)
//			{
//				smallestDist = dist;
//				smallestJ = j;
//			}
//		}
//		//std::cout << smallestDist << " | " << distLarger*distLarger << std::endl;
//		//std::cout << smallestDist << std::endl;
//		if (smallestJ > -1 && smallestDist > distLarger * distLarger)
//			m_results.push_back(std::make_tuple(smallestDist, pointsB1[i], pointsB2[smallestJ]));
//	}
//	//std::cout << pointsB1.size() << std::endl;
//	//std::cout << pointsB2.size() << std::endl;
//	//std::cout << m_results.size() << std::endl;
//}
//
//float BezierDistance::Solve()
//{
//	return 0;	
//}
//
//void BezierDistance::GenerateLines()
//{
//	m_lines.clear();
//	//Eigen::Affine3f worldToModel1 = m_bezier1.m_model.inverse();
//	//Eigen::Affine3f worldToModel2 = m_bezier2.m_model.inverse();
//	for (auto e : m_results)
//	{
//		m_lines.emplace_back(std::get<1>(e));
//		m_lines.emplace_back(std::get<2>(e));
//	}
//}
//
//void BezierDistance::GenerateLinesFromSurface()
//{
//	m_lines.clear();
//	//Eigen::Affine3f worldToModel1 = m_bezier1.m_model.inverse();
//	//Eigen::Affine3f worldToModel2 = m_bezier2.m_model.inverse();
//	
//	//float r1 = m_bezier1.m_radiusRod * m_bezier1.m_radiusRod; 
//	//float r2 = m_bezier2.m_radiusRod * m_bezier2.m_radiusRod; 
//	float r1 = m_bezier1.m_radiusRod;
//	float r2 = m_bezier2.m_radiusRod;
//	
//	for (auto e : m_results)
//	{
//		Eigen::Vector3f firstPoint, secondPoint;
//		Eigen::Vector3f p1 = std::get<1>(e);
//		Eigen::Vector3f p2 = std::get<2>(e);
//
//		float dist = (p2-p1).norm();
//
//		float t1 = r1 / dist;
//		firstPoint = p1 + t1 * (p2-p1);
//		float t2 = (dist-r2) / dist;
//		secondPoint = p1 + t2 * (p2-p1);
//
//		m_lines.emplace_back(firstPoint);
//		m_lines.emplace_back(secondPoint);
//	}
//}
//
//void BezierDistance::Draw(Eigen::Matrix4f viewProjection)
//{
//	Eigen::Matrix4f mvp = viewProjection * m_model.matrix();
//	glUniformMatrix4fv(m_mvpID, 1, GL_FALSE, mvp.data());
//
//	glUniform4fv(m_colorID, 1, m_color.data());
//
//	glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
//	glBufferSubData(GL_ARRAY_BUFFER, 0, 3 * sizeof(float) * m_lines.size(), m_lines.data());
//	glBindBuffer(GL_ARRAY_BUFFER, 0);
//
//	glBindVertexArray(m_VAO_Line);
//	glDrawArrays(GL_LINES, 0, m_lines.size());
//	glBindVertexArray(0);
//}
//
//
//CatmullRomDistance::CatmullRomDistance(CatmullRom& b1, CatmullRom& b2, unsigned int maxSegments) : 
//	m_catmullRom1(b1), m_catmullRom2(b2), t1(0.0f), t2(0.0f)
//{
//	m_model = Eigen::Affine3f::Identity();
//
//	glGenVertexArrays(1, &m_VAO_Line);
//	glGenBuffers(1, &m_VBO);
//	glBindVertexArray(m_VAO_Line);
//	glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
//	glBufferData(GL_ARRAY_BUFFER, 3 * sizeof(float) *2*maxSegments, NULL, GL_DYNAMIC_DRAW);
//	glEnableVertexAttribArray(0);
//	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat), (GLvoid*)0);
//	glBindBuffer(GL_ARRAY_BUFFER, 0);
//	glBindVertexArray(0);
//}
//
//void CatmullRomDistance::DistSampleCPU(int nSegments, float distLarger)
//{
//	//float delta = 1.0 / float(nSegments);
//	//std::vector<Eigen::Vector3f> pointsB1; 
//	//std::vector<Eigen::Vector3f> pointsB2; 
//	//pointsB1.reserve(nSegments + 1);
//	//pointsB2.reserve(nSegments + 1);
//
//	m_catmullRom1.m_nSegments = nSegments;
//	m_catmullRom2.m_nSegments = nSegments;
//	m_catmullRom1.InterpolateSpline();
//	m_catmullRom2.InterpolateSpline();
//
//	//for (int i=0;i<=nSegments;i++)
//	//{
//	//	pointsB1.push_back(m_catmullRom1.m_model * m_catmullRom1(delta * i));
//	//	pointsB2.push_back(m_catmullRom2.m_model * m_catmullRom2(delta * i));
//	//}
//
//	//for (int i=0;i<=nSegments;i++)
//	//{
//	//	float smallestDist = std::numeric_limits<float>().max();
//	//	int smallestJ = -1;
//	//	for (int j=0;j<=nSegments;j++)
//	//	{
//	//		float dist = (pointsB1[i]-pointsB2[j]).squaredNorm();
//	//		if (dist < smallestDist)
//	//		{
//	//			smallestDist = dist;
//	//			smallestJ = j;
//	//		}
//	//	}
//	//	//std::cout << smallestDist << std::endl;
//	//	if (smallestJ > -1 && smallestDist > distLarger * distLarger)
//	//		m_results.push_back(std::make_tuple(smallestDist, pointsB1[i], pointsB2[smallestJ]));
//	//}
//	
//	for (int i=0;i<m_catmullRom1.m_splinePoints.size();i++)
//	{
//		float smallestDist = std::numeric_limits<float>().max();
//		int smallestJ = -1;
//		for (int j=0;j<=m_catmullRom2.m_splinePoints.size();j++)
//		{
//			float dist = (m_catmullRom1.m_splinePoints[i]-m_catmullRom2.m_splinePoints[j]).squaredNorm();
//			if (dist < smallestDist)
//			{
//				smallestDist = dist;
//				smallestJ = j;
//			}
//		}
//		//std::cout << smallestDist << std::endl;
//		if (smallestJ > -1 && smallestDist > distLarger * distLarger)
//			m_results.push_back(std::make_tuple(smallestDist, m_catmullRom1.m_splinePoints[i], m_catmullRom2.m_splinePoints[smallestJ]));
//	}
//}
//
//void CatmullRomDistance::FindIntervals(int nBroadSegments, float distLarger, std::vector<float>& intervals)
//{
//	//float delta = 1.0 / float(nBroadSegments);
//	//std::vector<Eigen::Vector3f> pointsB1; 
//	//std::vector<Eigen::Vector3f> pointsB2; 
//	//pointsB1.reserve(nBroadSegments + 1);
//	//pointsB2.reserve(nBroadSegments + 1);
//
//	//for (int i=0;i<=nBroadSegments;i++)
//	//{
//	//	pointsB1.push_back(m_catmullRom1.m_model * m_catmullRom1(delta * i));
//	//	pointsB2.push_back(m_catmullRom2.m_model * m_catmullRom2(delta * i));
//	//}
//
//	//std::vector<std::tuple<bool, float, float>> tmpInterval;
//	//tmpInterval.reserve((nBroadSegments + 1) * (nBroadSegments + 1) + 2);
//
//	//tmpInterval.push_back(std::make_tuple(false, 0, 0));
//
//	//for (int i=0;i<=nBroadSegments;i++)
//	//{
//	//	float smallestDist = std::numeric_limits<float>().max();
//	//	int smallestJ = -1;
//	//	for (int j=0;j<=nBroadSegments;j++)
//	//	{
//	//		float dist = (pointsB1[i]-pointsB2[j]).squaredNorm();
//	//		if (dist < smallestDist)
//	//		{
//	//			smallestDist = dist;
//	//			smallestJ = j;
//	//		}
//	//	}
//	//	//std::cout << smallestDist << std::endl;
//	//	if (smallestJ > -1 && smallestDist > distLarger * distLarger)
//	//		tmpInterval.push_back(std::make_tuple(true, i*delta, smallestJ*delta));
//	//	else
//	//		tmpInterval.push_back(std::make_tuple(false, i*delta, smallestJ*delta));
//	//}
//
//	//tmpInterval.push_back(std::make_tuple(false, 0, 0));
//
//	//for (int i=1;i<tmpInterval.size();i++)
//	//{
//	//	if (std::get<0>(tmpInterval[i]) != std::get<0>(tmpInterval[i-1]))
//	//	{	
//	//		intervals.push_back(std::get<1>(tmpInterval[i]));	
//	//		intervals.push_back(std::get<2>(tmpInterval[i]));	
//	//	}
//	//}
//}
//
//void CatmullRomDistance::DistAdaptiveSampleCPU(int nBroadSegments, int nNarrowSegments, float distLarger)
//{
////	std::vector<float> intervals;
////	FindIntervals(nBroadSegments, distLarger, intervals);
////	//std::cout << intervals.size() << std::endl;
////
////	float delta1 = (intervals[2]-intervals[0]) / float(nNarrowSegments);
////	float delta2 = (intervals[3]-intervals[1]) / float(nNarrowSegments);
////	std::vector<Eigen::Vector3f> pointsB1; 
////	std::vector<Eigen::Vector3f> pointsB2; 
////	pointsB1.reserve(nNarrowSegments + 1);
////	pointsB2.reserve(nNarrowSegments + 1);
////
////	//for (int i=0;i<=nNarrowSegments;i++)
////	//{
////	//	pointsB1.push_back(m_catmullRom1.m_model * m_catmullRom1(delta * i));
////	//	pointsB2.push_back(m_catmullRom2.m_model * m_catmullRom2(delta * i));
////	//}
////	
////	for (float i=intervals[0];i<=intervals[2];i+=delta1)
////		pointsB1.push_back(m_catmullRom1.m_model * m_catmullRom1(i));
////	
////	for (float j=intervals[1];j<=intervals[3];j+=delta2)
////		pointsB2.push_back(m_catmullRom2.m_model * m_catmullRom2(j));
////
////	//for (float i=intervals[0];i<=intervals[2];i+=delta1)
////	//{
////	//	float smallestDist = std::numeric_limits<float>().max();
////	//	float smallestJ = -1.0f;
////	//	for (float j=intervals[1];j<=intervals[3];j+=delta2)
////	//	{
////	//		float dist = ((m_catmullRom1.m_model * m_catmullRom1(i)) - (m_catmullRom2.m_model * m_catmullRom2(j))).squaredNorm();
////	//		if (dist < smallestDist)
////	//		{
////	//			smallestDist = dist;
////	//			smallestJ = j;
////	//		}
////	//	}
////	//	//std::cout << smallestDist << std::endl;
////	//	if (smallestJ > -1 && smallestDist > distLarger * distLarger)
////	//		m_results.push_back(std::make_tuple(smallestDist, (m_catmullRom1.m_model * m_catmullRom1(i)), (m_catmullRom2.m_model * m_catmullRom2(smallestJ))));
////	//}
////	
////	for (int i=0;i<=nNarrowSegments;i++)
////	{
////		float smallestDist = std::numeric_limits<float>().max();
////		int smallestJ = -1;
////		for (int j=0;j<=nNarrowSegments;j++)
////		{
////			float dist = (pointsB1[i]-pointsB2[j]).squaredNorm();
////			if (dist < smallestDist)
////			{
////				smallestDist = dist;
////				smallestJ = j;
////			}
////		}
////		//std::cout << smallestDist << " | " << distLarger*distLarger << std::endl;
////		//std::cout << smallestDist << std::endl;
////		if (smallestJ > -1 && smallestDist > distLarger * distLarger)
////			m_results.push_back(std::make_tuple(smallestDist, pointsB1[i], pointsB2[smallestJ]));
////	}
////	//std::cout << pointsB1.size() << std::endl;
////	//std::cout << pointsB2.size() << std::endl;
////	//std::cout << m_results.size() << std::endl;
//}
//
//float CatmullRomDistance::Solve()
//{
//	return 0;	
//}
//
//void CatmullRomDistance::GenerateLines()
//{
//	m_lines.clear();
//	//Eigen::Affine3f worldToModel1 = m_catmullRom1.m_model.inverse();
//	//Eigen::Affine3f worldToModel2 = m_catmullRom2.m_model.inverse();
//	for (auto e : m_results)
//	{
//		m_lines.emplace_back(std::get<1>(e));
//		m_lines.emplace_back(std::get<2>(e));
//	}
//}
//
//void CatmullRomDistance::GenerateLinesFromSurface()
//{
//	m_lines.clear();
//	//Eigen::Affine3f worldToModel1 = m_catmullRom1.m_model.inverse();
//	//Eigen::Affine3f worldToModel2 = m_catmullRom2.m_model.inverse();
//	
//	//float r1 = m_catmullRom1.m_radiusRod * m_catmullRom1.m_radiusRod; 
//	//float r2 = m_catmullRom2.m_radiusRod * m_catmullRom2.m_radiusRod; 
//	float r1 = m_catmullRom1.m_radiusRod;
//	float r2 = m_catmullRom2.m_radiusRod;
//	
//	for (auto e : m_results)
//	{
//		Eigen::Vector3f firstPoint, secondPoint;
//		Eigen::Vector3f p1 = std::get<1>(e);
//		Eigen::Vector3f p2 = std::get<2>(e);
//
//		float dist = (p2-p1).norm();
//
//		float t1 = r1 / dist;
//		firstPoint = p1 + t1 * (p2-p1);
//		float t2 = (dist-r2) / dist;
//		secondPoint = p1 + t2 * (p2-p1);
//
//		m_lines.emplace_back(firstPoint);
//		m_lines.emplace_back(secondPoint);
//	}
//}
//
//void CatmullRomDistance::Draw(Eigen::Matrix4f viewProjection)
//{
//	Eigen::Matrix4f mvp = viewProjection * m_model.matrix();
//	glUniformMatrix4fv(m_mvpID, 1, GL_FALSE, mvp.data());
//
//	glUniform4fv(m_colorID, 1, m_color.data());
//
//	glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
//	glBufferSubData(GL_ARRAY_BUFFER, 0, 3 * sizeof(float) * m_lines.size(), m_lines.data());
//	glBindBuffer(GL_ARRAY_BUFFER, 0);
//
//	glBindVertexArray(m_VAO_Line);
//	glDrawArrays(GL_LINES, 0, m_lines.size());
//	glBindVertexArray(0);
//}

// General Dist Sampling
// TODO distLarger not used
void DistSampleCPU(std::vector<Eigen::Vector3f>& pointsA, std::vector<Eigen::Vector3f>& pointsB,
		float distLarger, std::unordered_map<Eigen::Vector3f*, std::pair<float, Eigen::Vector3f*>>& pointsLargerDist)
{
	//distLarger = distLarger * distLarger;
	unsigned int pointsAsize = pointsA.size();
	unsigned int pointsBsize = pointsB.size();
	for (unsigned int i=0;i<pointsAsize;i++)
	{
		float smallestDist = std::numeric_limits<float>().max();
		int smallestJ = -1;
		for (int j=0;j<pointsBsize;j++)
		{
			const float dist = (pointsA[i]-pointsB[j]).squaredNorm();
			if (dist < smallestDist)
			{
				smallestDist = dist;
				smallestJ = j;
			}
		}
		// Found local smallest dist
		

		// Update Global State
		auto it = pointsLargerDist.find(&pointsA[i]);
		if (it != pointsLargerDist.end())
		{
			if (smallestDist < it->second.first) 
			{
				it->second = std::make_pair(smallestDist, &pointsB[smallestJ]);
			}
		}
		else
		{
			pointsLargerDist[&pointsA[i]] = std::make_pair(smallestDist, &pointsB[smallestJ]);
		}

		//it = pointsLargerDist.find(&pointsB[smallestJ]);
		//if (it != pointsLargerDist.end())
		//{
		//	if (smallestDist < it->second.first) 
		//	{
		//		it->second = std::make_pair(smallestDist, &pointsA[i]);
		//	}
		//}
		//else
		//{
		//	pointsLargerDist[&pointsB[smallestJ]] = std::make_pair(smallestDist, &pointsA[i]);
		//}
		
		//std::cout << smallestDist << std::endl;
		//if (smallestJ > -1 && smallestDist > distLarger)
		//{
		//	auto itA = pointsLargerDist.find(&pointsA[i]);
		//	auto itB = pointsLargerDist.find(&pointsB[smallestJ]);
		//	if (itA == pointsLargerDist.end() && itB == pointsLargerDist.end())
		//	{
		//		pointsLargerDist[&pointsA[i]] = std::make_pair(smallestDist, &pointsB[smallestJ]);
		//		pointsLargerDist[&pointsB[smallestJ]] = std::make_pair(smallestDist, &pointsA[i]);
		//	}
		//	else if (itA != pointsLargerDist.end() && itB == pointsLargerDist.end())
		//	{
		//		if (itA->second.first < 
		//		//if (smallestDist < it->second.first) 
		//		//{
		//		//	it->second = std::make_pair(smallestDist, &pointsB[smallestJ]);
		//		//}
		//	}

		//	//it = pointsLargerDist.find(&pointsB[smallestJ]);
		//	//if (it == pointsLargerDist.end())
		//	//{
		//	//	pointsLargerDist[&pointsB[smallestJ]] = std::make_pair(smallestDist, &pointsA[i]);
		//	//}
		//	//else
		//	//{
		//	//	if (smallestDist < it->second.first) 
		//	//	{
		//	//		it->second = std::make_pair(smallestDist, &pointsA[i]);
		//	//	}
		//	//}
		//	//pointsLargerDist.push_back(pointsA[i]);
		//	//pointsLargerDist.push_back(pointsB[smallestJ]);
		//}
	}
}


void DistSampleCPUParallel(std::vector<Eigen::Vector3f>& pointsA, std::vector<Eigen::Vector3f>& pointsB,
		std::unordered_map<Eigen::Vector3f*, std::pair<float, Eigen::Vector3f*>>& pointsLargerDist, std::mutex& mutex)
{
	unsigned int pointsAsize = pointsA.size();
	unsigned int pointsBsize = pointsB.size();
	for (unsigned int i=0;i<pointsAsize;i++)
	{
		float smallestDist = std::numeric_limits<float>().max();
		int smallestJ = -1;
		for (int j=0;j<pointsBsize;j++)
		{
			const float dist = (pointsA[i]-pointsB[j]).squaredNorm();
			if (dist < smallestDist)
			{
				smallestDist = dist;
				smallestJ = j;
			}
		}
		// Found local smallest dist
		

		// Update Global State
		auto it = pointsLargerDist.find(&pointsA[i]);
		if (it != pointsLargerDist.end())
		{
			if (smallestDist < it->second.first) 
			{
				it->second = std::make_pair(smallestDist, &pointsB[smallestJ]);
			}
		}
		else
		{
			mutex.lock();
			pointsLargerDist[&pointsA[i]] = std::make_pair(smallestDist, &pointsB[smallestJ]);
			mutex.unlock();
		}

		//it = pointsLargerDist.find(&pointsB[smallestJ]);
		//if (it != pointsLargerDist.end())
		//{
		//	if (smallestDist < it->second.first) 
		//	{
		//		it->second = std::make_pair(smallestDist, &pointsA[i]);
		//	}
		//}
		//else
		//{
		//	pointsLargerDist[&pointsB[smallestJ]] = std::make_pair(smallestDist, &pointsA[i]);
		//}
		
		//std::cout << smallestDist << std::endl;
		//if (smallestJ > -1 && smallestDist > distLarger)
		//{
		//	auto itA = pointsLargerDist.find(&pointsA[i]);
		//	auto itB = pointsLargerDist.find(&pointsB[smallestJ]);
		//	if (itA == pointsLargerDist.end() && itB == pointsLargerDist.end())
		//	{
		//		pointsLargerDist[&pointsA[i]] = std::make_pair(smallestDist, &pointsB[smallestJ]);
		//		pointsLargerDist[&pointsB[smallestJ]] = std::make_pair(smallestDist, &pointsA[i]);
		//	}
		//	else if (itA != pointsLargerDist.end() && itB == pointsLargerDist.end())
		//	{
		//		if (itA->second.first < 
		//		//if (smallestDist < it->second.first) 
		//		//{
		//		//	it->second = std::make_pair(smallestDist, &pointsB[smallestJ]);
		//		//}
		//	}

		//	//it = pointsLargerDist.find(&pointsB[smallestJ]);
		//	//if (it == pointsLargerDist.end())
		//	//{
		//	//	pointsLargerDist[&pointsB[smallestJ]] = std::make_pair(smallestDist, &pointsA[i]);
		//	//}
		//	//else
		//	//{
		//	//	if (smallestDist < it->second.first) 
		//	//	{
		//	//		it->second = std::make_pair(smallestDist, &pointsA[i]);
		//	//	}
		//	//}
		//	//pointsLargerDist.push_back(pointsA[i]);
		//	//pointsLargerDist.push_back(pointsB[smallestJ]);
		//}
	}
}

void DistSampleCPU_old(std::vector<Eigen::Vector3f>& pointsA, std::vector<Eigen::Vector3f>& pointsB,
		float distLarger, std::vector<Eigen::Vector3f>& pointsLargerDist)
{
	distLarger = distLarger * distLarger;
	for (int i=0;i<pointsA.size();i++)
	{
		float smallestDist = std::numeric_limits<float>().max();
		int smallestJ = -1;
		for (int j=0;j<pointsB.size();j++)
		{
			float dist = (pointsA[i]-pointsB[j]).squaredNorm();
			if (dist < smallestDist)
			{
				smallestDist = dist;
				smallestJ = j;
			}
		}
		//std::cout << smallestDist << std::endl;
		if (smallestJ > -1 && smallestDist > distLarger)
		{
			pointsLargerDist.push_back(pointsA[i]);
			pointsLargerDist.push_back(pointsB[smallestJ]);
		}
	}
}


//DistSampleBilinearCPU(a->splinePoints, a->radiusRod, b->radiusLines, result.linePoints);
void DistSampleBilinearCPU(std::vector<Eigen::Vector3f>& splinePoints, const float radiusRod,
		std::unordered_map<Eigen::Vector3f*, std::pair<float, Eigen::Vector3f*>>& endoColonMap,
		std::unordered_map<Eigen::Vector3f*, std::vector<std::pair<Eigen::Vector3f,Eigen::Vector3f>>>& colonRadiiMap,
		std::vector<Eigen::Vector3f>& linePoints)
{
	const float radius2 = radiusRod * radiusRod;
	const unsigned int splineSegments = splinePoints.size();
	const unsigned int circleSegments = colonRadiiMap[endoColonMap[&(splinePoints[0])].second].size();
	//std::pair<float, Eigen::Vector3f*> pair = endoColonMap[(&splinePoints[0])];
	//endoColonMap[(&splinePoints[0])];
	//Eigen::Vector3f* colonP = ;
	//std::vector<std::pair<Eigen::Vector3f,Eigen::Vector3f>>& a = colonRadiiMap[colonP];
	//const unsigned int circleSegments = colonRadiiMap[endoColonMap[&(splinePoints[0])].second][0].size();
	//int counterRoland = 0;
	for (unsigned int i=0; i<splineSegments; i++)
	{
		std::vector<std::pair<Eigen::Vector3f,Eigen::Vector3f>>& radiusLines = colonRadiiMap[endoColonMap[&(splinePoints[i])].second];
		for (unsigned int j=0; j<circleSegments; j++)
		{
			//const float dist = DistancePointLineSquared(radiusLines[i][j].first, radiusLines[i][j].second, splinePoints[i]);
			const Eigen::Vector3f& v = radiusLines[j].second - radiusLines[j].first;
			const Eigen::Vector3f& w = splinePoints[i] - radiusLines[j].first;
			float c1,c2;
			Eigen::Vector3f Pb;
			float dist;
			const Eigen::Vector3f* shortestPointToLine;
			if ( (c1 = w.dot(v)) <= 0.0f )
			{
				//if ((splinePoints[i]-radiusLines[i][j].first).squaredNorm() < radius2) {
				//	
				//}
				dist = (splinePoints[i]-radiusLines[j].first).squaredNorm();
				shortestPointToLine = &radiusLines[j].first; 
			}	
			else if ( (c2 = v.dot(v)) <= c1 )
			{
				//return (p-lineP1).squaredNorm();
				dist = (splinePoints[i]-radiusLines[j].second).squaredNorm(); 
				shortestPointToLine = &radiusLines[j].second; 
			}
			else
			{
				const float b = c1 / c2;
				Pb = radiusLines[j].first + b*v;
				dist = (splinePoints[i]-Pb).squaredNorm();
				shortestPointToLine = &Pb;
			}

			if (dist < radius2) // Collision
			//if (dist < radiusRod) // Collision
			{
				//std::cout << dist << std::endl;
				//
				//linePoints.push_back(splinePoints[i]);
				//if (counterRoland == 20)
				//{
				//	linePoints.push_back(radiusLines[i][j].second * 3);
				//	std::cout << "Line P0" << std::endl;
				//	std::cout << radiusLines[i][j].first << std::endl;
				//	std::cout << "Line P1" << std::endl;
				//	std::cout << radiusLines[i][j].second << std::endl;
				//	std::cout << "Spline P" << std::endl;
				//	std::cout << splinePoints[i] << std::endl;
				//	std::cout << "R" << std::endl;
				//	std::cout << radiusLines[i][j].second - radiusLines[i][j].first << std::endl;
				//}
				//else
				//	linePoints.push_back(radiusLines[i][j].second );
				//counterRoland++;
				linePoints.push_back(splinePoints[i]);
				linePoints.push_back(*shortestPointToLine);
				//linePoints.push_back(radiusLines[i][j].first);

				//const Eigen::Vector3f AP = splinePoints[i] - radiusLines[i][j].first;
				//const Eigen::Vector3f AB = radiusLines[i][j].second - radiusLines[i][j].first;
				//linePoints.push_back(radiusLines[i][j].first + (AP.dot(AB)/AB.dot(AB)) * AB);
				//const Eigen::Vector3f N = (radiusLines[i][j].second - radiusLines[i][j].first).normalized();
				//const float l = ((splinePoints[i]- radiusLines[i][j].first).dot(radiusLines[i][j].second - radiusLines[i][j].first))/(radiusLines[i][j].second - radiusLines[i][j].first).norm();
				//linePoints.push_back(N*l+radiusLines[i][j].first);


				//linePoints.push_back(radiusLines[i][j].second);
				//linePoints.push_back(radiusLines[i][j].first);

			}
		}
	}

}

float DistancePointLineSquared(const Eigen::Vector3f lineP0, const Eigen::Vector3f lineP1, const Eigen::Vector3f p)
{
	//return (((lineP1-lineP0).normalized()).cross(p-lineP0)).squaredNorm();
	//return (((lineP1-lineP0).normalized()).cross(p-lineP0)).norm();
	const Eigen::Vector3f v =  lineP1- lineP0;
	const Eigen::Vector3f w = p - lineP0;
	float c1,c2;
	if ( (c1 = w.dot(v)) <= 0.0f )
	{
		return (p-lineP0).squaredNorm();
	}
	if ( (c2 = v.dot(v)) <= c1 )
	{
		return (p-lineP1).squaredNorm();
	}

	const float b = c1 / c2;
	const Eigen::Vector3f Pb = lineP0 + b*v;
	return (p-Pb).squaredNorm();
}

