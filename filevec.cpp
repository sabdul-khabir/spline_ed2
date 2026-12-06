#include <windows.h>
#include <math.h>
#include <gl\gl.h>
#include <gl\glu.h>
#include "vector.h"
#include "filevec.h"

void AddVec(GLfloat* a,GLfloat* b,GLfloat* out)
{
	out[0] = a[0] + b[0];
   out[1] = a[1] + b[1];
   out[2] = a[2] + b[2];
}
void SubVec(GLfloat* a,GLfloat* b,GLfloat* out)
{
	out[0] = a[0] - b[0];
   out[1] = a[1] - b[1];
   out[2] = a[2] - b[2];
}
void MulVec(GLfloat* a,GLfloat* b,GLfloat* out)
{
	out[0] = a[0] * b[0];
   out[1] = a[1] * b[1];
   out[2] = a[2] * b[2];
}
void MulVec(GLfloat* a,GLfloat s)
{
	a[0] = a[0] * s;
   a[1] = a[1] * s;
   a[2] = a[2] * s;
}
void ScaleVec(GLfloat* a,GLfloat s)
{
	MulVec(a,s);
}
void CopyVec(GLfloat* a,GLfloat* out)
{
	out[0] = a[0];
   out[1] = a[1];
   out[2] = a[2];
}
GLfloat DotVec(GLfloat *a,GLfloat* b)
{
	return (a[0]*b[0] + a[1]*b[1] +a[2]*b[2]);
}
//angle between to vectors
GLfloat ADotVec(GLfloat *a,GLfloat* b)
{
	return acosf(DotVec(a,b));
}
GLvoid CrossVec(GLfloat* a,GLfloat* b,GLfloat* res)
{
	res[0] = b[1]*a[2]-b[2]*a[1];
   res[1] = b[2]*a[0]-b[0]*a[2];
   res[2] = b[0]*a[1]-b[1]*a[0];
}
GLfloat LenVec(GLfloat* a)
{
	return sqrtf(DotVec(a,a));
}
GLvoid NormVec(GLfloat* a,GLfloat* out)
{
GLfloat m = LenVec(a);

	CopyVec(a,out);
	out[0]/=m;
   out[1]/=m;
   out[2]/=m;
}
#define CHECK_4_DIV0
GLvoid NormVec(GLfloat* a)
{
#ifndef CHECK_4_DIV0
	GLfloat m = 1.0f/sqrt((a[0]*a[0]+a[1]*a[1]+a[2]*a[2]));
#else
	GLfloat d = sqrtf((a[0]*a[0])+(a[1]*a[1])+(a[2]*a[2]));
   GLfloat m;
   if(d != 0.0)
   	m = 1.0f/d;
   else
   	m = 1;
#endif

	a[0]*=m;
   a[1]*=m;
   a[2]*=m;
}
GLvoid ClearVec(GLfloat* a)
{
	a[0] = a[1] =a[2] = 0.0;
}
GLvoid TransposeMat(GLfloat mat[4][4])
{
int i,j;
GLfloat temp;

	for(i=0;i <4;i++)
   {
   	for(j = 0;j < 4;j++)
      {
      	temp = mat[i][j];
         mat[i][j] = mat[j][i];
         mat[j][i] = temp;
      }
   }
}

