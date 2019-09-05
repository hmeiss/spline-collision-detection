#include "BezierHelper.h"

BezierDistance::BezierDistance(Bezier& b1, Bezier& b2) : 
	m_bezier1(b1), m_bezier2(b2), t1(0.0f), t2(0.0f)
{
}

float BezierDistance::Solve()
{
	return 0;	
}
