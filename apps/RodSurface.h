#ifndef ROD_SURFACE
#define ROD_SURFACE

#include "CatmullRom.h"
#include "BilinearSurface.h"

//class RodSurface
//{
//public:
//
//	CatmullRom m_spline {{}};
//	BilinearSurface m_surface;
//	Circle m_circle {1.0f};
//	std::vector<float> m_controlRadi;
//	float m_minRadius;// = 0.025f;
//	float m_maxRadius;// = 0.05f;
//	SplineModel m_splineModel;
//	
//	void SetRodCircleSegments(const int nSegments);
//	void GenerateRandomSurface();
//	unsigned int AddUniqueElement(std::vector<Vertex>& vertices,
//		Vertex& e);
//	void Draw(Camera& camera);
//};



class RodSurfaceV6
{
public:

	//CatmullRom m_spline {{}};
	BilinearSurface m_surface;
	//Circle m_circle {1.0f};
	std::vector<float> m_controlRadi;
	//float m_uniformRadius {0.1f};
	float m_minRadius;// = 0.025f;
	float m_maxRadius;// = 0.05f;
	SplineModel m_splineModel;
	
	//void SetRodCircleSegments(const int nSegments);
	void GenerateRandomSurface();
	void GenerateSurface();
	void Draw(Camera& camera);
};

#endif