GLvoid LerpVec(GLfloat* a,GLfloat* b,GLfloat* out,GLfloat t)
{

	SubVec(b,a,out);
   MulVec(out,t);
   AddVec(out,a,out);
}
GLvoid AbsVec(GLfloat* a)
{
	a[0]=fabsf(a[0]);
	a[1]=fabsf(a[1]);
   a[2]=fabsf(a[2]);
}
GLvoid NegVec(GLfloat* a)
{
	a[0]=-(a[0]);
	a[1]=-(a[1]);
   a[2]=-(a[2]);
}
VECTOR MakeVec(GLfloat* a)
{
	return VECTOR(a[0],a[1],a[2]);
}
void m3_multvec(GLfloat* m,GLfloat* v,GLfloat *vr)
{
	vr[0] = m[0]*v[0] + m[1]*v[1] + m[2]*v[2];
	vr[1] = m[3]*v[0] + m[4]*v[1] + m[5]*v[2];
	vr[2] = m[6]*v[0] + m[7]*v[1] + m[8]*v[2];
}
//3 assignments:9 multiplies:9 additions       NO TRANSLATION ???
void m4_multvec(GLfloat* m,GLfloat* v,GLfloat *vr)
{
	vr[0] = m[0]*v[0] + m[1]*v[1] + m[2]*v[2]+m[3] 	+m[12];
	vr[1] = m[4]*v[0] + m[5]*v[1] + m[6]*v[2]+m[7] 	+m[13];
	vr[2] = m[8]*v[0] + m[9]*v[1] + m[10]*v[2]+m[11]	+m[14];
}
void m4_identity(GLfloat* a)
{
int x;
for(x = 0;x <16;x++)
	a[x] = 0.0;

a[0]=a[5]=a[10]=a[15] = 1.0;
}
void m4_multi(GLfloat* m1,GLfloat* m2,GLfloat* mat)
{
/*register int x,y,z;
z = 0;
for(x = 0;x < 13;x+=4)
	{
   for(y = 0;y < 4;y++)
   	{
       result[z] = a[x]*b[y]+a[x+1]*b[y+4]+a[x+2]*b[y+8]+a[x+3]*b[y+12];
       z++;
      }
   }
*/
//more unrolled matrix multiplication
mat[0] = m1[0]*m2[0]+m1[1]*m2[4]+m1[2]*m2[8]+m1[3]*m2[12];
mat[1] = m1[0]*m2[1]+m1[1]*m2[5]+m1[2]*m2[9]+m1[3]*m2[13];
mat[2] = m1[0]*m2[2]+m1[1]*m2[6]+m1[2]*m2[10]+m1[3]*m2[14];
mat[3] = m1[0]*m2[3]+m1[1]*m2[7]+m1[2]*m2[11]+m1[3]*m2[15];
mat[4] = m1[4]*m2[0]+m1[5]*m2[4]+m1[6]*m2[8]+m1[7]*m2[12];
mat[5] = m1[4]*m2[1]+m1[5]*m2[5]+m1[6]*m2[9]+m1[7]*m2[13];
mat[6] = m1[4]*m2[2]+m1[5]*m2[6]+m1[6]*m2[10]+m1[7]*m2[14];
mat[7] = m1[4]*m2[3]+m1[5]*m2[7]+m1[6]*m2[11]+m1[7]*m2[15];
mat[8] = m1[8]*m2[0]+m1[9]*m2[4]+m1[10]*m2[8]+m1[11]*m2[12];
mat[9] = m1[8]*m2[1]+m1[9]*m2[5]+m1[10]*m2[9]+m1[11]*m2[13];
mat[10] = m1[8]*m2[2]+m1[9]*m2[6]+m1[10]*m2[10]+m1[11]*m2[14];
mat[11] = m1[8]*m2[3]+m1[9]*m2[7]+m1[10]*m2[11]+m1[11]*m2[15];
mat[12] = m1[12]*m2[0]+m1[13]*m2[4]+m1[14]*m2[8]+m1[15]*m2[12];
mat[13] = m1[12]*m2[1]+m1[13]*m2[5]+m1[14]*m2[9]+m1[15]*m2[13];
mat[14] = m1[12]*m2[2]+m1[13]*m2[6]+m1[14]*m2[10]+m1[15]*m2[14];
mat[15] = m1[12]*m2[3]+m1[13]*m2[7]+m1[14]*m2[11]+m1[15]*m2[15];

}
void m4_transpose(GLfloat* m)
{
GLfloat temp;
temp = m[1];
m[1] = m[4];
m[4] = temp;
temp = m[2];
m[2] = m[8];
m[8] = temp;
temp = m[11];
m[11] = m[14];
m[14] = temp;
temp = m[7];
m[7] = m[13];
m[13] = temp;
temp =m[6];
m[6] = m[9];
m[9] = temp;
temp = m[3];
m[3] = m[12];
m[12] = temp;
}
//  X  Y  Z
 //00,01,02,03
 //04,05,06,07
 //08,09,10,11
 //12,13,14,15
void m4_translate(GLfloat* m,GLfloat* v)
{
	m[12] = v[0];
	m[13] = v[1];
	m[14] = v[2];    //should use 12,13,14   not 2,7,11
}
void m4_copy(GLfloat* dest,GLfloat* sour)
{
int x;
for(x = 0;x < 16;x++)
	dest[x] = sour[x];
}