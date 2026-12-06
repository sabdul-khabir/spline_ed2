#ifndef SPLCHILD_H
#define SPLCHILD_H

#include <windows.h>
#include <gl\gl.h>
#include <gl\glu.h>
// Child windows
struct CHILD                          // Child structure for each child window
{
    int iType;                                 // Type of child window (1 = 3D, 2 = XY (Front) ortho view, 3 = XZ (Top) ortho view, 4 = ZY (Left) ortho view)
    GLfloat Zoom;                              // Ortho view zoom value
    GLfloat VerticalShift;                     // Ortho view shift values
    GLfloat HorizontalShift;
    HDC hDC;                                   // Individual device context
    HWND hWnd; // Handle to child window
	BOOL bActive;//[SAK]
	void DrawScene(void);//[SAK]
	void SetProjection(long width,long height);
	void MouseMove(LPARAM);
	void LeftMouseDown(LPARAM);
	void LeftMouseUp(void);
	void RightMouseDown(LPARAM);
	void RightMouseUp(void);
//protected: whoops this is a structure not a class
	void Draw3DScene(void);
	void Draw2DScene(void);
	void MouseMove2D(RECT&);
	void MouseMove3D(RECT&);

};

#endif