#include <windows.h>
#include <windowsx.h>	//GET_X_LPARAM / GET_Y_LPARAM
#include <math.h>
#include <gl\gl.h>
#include <gl\glu.h>
#pragma warning( disable : 4244 ) //conversion from 'double' to 'float', possible loss of data
#pragma warning( disable : 4305 ) //truncation from 'const double' to 'float'
#pragma warning( disable : 4800 ) //'unsigned int' : forcing value to bool 'true' or 'false' (performance warning)
#pragma warning( disable : 4018 ) //#pragma warning( once : 4800 ) //
#include "spline_ed.h"
#include "bspline.h"
#include "splchild.h"
#include "splogl.h"
#include "spl_types.h"
#include "splSplineList.h"
#include "splgeneral.h"
#include "filevec.h"	//poor man's vector and matrix manipulation class
#include "smath.h"

extern double gElapsed;	//from winmain file
extern BOOL g_bDropPoints;
extern GLfloat g_fRoll;	//from winmain
extern GLfloat g_fDistTime;//
//[SAK] Below - this should go in splOGL.cpp
//NOTE: the origin is at the center of the screen
#include "glFont.h"
GLvoid DrawSomeText(const char* text,GLfloat x,GLfloat y,GLfloat z)
{
    glBlendFunc(GL_ONE,  GL_ONE_MINUS_SRC_ALPHA) ;
    glDisable(GL_LIGHTING);
    glColor3f(0.0, 1.0, 0.0);	//Always green , sigh...
    glEnable(GL_BLEND);
    glDisable(GL_DEPTH_TEST);
    glPushMatrix();
    glLoadIdentity();
    glFontBegin(&myFont);



    glFontTextOut(text,x,y,z);



    glFontEnd();
    glPopMatrix();
    glEnable(GL_DEPTH_TEST);
    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);
}
void CHILD::SetProjection(long w,long h)
{
				if(iType!=T_3D)
					Set2DProjection(this, w, h);// Set the childs projection matrix
				else
					Set3DProjection( w, h);
}

