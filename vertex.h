// Vertex Class    by Alan Baylis 2001

#ifndef VertexH
#define VertexH
#include <windows.h>
#include <gl\gl.h>

class VERTEX
{
	public:
	  	VERTEX(GLfloat x = 0, GLfloat y = 0, GLfloat z = 0, GLfloat nx = 0, GLfloat ny = 0, GLfloat nz = 0);
  		~VERTEX();

  		GLfloat x;
  		GLfloat y;
  		GLfloat z;
  		GLfloat nx;
  		GLfloat ny;
  		GLfloat nz;
};

#endif

