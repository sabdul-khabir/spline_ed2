// Matrix Class    by Alan Baylis 2001

#ifndef MathH
#define MathH
#include <windows.h>
#include <gl\gl.h>
#include "vector.h"
#include "vertex.h"
#include "quat.h"

GLvoid LoadIdentity(GLfloat m[]);
GLvoid CopyMatrix(GLfloat m[], GLfloat n[]);
GLvoid MultMatrix(GLfloat m[], GLfloat n[]);
GLvoid MatrixInverse(GLfloat m[]);


    /* The following routine converts an angle and a unit axis vector
        * to a matrix, returning the corresponding unit quaternion at no
        * extra cost. It is written in such a way as to allow both fixed
        * point and floating point versions to be created by appropriate
        * definitions of FPOINT, ANGLE, VECTOR, QUAT, MATRIX, MUL, HALF,
        * TWICE, COS, SIN, ONE, and ZERO.
        * The following is an example of floating point definitions.*/
QUAT AxisAngleToMatrix(VECTOR axis, GLfloat theta, GLfloat m[16]);
GLfloat DotProduct(VECTOR vec1, VECTOR vec2);
VECTOR CrossVector(VECTOR vec1, VECTOR vec2);
void EulerToQuat(GLfloat roll, GLfloat pitch, GLfloat yaw, QUAT * quat);
GLfloat MagnitudeQuat(QUAT q1);
QUAT NormaliseQuat(QUAT q1);
GLvoid QuatToMatrix(QUAT quat, GLfloat m[16]);
QUAT MultQuat(QUAT q1, QUAT q2);
VERTEX GetNorm(GLfloat x1, GLfloat y1, GLfloat z1, GLfloat x2, GLfloat y2, GLfloat z2, GLfloat x3, GLfloat y3, GLfloat z3);
GLfloat MagnitudeVector(VECTOR vec1);
VECTOR GetUnitVector(VECTOR vector);
VECTOR GetEdgeVector(VECTOR point1, VECTOR point2);

#endif