void CHILD::MouseMove(LPARAM lParam)
{
	RECT rcWindow;
    GetClientRect(hWnd, &rcWindow);
    MouseX = (GLfloat)GET_X_LPARAM(lParam);
    MouseY = (GLfloat)GET_Y_LPARAM(lParam);
    spline = SplineList.Get(currentSpline);

	if(T_3D==iType)
		MouseMove3D(rcWindow);
	else
		MouseMove2D(rcWindow);
}
void CHILD::LeftMouseDown(LPARAM lParam)
{
	if(T_3D==iType)
	{
            SetFocus(hWnd);
            g_bLeftMouseDrag = 1;                                 // Set mouse flag
            g_iMouseLastX = (GLfloat)GET_X_LPARAM(lParam);        // Get mouse position
            g_iMouseLastY = (GLfloat)GET_Y_LPARAM(lParam);
            SetCapture(hWnd);                                     // Capture the mouse
	}
	else
	{
            SetFocus(hWnd);
            g_bLeftMouseDrag2 = 1;                                 // Set mouse flag
            g_iMouseLastX2 = (GLfloat)GET_X_LPARAM(lParam);        // Get mouse position
            g_iMouseLastY2 = (GLfloat)GET_Y_LPARAM(lParam);
            SetCapture(hWnd);                                      // Capture the mouse
	}
}
void CHILD::LeftMouseUp(void)
{
	if(T_3D==iType)
	{
			g_bLeftMouseDrag = 0;                                 // Clear mouse flag
            ReleaseCapture();                                     // Release the mouse capture
            camera[currentCamera].Delta_x = 0.0;                  // Clear camera rotation deltas
            camera[currentCamera].Delta_y = 0.0;
	}
	else
	{
		    g_bLeftMouseDrag2 = 0;                                 // Clear mouse flag
            ReleaseCapture();                                      // Release the mouse capture
	}
}
void CHILD::RightMouseDown(LPARAM lParam)
{
	if(T_3D==iType)
	{
            SetFocus(hWnd);
            g_bRightMouseDrag = 1;                                // Set mouse flag
            g_iMouseLastX = (GLfloat)GET_X_LPARAM(lParam);        // Get mouse position
            g_iMouseLastY = (GLfloat)GET_Y_LPARAM(lParam);
            SetCapture(hWnd);                                     // Capture the mouse
	}
	else
	{
            SetFocus(hWnd);
            g_bRightMouseDrag2 = 1;                                // Set mouse flag
            g_iMouseLastX2 = (GLfloat)GET_X_LPARAM(lParam);        // Get mouse position
            g_iMouseLastY2 = (GLfloat)GET_Y_LPARAM(lParam);
            SetCapture(hWnd);                                      // Capture the mouse
	}
}
void CHILD::RightMouseUp()
{
	if(T_3D==iType)
	{
		    g_bRightMouseDrag = 0;                                // Clear mouse flag
            ReleaseCapture();                                     // Release the mouse capture
            camera[currentCamera].Delta_z = 0.0;                  // Clear camera rotation deltas
	}
	else
	{
            g_bRightMouseDrag2 = 0;                                // Clear mouse flag
            ReleaseCapture();                                      // Release the mouse capture
	}
}
void CHILD::DrawScene()
{
	      if(!IsIconic(hWnd))// && hWnd == g_child[iLoop].hWnd) // If child isn't iconic (minimized)
                    {
                        wglMakeCurrent(hDC, g_hRC);     // Make them the current DC and RC
                        GetClientRect(hWnd, &g_rectChild);
                        if(g_rectChild.right > 0 && g_rectChild.bottom > 0)
                        {
							SetProjection(g_rectChild.right,g_rectChild.bottom);

						if(T_3D == iType)
						{
							Draw3DScene();

                            camera[currentCamera].Multiplier = gElapsed;
                            light[currentLight].Multiplier = gElapsed;
						}
						else
						{
							Draw2DScene();
						}

                            glFlush();
                            SwapBuffers(hDC);
                        }
                    }
}
//[SAK] Can anyone help me with this?
void UprightCam(void)
{
	//TODO: Only reset right and up
///	if(!(CAM_AIRPLANE==cameraMode)|| !g_bDropPoints)return;
//				camera[currentCamera].Orientation.Reset();
///GLfloat ModelMatrix[16];//
///GLfloat m44[4][4];

///	glGetFloatv(GL_MODELVIEW_MATRIX, ModelMatrix);

   //VECTOR Right(ModelMatrix[0], ModelMatrix[4], ModelMatrix[8]);
   //VECTOR Up(ModelMatrix[1], ModelMatrix[5], ModelMatrix[9]);
//VECTOR Look(ModelMatrix[2], ModelMatrix[6], ModelMatrix[10]);
	//ModelMatrix[0]= 1.0;ModelMatrix[4]= 0.0;ModelMatrix[8]= 0.0;
///	ModelMatrix[1]= 0.0;ModelMatrix[5]= 1.0;ModelMatrix[9]= 0.0;
///	glLoadMatrixf(ModelMatrix);
///	memcpy(&m44[0],ModelMatrix,sizeof(GLfloat)*16);
///	camera[currentCamera].Orientation.MatrixToQuat(m44);
}
static int staticLastID = -1;
static VECTOR LastPoint(0,0,0);

void CHILD::Draw3DScene()
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    LastCam = camera[currentCamera];
    camera[currentCamera].Update();
	//
			if((CAM_AIRPLANE == cameraMode)&& (TRUE ==g_bDropPoints))
				camera[currentCamera].Movement_z -= g_fAirSpeed * gElapsed;
