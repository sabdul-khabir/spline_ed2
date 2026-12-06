#include <windows.h>
#include <math.h>
#pragma warning( disable : 4244 ) //conversion from 'double' to 'float', possible loss of data
#pragma warning( disable : 4305 ) //truncation from 'const double' to 'float'
#pragma warning( once : 4800 ) //'unsigned int' : forcing value to bool 'true' or 'false' (performance warning)

#include "quat.h"
#pragma hdrstop

QUAT::QUAT(GLfloat sx, GLfloat sy, GLfloat sz, GLfloat sw)
:
	x(sx),
	y(sy),
	z(sz),
        w(sw)
{
}

QUAT::~QUAT()
{
}

GLvoid QUAT::Reset()
{
	x = 0.0;
	y = 0.0;
	z = 0.0;
	w = 1.0;
}

GLvoid QUAT::CopyQuat(QUAT q)
{
	x = q.x;
	y = q.y;
	z = q.z;
	w = q.w;
}

GLvoid QUAT::AxisAngleToQuat(VECTOR axis, GLfloat theta)
{
        GLfloat halfTheta = theta * 0.5;
        GLfloat cosHalfTheta = cos(halfTheta);
        GLfloat sinHalfTheta = sin(halfTheta);
        x = axis.x * sinHalfTheta;
        y = axis.y * sinHalfTheta;
        z = axis.z * sinHalfTheta;
        w = cosHalfTheta;
}

GLvoid QUAT::EulerToQuat(GLfloat roll, GLfloat pitch, GLfloat yaw)
{
    	GLfloat cr, cp, cy, sr, sp, sy, cpcy, spsy;  // calculate trig identities
    	cr = cos(roll/2);
    	cp = cos(pitch/2);
    	cy = cos(yaw/2);
    	sr = sin(roll/2);
    	sp = sin(pitch/2);
    	sy = sin(yaw/2);
    	cpcy = cp * cy;
    	spsy = sp * sy;
    	w = cr * cpcy + sr * spsy;
    	x = sr * cpcy - cr * spsy;
    	y = cr * sp * cy + sr * cp * sy;
    	z = cr * cp * sy - sr * sp * cy;
}

GLfloat QUAT::MagnitudeQuat()
{
  	return( sqrt(w*w+x*x+y*y+z*z));
}

GLvoid QUAT::NormaliseQuat()
{
  	GLfloat Mag;
  	Mag = MagnitudeQuat();
  	w = w/Mag;
  	x = x/Mag;
  	y = y/Mag;
  	z = z/Mag;
}

GLvoid QUAT::MultQuat(QUAT q)
{
  	QUAT q3;
  	VECTOR vectorq1;
  	VECTOR vectorq2;
  	vectorq1.x = x;
  	vectorq1.y = y;
  	vectorq1.z = z;
  	vectorq2.x = q.x;
  	vectorq2.y = q.y;
  	vectorq2.z = q.z;

  	VECTOR tempvec1;
  	VECTOR tempvec2;
  	VECTOR tempvec3;
  	tempvec1 = vectorq1;
  	q3.w = (w*q.w) - tempvec1.DotProduct(vectorq2);
  	tempvec1.CrossVector(vectorq2);
  	tempvec2.x = w * q.x;
  	tempvec2.y = w * q.y;
  	tempvec2.z = w * q.z;
  	tempvec3.x = q.w * x;
  	tempvec3.y = q.w * y;
  	tempvec3.z = q.w * z;
  	q3.x = tempvec1.x + tempvec2.x + tempvec3.x;
  	q3.y = tempvec1.y + tempvec2.y + tempvec3.y;
  	q3.z = tempvec1.z + tempvec2.z + tempvec3.z;
  	CopyQuat(q3);
}

GLvoid QUAT::MatrixToQuat(float m[4][4])
{
  float  tr, s, q[4];
  int    i, j, k;

  int nxt[3] = {1, 2, 0};

  tr = m[0][0] + m[1][1] + m[2][2];

  // check the diagonal
  if (tr > 0.0) {
    s = sqrt (tr + 1.0);
    w = s / 2.0;
    s = 0.5 / s;
    x = (m[1][2] - m[2][1]) * s;
    y = (m[2][0] - m[0][2]) * s;
    z = (m[0][1] - m[1][0]) * s;
} 
else 
{		
	 // diagonal is negative
    	  i = 0;
          if (m[1][1] > m[0][0]) i = 1;
	     if (m[2][2] > m[i][i]) i = 2;
            j = nxt[i];
            k = nxt[j];

            s = sqrt ((m[i][i] - (m[j][j] + m[k][k])) + 1.0);
      
	     q[i] = s * 0.5;
            
            if (s != 0.0) s = 0.5 / s;

	    q[3] = (m[j][k] - m[k][j]) * s;
            q[j] = (m[i][j] + m[j][i]) * s;
            q[k] = (m[i][k] + m[k][i]) * s;

	  x = q[0];
	  y = q[1];
	  z = q[2];
	  w = q[3];
  }
}
