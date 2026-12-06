// Camera Class    by Alan Baylis 2001

#ifndef CameraH
#define CameraH
#include <windows.h>
#include <gl\gl.h>
#include "vertex.h"
#include "texture.h"
#include "vector.h"
#include "object.h"
#include "matrix.h"

class CAMERA : public OBJECT
{
	public:
  		CAMERA();
  		~CAMERA();
                
                GLvoid Reset();
                GLvoid Update();
                GLvoid Apply();
				GLvoid UpdateSpecial(VECTOR Position,VECTOR LookAt);
		MATRIX Matrix;
		int iCamType;	
};


#endif