//

    CollisionPacket cp;
    cp.eRadius.x = 1.0;
    cp.eRadius.y = 1.0;
    cp.eRadius.z = 1.0;
    cp.sourcePoint.x = LastCam.Position.x;
    cp.sourcePoint.y = LastCam.Position.y;
    cp.sourcePoint.z = LastCam.Position.z;
    cp.velocity.x = camera[currentCamera].Position.x - LastCam.Position.x;
    cp.velocity.y = camera[currentCamera].Position.y - LastCam.Position.y;
    cp.velocity.z = camera[currentCamera].Position.z - LastCam.Position.z;

    CheckForCollision(&camera[currentCamera].Position, &cp);
	spline = SplineList.GetNthObj(currentSpline);
	if(CAM_AIRPLANE == cameraMode &&(NULL!=spline))
	{
		if(TRUE==g_bDropPoints)
		{
			int nCon = (int)spline->Control.size();
			if(TAIRMODE_DISTANCE==g_eAirMode)
			{

				if(nCon==0)
				{
					spline->Control.push_back(camera[currentCamera].Position);
				}
				else
				{
					VECTOR vlast = spline->Control[nCon-1];
					g_fDistTime = vecDistance(camera[currentCamera].Position,vlast);
					if(g_fDistTime >= g_fPDistance)
					{
						spline->Control.push_back(camera[currentCamera].Position);

					}
				}
			}
			else//automatic placement based on time
			{

				if(g_fDistTime>=g_fPTime)
				{
					spline->Control.push_back(camera[currentCamera].Position);
					g_fDistTime = 0.0;
				}
				else
					g_fDistTime+=(1*gElapsed);
			}
		}
	}
    camera[currentCamera].Apply();
    camera[currentCamera].Delta_x = 0.0;                   // Clear camera rotation deltas
    camera[currentCamera].Delta_y = 0.0;
    camera[currentCamera].Delta_z = 0.0;

    int loop;
    for(loop = 0; loop < numLights; loop++)
        light[loop].Apply();

	DrawGLSky();

    for (loop = 0; loop < SplineList.GetNumObjs(); loop++)
    {
        spline = SplineList.GetNthObj(loop);
		if(NULL==spline)continue;//[SAK]shouldn't happen, but lets be safe

        if (spline->Active)	//[SAK] This is the visibility flag now
        {
            for (int i=0; i < (int)spline->Control.size(); i++)
            {
                glDisable(GL_TEXTURE_2D);
                glPushMatrix();
				//[SAK] Draw Selected control points Red, else the color of the spline
                if (VertexNumber == i && VertexNumber > -1 && loop == currentSpline)
                {
                    GLfloat mat_ambient[] = { 1.0, 0.1, 0.1, 1.0 };
                    GLfloat mat_diffuse[] = { 1.0, 0.1, 0.1, 1.0 };
                    GLfloat mat_specular[] = { 1.0, 1.0, 1.0, 1.0 };
                    glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
                    glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
                    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
                    glTranslatef(spline->Control[VertexNumber].x, spline->Control[VertexNumber].y, spline->Control[VertexNumber].z);
                    gluSphere(sphere,0.5,10.0,10.0);
                    glPopMatrix();
                }
                else
                {
                    GLfloat mat_ambient[] = {spline->Red, spline->Green, spline->Blue, 1.0 };
                    GLfloat mat_diffuse[] = {spline->Red, spline->Green, spline->Blue, 1.0 };
                    GLfloat mat_specular[] = { 1.0, 1.0, 1.0, 1.0 };
                    glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
                    glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
                    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
                    glTranslatef(spline->Control[i].x, spline->Control[i].y, spline->Control[i].z);
                    gluSphere(sphere,0.4,10.0,10.0);
                }

                glPopMatrix();
                glEnable(GL_TEXTURE_2D);
            }//end num control points

            VECTOR Output = bsplinepoint(spline);


			//[SAK]Draw the Runner Green Dot
            glPointSize(5.0);
            glColor3f(0.0, 1.0 ,0.0);//Always a green dot
            glDisable(GL_TEXTURE_2D);
            glDisable(GL_LIGHTING);

            glPushMatrix();
            glBegin(GL_POINTS);
				glVertex3f(Output.x, Output.y, Output.z);
            glEnd();
            glPopMatrix();

            glEnable(GL_TEXTURE_2D);
            glEnable(GL_LIGHTING);

			//[SAK] Get new orientation of camera for next frame if the camera
			// is not under user control
			//[NOTES]If we are processing the current spline and the user doesn't have control;
			//point the camera at the target spline. If the target spline is the
			//same as the current spline, then point the camera at the flare.
			if((currentSpline == loop)&&(cameraMode!=CAM_FREE)&&(FALSE ==g_bDropPoints)&&(cameraMode!=CAM_AIRPLANE))//((cameraMode == CAM_LOOK)||(cameraMode == CAM_FOLLOW)||(cameraMode==CAM_AIRPLANE)))
			{
				//MATRIX mat;
				GLfloat mat2[4][4];//i think we can use this directly with OGL
                glPushMatrix();
                glLoadIdentity();
				VECTOR dir;

				camera[currentCamera].Position.x = Output.x;
                camera[currentCamera].Position.y = Output.y;
                camera[currentCamera].Position.z = Output.z;

				if(cameraMode == CAM_FOLLOW)
				{
					SPLINE* spline2 = SplineList.Get(lookAtPath);
					VECTOR LookAt(1.0,1.0,1.0);	//give it some default
					if(NULL!= spline2)
						LookAt = bsplinepoint(spline2);

					//[LOOK AT ME MA!!]
					if(currentSpline!=lookAtPath)
						gluLookAt(Output.x, Output.y, Output.z, LookAt.x, LookAt.y, LookAt.z, 0, 1, 0);
					else
						  gluLookAt(Output.x, Output.y, Output.z, light[currentLight].Position.x, light[currentLight].Position.y, light[currentLight].Position.z, 0, 1, 0);

				}
				else if(cameraMode == CAM_LOOK)
				{
					//[NEVER LOOK DIRECTLY AT THE SUN JOHNNY!!]
                 gluLookAt(Output.x, Output.y, Output.z, light[currentLight].Position.x, light[currentLight].Position.y, light[currentLight].Position.z, 0, 1, 0);

				}
				else
				{
					dir = Output - LastPoint;

					//Of course if LastPoint is not valid for some reason
					//we get a slight jerk
					dir.Normalize();
					dir = Output  + dir;
					gluLookAt(Output.x, Output.y, Output.z,dir.x,dir.y,dir.z, 0, 1, 0);
					LastPoint = Output;

				}
                glGetFloatv(GL_MODELVIEW_MATRIX,&mat2[0][0]);// mat.Element);
                glPopMatrix();

                camera[currentCamera].Orientation.MatrixToQuat(mat2);
				staticLastID = (int)spline->Id;
			}//end cam aim control


			//Get output
		//	if(spline->Output.size()==0)
            bspline(spline);//TODO: Only generate points if it's a new spline or a point moved
			//ore a point was removed
			//[SAK] Draw actual spline line
            glColor3f(spline->Red, spline->Green, spline->Blue);
            glDisable(GL_TEXTURE_2D);
            glDisable(GL_LIGHTING);
            glPushMatrix();
            glBegin(GL_LINE_STRIP);
            for (size_t i=0; i < spline->Output.size();i++)//NumPoints; i++)
            {
                glVertex3fv(&spline->Output[i].x);
            }
            glEnd();
            glPopMatrix();
            glEnable(GL_TEXTURE_2D);
            glEnable(GL_LIGHTING);
			//if(currentSpline==loop)
			//	LastPoint = Output;
        }//end not active [SAK]
    }//end loop

    DrawGrid();
    DrawCube();
	DrawModelList();
    DrawBillboards();
    DrawGLText();
}

