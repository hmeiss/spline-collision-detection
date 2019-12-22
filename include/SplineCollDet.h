#ifndef SPLINE_COLLISION_DETECTION_H
#define SPLINE_COLLISION_DETECTION_H

//#include "Bezier.h"
//#include "CatmullRom.h"
#include <unordered_map>
#include <mutex>
#include <vector>
#include <Eigen/Core>

//class BezierDistance
//{
//public:
//	Bezier& m_bezier1;
//	Bezier& m_bezier2;
//
//	float t1, t2;
//	std::vector<std::tuple<float, Eigen::Vector3f, Eigen::Vector3f>> m_results;
//	std::vector<Eigen::Vector3f> m_lines;
//
//	GLuint m_VAO_Line;
//	GLuint m_VBO;
//	GLuint m_mvpID;
//	GLuint m_colorID;
//
//	Eigen::Affine3f m_model;
//	Eigen::Vector4f m_color;
//
//	BezierDistance(Bezier& b1, Bezier& b2, unsigned int maxSegments);
//
//	float Solve();
//
//	void DistSampleCPU(int nSegments, float distLarger);
//	void DistAdaptiveSampleCPU(int nBroadSegments, int nNarrowSegments, float distLarger);
//	void FindIntervals(int nBroadSegments, float distLarger, std::vector<float>& intervals);
//
//	void GenerateLines();
//	void GenerateLinesFromSurface();
//	void Draw(Eigen::Matrix4f viewProjection);
//};
//
//
//class CatmullRomDistance
//{
//public:
//	CatmullRom& m_catmullRom1;
//	CatmullRom& m_catmullRom2;
//
//	float t1, t2;
//	std::vector<std::tuple<float, Eigen::Vector3f, Eigen::Vector3f>> m_results;
//	std::vector<Eigen::Vector3f> m_lines;
//
//	GLuint m_VAO_Line;
//	GLuint m_VBO;
//	GLuint m_mvpID;
//	GLuint m_colorID;
//
//	Eigen::Affine3f m_model;
//	Eigen::Vector4f m_color;
//
//	CatmullRomDistance(CatmullRom& b1, CatmullRom& b2, unsigned int maxSegments);
//
//	float Solve();
//
//	void DistSampleCPU(int nSegments, float distLarger);
//	void DistAdaptiveSampleCPU(int nBroadSegments, int nNarrowSegments, float distLarger);
//	void FindIntervals(int nBroadSegments, float distLarger, std::vector<float>& intervals);
//
//	void GenerateLines();
//	void GenerateLinesFromSurface();
//	void Draw(Eigen::Matrix4f viewProjection);
//};

void DistSampleCPU(std::vector<Eigen::Vector3f>& pointsA, std::vector<Eigen::Vector3f>& pointsB,
		float distLarger, std::unordered_map<Eigen::Vector3f*, std::pair<float, Eigen::Vector3f*>>& pointsLargerDist);

void DistSampleCPUParallel(std::vector<Eigen::Vector3f>& pointsA, std::vector<Eigen::Vector3f>& pointsB,
		std::unordered_map<Eigen::Vector3f*, std::pair<float, Eigen::Vector3f*>>& pointsLargerDist, std::mutex& mutex);

void DistSampleCPU_old(std::vector<Eigen::Vector3f>& pointsA, std::vector<Eigen::Vector3f>& pointsB,
		float distLarger, std::vector<Eigen::Vector3f>& pointsLargerDist);

//void DistSampleBilinearCPU(const std::vector<Eigen::Vector3f>& splinePoints, const float radiusRod,
//		const std::vector<std::vector<std::pair<Eigen::Vector3f,Eigen::Vector3f>>>& radiusLines,
//		std::vector<Eigen::Vector3f>& linePoints);
void DistSampleBilinearCPU(std::vector<Eigen::Vector3f>& splinePoints, const float radiusRod,
		std::unordered_map<Eigen::Vector3f*, std::pair<float, Eigen::Vector3f*>>& endoColonMap,
		std::unordered_map<Eigen::Vector3f*, std::vector<std::pair<Eigen::Vector3f,Eigen::Vector3f>>>& colonRadiiMap,
		std::vector<Eigen::Vector3f>& linePoints);

inline float DistancePointLineSquared(const Eigen::Vector3f lineP0, const Eigen::Vector3f lineP1, const Eigen::Vector3f p);

#endif
