// Polygon Class    by Alan Baylis 2001

#ifndef PolygonH
#define PolygonH
#include <windows.h>
#include <gl\gl.h>
#include "vertex.h"
#include "texture.h"
#include "vector.h"

class POLYGON
{
	public:
		POLYGON();
  		~POLYGON();

                VECTOR GetNormal();
                GLvoid SetNormal();

  		TEXTURE Texture;
  		VERTEX Vertex[3];
};

#endif