void CHILD::Draw2DScene()
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

	switch(iType){
	case T_FRONT:
		break;
	case T_TOP:
    glRotatef(90, 1, 0, 0);
		break;
	case T_LEFT:
	glRotatef(90, 0, 1, 0);
		break;
	default:
		//Oh crap
		break;
	}
    RECT WindowRect;
    GetClientRect(hWnd, &WindowRect);

    int loop;
    for(loop = 0; loop < numLights; loop++)//BUG: That <= stuff
        light[loop].Apply();

	//Draw wire frame box
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_LIGHTING);
    glColor4f(1.0, 1.0, 1.0, 1.0);
    glPushMatrix();
	glBegin(GL_LINES);
		// Front Face
        glNormal3fv(&polygon[0].Vertex[0].nx);
		glVertex3fv(&polygon[0].Vertex[0].x);
		glVertex3fv(&polygon[0].Vertex[1].x);
		glVertex3fv(&polygon[0].Vertex[1].x);
		glVertex3fv(&polygon[0].Vertex[2].x);
		glVertex3fv(&polygon[0].Vertex[2].x);
		glVertex3fv(&polygon[0].Vertex[0].x);

		glVertex3fv(&polygon[1].Vertex[0].x);
		glVertex3fv(&polygon[1].Vertex[1].x);
		glVertex3fv(&polygon[1].Vertex[1].x);
		glVertex3fv(&polygon[1].Vertex[2].x);
		glVertex3fv(&polygon[1].Vertex[2].x);
		glVertex3fv(&polygon[1].Vertex[0].x);
		// Back Face
        glNormal3fv(&polygon[2].Vertex[0].nx);
		glVertex3fv(&polygon[2].Vertex[0].x);
		glVertex3fv(&polygon[2].Vertex[1].x);
		glVertex3fv(&polygon[2].Vertex[1].x);
		glVertex3fv(&polygon[2].Vertex[2].x);
		glVertex3fv(&polygon[2].Vertex[2].x);
		glVertex3fv(&polygon[2].Vertex[0].x);

		glVertex3fv(&polygon[3].Vertex[0].x);
		glVertex3fv(&polygon[3].Vertex[1].x);
		glVertex3fv(&polygon[3].Vertex[1].x);
		glVertex3fv(&polygon[3].Vertex[2].x);
		glVertex3fv(&polygon[3].Vertex[2].x);
		glVertex3fv(&polygon[3].Vertex[0].x);
		// Top Face
        glNormal3fv(&polygon[4].Vertex[0].nx);
		glVertex3fv(&polygon[4].Vertex[0].x);
		glVertex3fv(&polygon[4].Vertex[1].x);
		glVertex3fv(&polygon[4].Vertex[1].x);
		glVertex3fv(&polygon[4].Vertex[2].x);
		glVertex3fv(&polygon[4].Vertex[2].x);
		glVertex3fv(&polygon[4].Vertex[0].x);

		glVertex3fv(&polygon[5].Vertex[0].x);
		glVertex3fv(&polygon[5].Vertex[1].x);
		glVertex3fv(&polygon[5].Vertex[1].x);
		glVertex3fv(&polygon[5].Vertex[2].x);
		glVertex3fv(&polygon[5].Vertex[2].x);
		glVertex3fv(&polygon[5].Vertex[0].x);
		// Bottom Face
        glNormal3fv(&polygon[6].Vertex[0].nx);
		glVertex3fv(&polygon[6].Vertex[0].x);
		glVertex3fv(&polygon[6].Vertex[1].x);
		glVertex3fv(&polygon[6].Vertex[1].x);
		glVertex3fv(&polygon[6].Vertex[2].x);
		glVertex3fv(&polygon[6].Vertex[2].x);
		glVertex3fv(&polygon[6].Vertex[0].x);

		glVertex3fv(&polygon[7].Vertex[0].x);
		glVertex3fv(&polygon[7].Vertex[1].x);
		glVertex3fv(&polygon[7].Vertex[1].x);
		glVertex3fv(&polygon[7].Vertex[2].x);
		glVertex3fv(&polygon[7].Vertex[2].x);
		glVertex3fv(&polygon[7].Vertex[0].x);
		// Right face
        glNormal3fv(&polygon[8].Vertex[0].nx);
		glVertex3fv(&polygon[8].Vertex[0].x);
		glVertex3fv(&polygon[8].Vertex[1].x);
		glVertex3fv(&polygon[8].Vertex[1].x);
		glVertex3fv(&polygon[8].Vertex[2].x);
		glVertex3fv(&polygon[8].Vertex[2].x);
		glVertex3fv(&polygon[8].Vertex[0].x);

		glVertex3fv(&polygon[9].Vertex[0].x);
		glVertex3fv(&polygon[9].Vertex[1].x);
		glVertex3fv(&polygon[9].Vertex[1].x);
		glVertex3fv(&polygon[9].Vertex[2].x);
		glVertex3fv(&polygon[9].Vertex[2].x);
		glVertex3fv(&polygon[9].Vertex[0].x);
		// Left Face
        glNormal3fv(&polygon[10].Vertex[0].nx);
		glVertex3fv(&polygon[10].Vertex[0].x);
		glVertex3fv(&polygon[10].Vertex[1].x);
		glVertex3fv(&polygon[10].Vertex[1].x);
		glVertex3fv(&polygon[10].Vertex[2].x);
		glVertex3fv(&polygon[10].Vertex[2].x);
		glVertex3fv(&polygon[10].Vertex[0].x);

		glVertex3fv(&polygon[11].Vertex[0].x);
		glVertex3fv(&polygon[11].Vertex[1].x);
		glVertex3fv(&polygon[11].Vertex[1].x);
		glVertex3fv(&polygon[11].Vertex[2].x);
		glVertex3fv(&polygon[11].Vertex[2].x);
		glVertex3fv(&polygon[11].Vertex[0].x);
	glEnd();
    glPopMatrix();
    glEnable(GL_LIGHTING);
    glEnable(GL_TEXTURE_2D);

    DrawGrid();

    for (loop = 0; loop < SplineList.GetNumObjs(); loop++)
    {
        spline = SplineList.Get(loop);
		if(NULL == spline){TRACE("spline is NULL somehow");continue;}

        if (spline->Active)
        {
            if (VertexNumber > -1 && VertexNumber < (int)spline->Control.size() && currentSpline == loop)
            {
                //int iThisChild = GetDlgCtrlID(hWnd) - ID_MDI_FIRSTCHILD;
				//TRACE("SELECTED");
                GLfloat mat_ambient[] = { 1.0, 0.1, 0.1, 1.0 };
                GLfloat mat_diffuse[] = { 1.0, 0.1, 0.1, 1.0 };
                GLfloat mat_specular[] = { 1.0, 1.0, 1.0, 1.0 };
                glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
                glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
                glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
                glDisable(GL_TEXTURE_2D);
                glPushMatrix();
                glTranslatef(spline->Control[VertexNumber].x, spline->Control[VertexNumber].y, spline->Control[VertexNumber].z);
				//TRACE("SPHERE");
                gluQuadricOrientation(sphere, GLU_OUTSIDE);
                gluSphere(sphere,6 / Zoom,10.0,10.0);
                glPopMatrix();
                glEnable(GL_TEXTURE_2D);
            }

            for (size_t i=0; i < spline->Control.size(); i++)
            {
                glPointSize(5.0);
                glColor3f(spline->Red, spline->Green, spline->Blue);
                glDisable(GL_TEXTURE_2D);
                glDisable(GL_LIGHTING);
                glPushMatrix();
                glBegin(GL_POINTS);
                    glVertex3f(spline->Control[i].x, spline->Control[i].y, spline->Control[i].z);
                glEnd();
                glPopMatrix();
                glEnable(GL_TEXTURE_2D);
                glEnable(GL_LIGHTING);
            }

            VECTOR Output = bsplinepoint(spline);

            glPointSize(5.0);
            glColor3f(0.0, 1.0 ,0.0);
            glDisable(GL_TEXTURE_2D);
            glDisable(GL_LIGHTING);
            glPushMatrix();
            glBegin(GL_POINTS);
                    glVertex3f(Output.x, Output.y, Output.z);
					glVertex3fv(&camera[currentCamera].Position.x);
            glEnd();
            glPopMatrix();
            glEnable(GL_TEXTURE_2D);
            glEnable(GL_LIGHTING);
//TRACE("BSPLINE");
            bspline(spline);

            glColor3f(spline->Red, spline->Green, spline->Blue);
            glDisable(GL_TEXTURE_2D);
            glDisable(GL_LIGHTING);
            glPushMatrix();
            glBegin(GL_LINE_STRIP);
                for (size_t i=0; i < spline->Output.size();i++)//NumPoints; i++)
                {
                   glVertex3fv(&spline->Output[i].x);
                }
            glEnd();
            glPopMatrix();
            glEnable(GL_TEXTURE_2D);
            glEnable(GL_LIGHTING);
        }
    }
	DrawModelList();
}

