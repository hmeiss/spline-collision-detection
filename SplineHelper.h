#ifndef SPLINE_HELPER_H
#define SPLINE_HELPER_H

#include <vector>
#include <Eigen/Core>
#include <Eigen/Geometry>

void CalcGradient(std::vector<Eigen::Vector3f>& pointsIn, std::vector<Eigen::Vector3f>& pointsOut);

void ParallelTransportAlgorithm(std::vector<Eigen::Vector3f>& tangents,
		std::vector<Eigen::Vector3f>& normals, std::vector<Eigen::Vector3f>& bi);

void LoadControlPoints(const std::string& filePath, std::vector<Eigen::Vector3f>& controlPoints);

void AddFirstAndLastControlPoint(std::vector<Eigen::Vector3f>& controlPoints);


#endif
