#ifndef SPLINE_HELPER_H
#define SPLINE_HELPER_H

#include <vector>
#include <Eigen/Core>
#include <Eigen/Geometry>

//typedef SplineModel std::vector<std::pair<Eigen::Vector3f, std::vector<Eigen::Vector3f>>>;

//struct SplineModel
//{
//	std::vector<Eigen::Vector3f> controlPoints;
//	std::vector<std::vector<float>> controlRadii;
//
//	std::vector<std::vector<Eigen::Vector3f>> controlRadiiPos;
//};

struct SplineModel
{
	std::vector<Eigen::Vector3f> controlPoints;
	std::vector<std::vector<Eigen::Vector3f>> controlRadii;

	std::vector<std::vector<Eigen::Vector3f>> controlRadiiPos;
	float uniformRadius {0.0f};
};


void GenerateControlRadii(const float minRadius, const float maxRadius,
		const unsigned int circleSegments, SplineModel& splineModel);
void GenerateControlRadiiXY(const float minRadius, const float maxRadius,
		const unsigned int circleSegments, SplineModel& splineModel);

void CalcGradient(std::vector<Eigen::Vector3f>& pointsIn, std::vector<Eigen::Vector3f>& pointsOut);
void ParallelTransportAlgorithm(std::vector<Eigen::Vector3f>& tangents,
		std::vector<Eigen::Vector3f>& normals, std::vector<Eigen::Vector3f>& bi);
void LoadControlPoints(const std::string& filePath, std::vector<Eigen::Vector3f>& controlPoints);
void LoadSplineModel(const std::string& filePath, SplineModel& splineModel);
void AddFirstAndLastControlPoint(std::vector<Eigen::Vector3f>& controlPoints);

void TransformSplineModelToUniformRadius(SplineModel& splineModel, const float radius);

float RandomNumber(float Min, float Max);

#endif