void CHILD::MouseMove2D(RECT& WindowRect)
{
SPLINE* pSpline;
GLfloat CopyofMouseX,CopyofMouseY;

	CopyofMouseX = MouseX;
	CopyofMouseY = MouseY;

	pSpline = SplineList.GetNthObj(currentSpline);
	if(NULL == pSpline)
		{
			//TRACE("In CHILD::MouseMove2D, spline is null");
		//NOTE: This is likely the case at startup when no splines have been created yet.
			//return;
		VertexNumber = -1;
		}

            if(g_bRightMouseDrag2)                                   // If mouse flag set
            {
                if (MouseX < WindowRect.left || MouseX > WindowRect.right || MouseY < WindowRect.top || MouseY > WindowRect.bottom)
                {
                    MouseX = g_iMouseLastX2;
                    MouseY = g_iMouseLastY2;
                }

                g_iMouseDeltaX2 = MouseX - g_iMouseLastX2;   // Get mouse deltas
                g_iMouseDeltaY2 = MouseY - g_iMouseLastY2;
                g_iMouseLastX2 = MouseX;                    // Set these as last mouse position
                g_iMouseLastY2 = MouseY;

                Zoom -= (float)g_iMouseDeltaY2 / (100 / Zoom);
                if (Zoom > 100)
                    Zoom = 100;
                if (Zoom < 1)
                    Zoom = 1;
            }

            if(g_bLeftMouseDrag2)                              // If mouse flag set
            {
                if (MouseX < WindowRect.left || MouseX > WindowRect.right || MouseY < WindowRect.top || MouseY > WindowRect.bottom)
                {
                    MouseX = g_iMouseLastX2;
                    MouseY = g_iMouseLastY2;
                }

                g_iMouseDeltaX2 = MouseX - g_iMouseLastX2;   // Get mouse deltas
                g_iMouseDeltaY2 = MouseY - g_iMouseLastY2;
                g_iMouseLastX2 = MouseX;                     // Set this as the last mouse position
                g_iMouseLastY2 = MouseY;


                if (VertexNumber > -1 && pSpline && VertexNumber < (int)pSpline->Control.size())
                {
                    if (iType == 2)
                    {
                        pSpline->Control[VertexNumber].x += (float)g_iMouseDeltaX2 / Zoom;   // Apply mouse deltas to cube rotation values
                        pSpline->Control[VertexNumber].y -= (float)g_iMouseDeltaY2 / Zoom;
                    }
                    if (iType == 3)
                    {
                        pSpline->Control[VertexNumber].x += (float)g_iMouseDeltaX2 / Zoom;   // Apply mouse deltas to cube rotation values
            	        pSpline->Control[VertexNumber].z += (float)g_iMouseDeltaY2 / Zoom;
                    }
                    if (iType == 4)
                    {
                        pSpline->Control[VertexNumber].z += (float)g_iMouseDeltaX2 / Zoom;   // Apply mouse deltas to cube rotation values
                        pSpline->Control[VertexNumber].y -= (float)g_iMouseDeltaY2 / Zoom;
                    }
                }
                else
                {
                    HorizontalShift  -= (float)g_iMouseDeltaX2 / Zoom;
                    VerticalShift  += (float)g_iMouseDeltaY2 / Zoom;
                }
            }

            if (!g_bLeftMouseDrag2 && !g_bRightMouseDrag2)
            {
                if (MouseX > WindowRect.left && MouseX < WindowRect.right && MouseY > WindowRect.top && MouseY < WindowRect.bottom)
                {

					MouseX= CopyofMouseX + (-0.5 * WindowRect.right);//MouseX = LOWORD(lParam) + (-0.5 * WindowRect.right);

                    if (iType == 3)
						MouseY= CopyofMouseY + (-0.5 * WindowRect.bottom);//MouseY = HIWORD(lParam) + (-0.5 * WindowRect.bottom);
                    else
                        MouseY = -1*(CopyofMouseY + (-0.5 * WindowRect.bottom));///MouseY = -1 * (HIWORD(lParam) + (-0.5 * WindowRect.bottom));

                    ShortestDistance = 10000;
                    int Loop;
                    GLfloat TempX;
                    GLfloat TempY;
					if(NULL!= pSpline){
                    for (Loop = 0; Loop < (int)pSpline->Control.size(); Loop++)
                    {
                        //iThisChild = GetDlgCtrlID(hWnd) - ID_MDI_FIRSTCHILD;

                        if (iType == 2)
                        {
                            TempX = MouseX / Zoom - pSpline->Control[Loop].x + HorizontalShift;
                            TempY = MouseY / Zoom - pSpline->Control[Loop].y + VerticalShift;
                        }

                        if (iType == 3)
                        {
                            TempX = (MouseX / Zoom - pSpline->Control[Loop].x + HorizontalShift);
                            TempY = (MouseY / Zoom - pSpline->Control[Loop].z - VerticalShift);
                        }

                        if (iType == 4)
                        {
                            TempX = (MouseX / Zoom - pSpline->Control[Loop].z + HorizontalShift);
                            TempY = (MouseY / Zoom - pSpline->Control[Loop].y + VerticalShift);
                        }

                        if (sqrt((TempX * TempX) + (TempY * TempY)) < ShortestDistance)
                        {
                            ShortestDistance = sqrt((TempX * TempX) + (TempY * TempY));
                            VertexNumber = Loop;
                        }

                        if (ShortestDistance > 6 / Zoom)
                            VertexNumber = -1;
                    }//end loop
					}//end pSpline is not NULL
                }
            }

}

