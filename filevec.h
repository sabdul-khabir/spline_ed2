#ifndef FILEVEC_H
#define FILEVEC_H
//[SAK] Here mainly because I forgot to look in math.cpp
void AddVec(GLfloat* a,GLfloat* b,GLfloat* out);
void SubVec(GLfloat* a,GLfloat* b,GLfloat* out);
void MulVec(GLfloat* a,GLfloat* b,GLfloat* out);
void MulVec(GLfloat* a,GLfloat s);
void ScaleVec(GLfloat* a,GLfloat s);
void CopyVec(GLfloat* a,GLfloat* out);
GLfloat DotVec(GLfloat *a,GLfloat* b);
//angle between to vectors
GLfloat ADotVec(GLfloat *a,GLfloat* b);
GLvoid CrossVec(GLfloat* a,GLfloat* b,GLfloat* res);
GLfloat LenVec(GLfloat* a);
GLvoid NormVec(GLfloat* a,GLfloat* out);
//#define CHECK_4_DIV0
GLvoid NormVec(GLfloat* a);
GLvoid ClearVec(GLfloat* a);
GLvoid TransposeMat(GLfloat mat[4][4]);

GLvoid LerpVec(GLfloat* a,GLfloat* b,GLfloat* out,GLfloat t);
GLvoid AbsVec(GLfloat* a);
GLvoid NegVec(GLfloat* a);
VECTOR MakeVec(GLfloat* a);
void m3_multvec(GLfloat* m,GLfloat* v,GLfloat *vr);
//3 assignments:9 multiplies:9 additions       NO TRANSLATION ???
void m4_multvec(GLfloat* m,GLfloat* v,GLfloat *vr);//
void m4_identity(GLfloat* a);
void m4_multi(GLfloat* m1,GLfloat* m2,GLfloat* mat);//Not OpenGL notation
void m4_transpose(GLfloat* m);

//  X  Y  Z
 //00,01,02,03
 //04,05,06,07
 //08,09,10,11
 //12,13,14,15
void m4_translate(GLfloat* m,GLfloat* v);
void m4_copy(GLfloat* dest,GLfloat* sour);

#endif