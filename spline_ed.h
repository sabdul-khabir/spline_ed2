// Vertex Class    by Alan Baylis 2001

#ifndef Spline_edH
#define Spline_edH

#include <windows.h>
#include <commctrl.h>              // Required for common controls
//#include <condefs.h>   //ed sak
#include <gl\gl.h>
#include <gl\glu.h>
#include <math.h>
#include <stdio.h>
#include "tll.h"                   // Templated linked list

#include "collision.h"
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
#include "glfont.h"
#include "splchild.h"
#include "bspline.h"          // Spline class & functions
#include "splsplinelist.h"
#include "splproplist.h"
#include "spl_types.h"
// Windows
extern char g_szMainClassName[];// = "MainWindow";
extern char g_szChildClassName[];// = "OpenGL";   // gl window class name
extern HINSTANCE g_hInst;
extern HWND g_hMDIClient;
extern HWND g_hMainWindow;
extern HWND g_hToolBar;                           // ToolBar handle
extern HWND g_hStatusBar;                         // Status bar handle
extern RECT g_rectChild;                          // RECT structure for child window dimensions
extern RECT screen;
extern PAINTSTRUCT ps;
extern char AppDirectory[MAX_PATH];               // This application's directory
extern GLfloat ApplicationStartTime;              // Start time required for spline timing
extern HDC g_hDC;                                 // Global DC handle (needed to get g_hRC)
extern HGLRC g_hRC;                               // Global RC handle (one per application)
extern HBRUSH hBrush;                             // Global Brush object
extern COLORREF crColor;                          // Global Color Reference

// Math
extern GLfloat pi;// = 3.141592;
extern GLfloat radian;//= pi / 180;
extern GLfloat epsilon;// = 0.05;

// Input
extern bool key[256];
extern bool released_key[256];

// Cameras
extern int currentCamera;// = 0;
const int numCameras = SPL_NUMCAMERAS;
extern GLfloat step;// = 5.0;

// Timing
extern GLfloat lasttime;
extern GLfloat multiplier;
extern int fps;

// Lights
extern int GL_LIGHT[8];// = {GL_LIGHT0, GL_LIGHT1, GL_LIGHT2, GL_LIGHT3, GL_LIGHT4, GL_LIGHT5, GL_LIGHT6, GL_LIGHT7};
extern int currentLight;// = 0;
const int numLights = SPL_NUMLIGHTS;

//Win32 text variables
extern COLORREF colorRGB;                                  // Color struct for Win32 text
extern RECT MainRect;                                      // Rect struct for Win32 text
extern LOGFONT LogFont;                                    // Font structs for Win32 text
extern HFONT hFont;
extern HFONT hOldFont;

//Defines
#define ID_MDI_CLIENT      4999             // ID for client menu
#define ID_MDI_FIRSTCHILD  50000            // Start ID for child windows



//Vertices for cube
extern VERTEX* vertex;// = new VERTEX[8];

// Cube polygons
extern POLYGON * polygon;// = new POLYGON[12];

// Texture
extern TEXTURE * texture;// = new TEXTURE[3];

// Camera
extern CAMERA * camera;// = new CAMERA[numCameras + 1];
extern CAMERA LastCam;

// Lighting
extern LIGHT * light;// = new LIGHT[numLights + 1];

// Dialogs
#define BUFFER_SIZE 256
extern HWND hWndOfDlg;
extern HWND hSplineDlg;
extern OPENFILENAME ofn;
extern int DialogInUse;// = 0;
extern char szText[BUFFER_SIZE];
extern GLfloat Color[3];// = {1.0, 1.0, 1.0};

// Collision functions


// Font

extern GLFONT myFont;

// Splines

//extern int numSplines;// = 1;             // Not zero based
extern int cameraMode;// = 0;             // Camera mode (0 = Free, 1 = Look, 2 = Follow)
extern int currentSpline;// = 0;          // Current spline to work with or use for a path
extern int lookAtPath;// = 0;             // Spline to look at when in Follow mode
extern char SplineFileName[MAX_PATH];  // filename and path to the spline data
extern SPLINE* spline;                 // Global pointer for working with the splines from list
extern cSPLINELIST SplineList;
                                // Also note that the objects you want to put in
                                // the list must have the default constructor and destructor.

// Windows functions and processes
//#include "winfuncs.h"

// General functions
//#include "general.h"

// Control point selection variables
extern bool g_bLeftMouseDrag;// = 0;                     // Mouse capture flags
extern bool g_bRightMouseDrag;//= 0;
extern GLfloat g_iMouseLastX;                             // Holds previous X position of mouse
extern GLfloat g_iMouseLastY;                             // Holds previous Y position of mouse
extern GLfloat g_iMouseDeltaX;                            // Holds the mouse increment in X since LastX
extern GLfloat g_iMouseDeltaY;                            // Holds the mouse increment in Y since LastY
extern bool g_bLeftMouseDrag2;// = 0;                    // Mouse capture flag
extern bool g_bRightMouseDrag2;// = 0;
extern GLfloat g_iMouseLastX2;                            // Holds previous X position of mouse
extern GLfloat g_iMouseLastY2;                            // Holds previous Y position of mouse
extern GLfloat g_iMouseDeltaX2;                           // Holds the mouse increment in X since LastX
extern GLfloat g_iMouseDeltaY2;                           // Holds the mouse increment in Y since LastY
extern int VertexNumber;                              // Vertex number for control point selection
extern GLfloat ShortestDistance;// = 10000;                  // Global work variables for control point selection
extern GLfloat MouseX;
extern GLfloat MouseY;
extern GLUquadricObj * sphere;// = gluNewQuadric();      // sphere for control point selection

const int g_iMaxChild = SPL_MAXCHILD;                          // Maximum number of child windows wanted
extern int g_iNumChild;// = 0;                           // Number of child windows created
extern CHILD* g_child;// = new CHILD[g_iMaxChild];       // Create the CHILD structures

//below is all [SAK]
#include "common3d.h"
const int g_iMaxProps = SPL_MAXPROPS;//[SAK] seems to be a popular number

extern t3DModel* gProp;	//to access proplist
extern cPROPLIST PropList;

extern int g_eSkyType;// =  TSKY_NONE;
extern GLfloat g_fGridSize;// = 20.0f;
extern GLfloat g_fGridStep;// = 1.0f;
extern GLfloat g_fGridColor[3];//normalized RGB
extern GLfloat g_fAirSpeed;// = 3.0f;
extern GLfloat g_fPDistance;// = 3.0f;
extern GLfloat g_fPTime;//     = 3.0f;
extern int g_eAirMode;// = TAIRMODE_DISTANCE;


#endif