void CHILD::MouseMove3D(RECT& WindowRect)
{

            if (MouseX < WindowRect.left || MouseX > WindowRect.right || MouseY < WindowRect.top || MouseY > WindowRect.bottom)
            {
                MouseX = g_iMouseLastX;
                MouseY = g_iMouseLastY;
            }

            if (cameraMode == CAM_FREE)
            {
                if(g_bLeftMouseDrag)                                  // If mouse flag set
                {
                    g_iMouseDeltaX = MouseX - g_iMouseLastX;          // Get mouse deltas
                    g_iMouseDeltaY = MouseY - g_iMouseLastY;
                    g_iMouseLastX = MouseX;                           // Get new mouse position
                    g_iMouseLastY = MouseY;
                    camera[currentCamera].Delta_x = (GLfloat)g_iMouseDeltaY * 15.0;
                    camera[currentCamera].Delta_y = (GLfloat)g_iMouseDeltaX * 15.0;
				//	TRACE("MDY:%5.5f MDX:%5.5f by15%5.5f by15%5.5f",g_iMouseDeltaY,(GLfloat)g_iMouseDeltaY * 15.0,g_iMouseDeltaX,(GLfloat)g_iMouseDeltaX* 15.0);
                }

                if(g_bRightMouseDrag)                                 // If mouse flag set
                {
                    g_iMouseDeltaX = MouseX - g_iMouseLastX;          // Get mouse deltas
                    g_iMouseDeltaY = MouseY - g_iMouseLastY;          // Get mouse deltas
                    g_iMouseLastX = MouseX;                           // Set new last mouse position
                    g_iMouseLastY = MouseY;                           // Set new last mouse position
                    if (fabsf(g_iMouseDeltaX) > fabsf(g_iMouseDeltaY))
                        camera[currentCamera].Delta_z += (GLfloat)g_iMouseDeltaX * 10.0;
                    else
                        camera[currentCamera].Movement_z += (GLfloat)g_iMouseDeltaY * step;
                }
            }else if(CAM_AIRPLANE == cameraMode)
			{

                if(g_bRightMouseDrag)                                 // If mouse flag set
                {
                    g_iMouseDeltaX = MouseX - g_iMouseLastX;          // Get mouse deltas
                    g_iMouseDeltaY = MouseY - g_iMouseLastY;          // Get mouse deltas
                    g_iMouseLastX = MouseX;                           // Set new last mouse position
                    g_iMouseLastY = MouseY;                           // Set new last mouse position
                    if (fabsf(g_iMouseDeltaX) > fabsf(g_iMouseDeltaY))
                        camera[currentCamera].Delta_z += (GLfloat)g_iMouseDeltaX * 10.0;

                }
			}

}


