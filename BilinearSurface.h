#ifndef BILINEAR_SURFACE_H
#define BILINEAR_SURFACE_H

#include "Mesh.h"

class BilinearSurface
{
public:

	Mesh m_mesh;

	void Draw(Camera& camera);
};

#endif
