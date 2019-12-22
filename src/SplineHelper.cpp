#include "SplineHelper.h"
#include <iostream>
#include <fstream>
#include <sstream>

//void GenerateControlRadii(const float minRadius, const float maxRadius,
//		const unsigned int circleSegments, SplineModel& splineModel)
//{
//	splineModel.controlRadii.resize(splineModel.controlPoints.size());
//	const float deltaRadius = maxRadius - minRadius;
//	for (int i=0; i<splineModel.controlPoints.size(); i++)
//	{
//		const float radius = minRadius + std::pow(std::sin(static_cast<float>(i) * M_PI/4.0f), 2) * deltaRadius;
//		for (int j=0; j<circleSegments; j++)
//		{
//			splineModel.controlRadii[i].push_back(radius);
//		}
//	}
//}
//
//void GenerateControlRadiiXY(const float minRadius, const float maxRadius,
//		const unsigned int circleSegments, SplineModel& splineModel)
//{
//	std::srand(1338);
//	splineModel.controlRadii.resize(splineModel.controlPoints.size());
//	const float deltaRadius = maxRadius - minRadius;
//	for (int i=0; i<splineModel.controlPoints.size(); i++)
//	{
//		const float radius = minRadius + std::pow(std::sin(static_cast<float>(i) * M_PI/4.0f), 2) * deltaRadius;
//		for (int j=0; j<circleSegments; j++)
//		{
//			//float radiusSegment = radius + radius * std::sin(static_cast<float>(j) * M_PI/2.0f) * 0.1f; // 10%
//			float radiusSegment = radius + radius * std::sin(static_cast<float>(j) * M_PI/4.0f) * RandomNumber(0.01f, 0.3f); // 10%
//			splineModel.controlRadii[i].push_back(radiusSegment);
//			//if (i==0)
//			//{
//			//	//std::cout << "j=" << j << " : radius=" << radiusSegment << std::endl;
//			//	std::cout << RandomNumber(0.1f, 0.3f) << std::endl;
//			//}
//		}
//	}
//}

void CalcGradient(std::vector<Eigen::Vector3f>& pointsIn, std::vector<Eigen::Vector3f>& pointsOut)
{
	// Calc gradient between first,last (n-2 points)
	size_t n = pointsIn.size();
	//pointsOut.emplace_back((pointsIn[1]-pointsIn[0]).normalized());
	for (int i=1; i<n-1; i++)
	{
		pointsOut.emplace_back((pointsIn[i+1] - pointsIn[i-1]).normalized());
	}
	// Now add gradient for first and last point 
	pointsOut.insert(pointsOut.begin(), (pointsIn[1]-pointsIn[0]).normalized());
	pointsOut.emplace_back((pointsIn[n-1]-pointsIn[n-2]).normalized());
}

void AddFirstAndLastControlPoint(std::vector<Eigen::Vector3f>& controlPoints)
{
	// Calc gradient between first,last (n-2 points)
	size_t n = controlPoints.size();

	if (n > 3)
	{
		Eigen::Vector3f firstPoint, lastPoint;
		firstPoint = ((controlPoints[1] - controlPoints[0]) * -1) + controlPoints[0];
		lastPoint = ((controlPoints[n-2] - controlPoints[n-1]) * -1) + controlPoints[n-1];

		controlPoints.insert(controlPoints.begin(), firstPoint);
		controlPoints.push_back(lastPoint);
	}
}

// Need initial values for each
void ParallelTransportAlgorithm(std::vector<Eigen::Vector3f>& tangents,
		std::vector<Eigen::Vector3f>& normals, std::vector<Eigen::Vector3f>& bi)
{
	for (int i=0; i<tangents.size()-1; i++)
	{
		Eigen::Vector3f B = tangents[i].cross(tangents[i+1]);
		if (B.squaredNorm() == 0)
		{
			normals.push_back(normals[i]);
		}
		else
		{
			B.normalize();
			float phi = std::acos(tangents[i].dot(tangents[i+1]));	
			normals.emplace_back((Eigen::AngleAxisf(phi, B) * normals[i]).normalized());
		}
		bi.emplace_back((tangents[i+1].cross(normals[i+1])).normalized());
	}
}

void LoadControlPoints(const std::string& filePath, std::vector<Eigen::Vector3f>& controlPoints)
{
	//std::cout << controlPoints.size() << std::endl;
	//std::ifstream file(filePath);
	//float x,y,z;
	//while (!file.eof())
	//{
	//	file >> x >> y >> z;
	//	controlPoints.emplace_back(Eigen::Vector3f(x,y,z));
	//}
	//file.close();
	
	std::ifstream file(filePath);
	if (file.is_open())
	{
		std::string line;
		float x,y,z;
		while (getline(file, line))
		{
			std::istringstream iss(line);
			iss >> x >> y >> z;
			controlPoints.emplace_back(Eigen::Vector3f(x,y,z));
		}
	}
	else
	{
		std::cout << "Error reading control points: " << filePath << std::endl;
	}
}

void LoadSplineModel(const std::string& filePath, SplineModel& splineModel)
{
	std::ifstream file(filePath);
	if (file.is_open())
	{
		std::string line;
		unsigned int n = 0; // n control points
		unsigned int m = 0; // m vectors per control point
		std::getline(file, line);
		std::istringstream iss(line);
		iss >> n >> m;
		//std::cout << n << std::endl;
		//std::cout << m << std::endl;

		splineModel.controlPoints.reserve(n);
		splineModel.controlRadii.resize(n);

		for (unsigned int i=0; i<n; ++i)
		{
			float x,y,z;
			std::getline(file, line);
			std::istringstream issControlPoint(line);
			issControlPoint >> x >> y >> z;
			splineModel.controlPoints.emplace_back(Eigen::Vector3f(x,y,z));
			splineModel.controlRadii[i].reserve(m);
	
			for (unsigned int j=0; j<m; ++j)
			{
				std::getline(file, line);
				std::istringstream issControlRadii(line);
				issControlRadii >> x >> y >> z;
				splineModel.controlRadii[i].emplace_back(Eigen::Vector3f(x,y,z));	
			}
		}
	}
	else
	{
		std::cout << "Error reading control points: " << filePath << std::endl;
	}
}


void TransformSplineModelToUniformRadius(SplineModel& splineModel, const float radius)
{
	splineModel.uniformRadius = radius;
	const size_t numControlPoints = splineModel.controlRadii.size();
	const size_t numControlPointRadii = splineModel.controlRadii[0].size();
	for (size_t i=0; i<numControlPoints; ++i)
		for (size_t j=0; j<numControlPointRadii; ++j)
			splineModel.controlRadii[i][j] = splineModel.controlRadii[i][j].normalized() * radius;
}

float RandomNumber(float Min, float Max)
{
	return ((float(std::rand()) / float(RAND_MAX)) * (Max - Min)) + Min;
}
