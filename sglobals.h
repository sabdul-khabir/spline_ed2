#ifndef SGLOBALS_H
#define SGLOBALS_H

#include <windows.h>
#include <commdlg.h>
#include <commctrl.h>              // Required for common controls
//#include <condefs.h>   //ed sak
#pragma warning( disable : 4018 ) 
#include <gl\gl.h>
#include <gl\glu.h>
#include <math.h>
#include <stdio.h>
#include "tll.h"                   // Templated linked list
#include "splsplinelist.h"
#include "splproplist.h"
//#include "resource.rh"
//#pragma hdrstop

#include "spl_types.h"

// Windows
char g_szMainClassName[] = "MainWindow";
char g_szChildClassName[]= "OpenGL";   // child window class name
HINSTANCE g_hInst;
HWND g_hMDIClient;
HWND g_hMainWindow;
HWND g_hToolBar;                           // ToolBar handle
HWND g_hStatusBar;                         // Status bar handle
RECT g_rectChild;                          // RECT structure for child window dimensions
RECT screen;
PAINTSTRUCT ps;
char AppDirectory[MAX_PATH];               // This application's directory
GLfloat ApplicationStartTime;              // Start time required for spline timing
HDC g_hDC;                                 // Global DC handle (needed to get g_hRC)
HGLRC g_hRC;                               // Global RC handle (one per application)
HBRUSH hBrush;                             // Global Brush object
COLORREF crColor;                          // Global Color Reference

// Math
GLfloat pi = (GLfloat)M_PI;
GLfloat radian = pi / 180.0f;
GLfloat epsilon = SPL_EPSILON;


// Input
bool key[256];
bool released_key[256];

// Cameras
int currentCamera = 0;
const int numCameras = SPL_NUMCAMERAS;
GLfloat step = 5.0;

// Timing
GLfloat lasttime;
GLfloat multiplier;
int fps;

// Lights
int GL_LIGHT[8] = {GL_LIGHT0, GL_LIGHT1, GL_LIGHT2, GL_LIGHT3, GL_LIGHT4, GL_LIGHT5, GL_LIGHT6, GL_LIGHT7};
int currentLight = 0;
const int numLights = SPL_NUMLIGHTS;

//Win32 text variables
COLORREF colorRGB;                                  // Color struct for Win32 text
RECT MainRect;                                      // Rect struct for Win32 text
LOGFONT LogFont;                                    // Font structs for Win32 text
HFONT hFont;
HFONT hOldFont;



// General classes
#include "vector.h"
#include "vertex.h"
#include "quat.h"
#include "matrix.h"
#include "texture.h"
#include "math.h"
#include "polygon.h"

// Object base class and derived classes
#include "object.h"
#include "camera.h"
#include "light.h"

//Vertices for cube
VERTEX v8[8];
VERTEX* vertex = v8;//new VERTEX[8];

// Cube polygons
POLYGON p12[12];
POLYGON * polygon = p12;//new POLYGON[12];

// Texture
TEXTURE t3[3];//
TEXTURE * texture = t3;//new TEXTURE[3];

// Camera
CAMERA cnp1[numCameras];//
CAMERA * camera = cnp1;//new CAMERA[numCameras + 1];
CAMERA LastCam;

// Lighting
LIGHT lnp1[numLights];
LIGHT * light = lnp1;//new LIGHT[numLights + 1];

// Dialogs

HWND hWndOfDlg;
HWND hSplineDlg;
OPENFILENAME ofn;
int DialogInUse = 0;
char szText[BUFFER_SIZE];
GLfloat Color[3] = {1.0, 1.0, 1.0};

// Collision functions
#include "collision.h"

// Font
#include "glfont.h"
GLFONT myFont;

// Splines
#include "bspline.h"          // Spline class & functions
//int numSplines = 1;             // Not zero based
int cameraMode = 0;             // Camera mode (0 = Free, 1 = Look, 2 = Follow)
int currentSpline = -1;          // Current spline to work with or use for a path
//[SAK] 'currentSpline' refers to the (n)th spline in the linked list
int lookAtPath = -1;             // Spline to look at when in Follow mode
char SplineFileName[MAX_PATH];  // filename and path to the spline data
SPLINE* spline;                 // Global pointer for working with the splines from list
//LinkedList<SPLINE> SplineList;  // Spline list. Note that you can't make this a pointer.
cSPLINELIST SplineList;
                                // Also note that the objects you want to put in
                                // the list must have the default constructor and destructor.

// Control point selection variables
bool g_bLeftMouseDrag = 0;                     // Mouse capture flags
bool g_bRightMouseDrag = 0;
GLfloat g_iMouseLastX;                             // Holds previous X position of mouse
GLfloat g_iMouseLastY;                             // Holds previous Y position of mouse
GLfloat g_iMouseDeltaX;                            // Holds the mouse increment in X since LastX
GLfloat g_iMouseDeltaY;                            // Holds the mouse increment in Y since LastY
bool g_bLeftMouseDrag2 = 0;                    // Mouse capture flag
bool g_bRightMouseDrag2 = 0;
GLfloat g_iMouseLastX2;                            // Holds previous X position of mouse
GLfloat g_iMouseLastY2;                            // Holds previous Y position of mouse
GLfloat g_iMouseDeltaX2;                           // Holds the mouse increment in X since LastX
GLfloat g_iMouseDeltaY2;                           // Holds the mouse increment in Y since LastY
int VertexNumber=-1;                              // Vertex number for control point selection
GLfloat ShortestDistance = 10000;                  // Global work variables for control point selection
GLfloat MouseX;
GLfloat MouseY;
GLUquadricObj * sphere;// = gluNewQuadric();      // sphere for control point selection

#include "splchild.h"

const int g_iMaxChild = SPL_MAXCHILD;                          // Maximum number of child windows wanted
int g_iNumChild = 0;                           // Number of child windows created
CHILD cmaxc[g_iMaxChild];
CHILD* g_child = cmaxc;//new CHILD[g_iMaxChild];       // Create the CHILD structures
//below is all [SAK]
#include "common3d.h"
const int g_iMaxProps = SPL_MAXPROPS;//[SAK] seems to be a popular number
t3DModel* gProp;	//to access proplist
cPROPLIST PropList;

int g_eSkyType =  TSKY_NONE;
GLfloat g_fGridSize = 20.0f;
GLfloat g_fGridStep = 1.0f;
GLfloat g_fGridColor[3];//normalized RGB

GLfloat g_fAirSpeed = 53.0f;
GLfloat g_fPDistance = 13.0f;
GLfloat g_fPTime     = 13.0f;
int g_eAirMode = TAIRMODE_DISTANCE;


#endif