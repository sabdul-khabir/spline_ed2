#ifndef SPLOGL_H
#define SPLOGL_H
#include <windows.h>
#include <gl\gl.h>
#include <gl\glu.h>

	void splInitOGLContext(void);
	int splInitOGL(GLsizei Width, GLsizei Height);
	GLvoid Set3DProjection(GLsizei iWidth, GLsizei iHeight);
	GLvoid Set2DProjection(CHILD* Child, GLsizei iWidth, GLsizei iHeight);
	GLvoid SetGLLighting();
	GLvoid SetGLCamera();
	GLvoid SetGLWorld();
	GLvoid SetGLProperties();
	GLvoid SetGLProjection(GLsizei Width, GLsizei Height);
	GLvoid SetGLView(GLsizei Width, GLsizei Height);
	GLvoid SetGLMaterial();
	int SetGLTexture();
	GLvoid DrawHalo();
	GLvoid DrawFire();
	GLvoid DrawBillboards();
	GLvoid DrawGLText();	//was DrawText(), which clashes with the Win32 DrawText macro
	GLvoid DrawCube();
	GLvoid DrawGrid();
	GLvoid DrawGreenSphere();
	GLvoid DrawSphere();
	GLvoid DrawCone();
	void DrawGLSky(void);

	void ReleaseGLSky();
	void splShutdownOGL(void);


#endif