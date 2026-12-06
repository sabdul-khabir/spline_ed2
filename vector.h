// Vector Class    by Alan Baylis 2001

#ifndef VectorH
#define VectorH
#include <windows.h>
#include <gl\gl.h>

class VECTOR
{
	public:
   		VECTOR(GLfloat sx = 0, GLfloat sy = 0, GLfloat sz = 0);
  		~VECTOR();

                GLfloat GetMagnitude();
		GLvoid Normalize();
		GLvoid Reset();
	  	GLvoid Set(GLfloat sx, GLfloat sy, GLfloat sz) {x = sx, y = sy, z = sz;}
                GLvoid CrossVector(VECTOR vect);
                GLfloat DotProduct(VECTOR vect);

  			GLfloat x;
	        GLfloat y;
	        GLfloat z;
		//[SAK] 
		VECTOR operator+(VECTOR& in)
		{
			VECTOR nomode;
			nomode.x = x + in.x;
			nomode.y = y + in.y;
			nomode.z = z + in.z;
			return nomode;
		}

		VECTOR operator-(VECTOR& in)
		{
			VECTOR nomode;
			nomode.x = x - in.x;
			nomode.y = y - in.y;
			nomode.z = z - in.z;
			return nomode;
		}

friend VECTOR operator*(GLfloat s, VECTOR& A);

	VECTOR& operator=(const VECTOR& in)
	{
		if(this == &in)return *this;
		x = in.x;
		y = in.y;
		z = in.z;
//		return *this;
		return (*this);
	}
};


#endif

