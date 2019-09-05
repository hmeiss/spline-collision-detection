#ifndef BEZIER_HELPER_H
#define BEZIER_HELPER_H

#include "Bezier.h"

class BezierDistance
{
public:
	Bezier& m_bezier1;
	Bezier& m_bezier2;

	float t1, t2;

	BezierDistance(Bezier& b1, Bezier& b2);

	float Solve();
	void Draw();
};

#endif
