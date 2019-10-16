#ifndef SPLINE_HELPER_H
#define SPLINE_HELPER_H

#include <vector>
#include <Eigen/Core>

void CalcGradient(std::vector<Eigen::Vector3f>& pointsIn, std::vector<Eigen::Vector3f>& pointsOut);

void LoadControlPoints(const std::string& filePath, std::vector<Eigen::Vector3f>& controlPoints);

void AddFirstAndLastControlPoint(std::vector<Eigen::Vector3f>& controlPoints);

#endif
