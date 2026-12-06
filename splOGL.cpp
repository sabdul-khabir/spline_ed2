#include <windows.h>
#include <gl\gl.h>
#include <gl\glu.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#pragma warning( disable : 4244 ) //conversion from 'double' to 'float', possible loss of data
#pragma warning( disable : 4305 ) //truncation from 'const double' to 'float'
#pragma warning( once : 4800 ) //'unsigned int' : forcing value to bool 'true' or 'false' (performance warning)

#include "spline_ed.h"
#include "splogl.h"
#include "smath.h"
#include "splglwindows.h"
#include "splgeneral.h"
#include "a_timer.h"

void splInitOGLContext(void)
{
	    g_hDC = GetDC(g_hMainWindow);   // Set global device context

    PIXELFORMATDESCRIPTOR pfd;
    ZeroMemory(&pfd, sizeof(pfd));
    pfd.nSize = sizeof(pfd);
    pfd.nVersion = 1;
    pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
    pfd.iPixelType = PFD_TYPE_RGBA;
    pfd.cColorBits = 24;
    pfd.cDepthBits = 16;
    pfd.iLayerType = PFD_MAIN_PLANE;
    int iFormat = ChoosePixelFormat(g_hDC, &pfd);
    SetPixelFormat(g_hDC, iFormat, &pfd);

    g_hRC = wglCreateContext(g_hDC);  // Set global rendering context
    wglMakeCurrent(g_hDC, g_hRC);     // Make the main window the current DC and RC to load textures
}
void SetGLSky(void);
void ReleaseGLSky(void);
GLvoid SetSplines();
//Only one-time initializations should be in here
int splInitOGL(GLsizei Width, GLsizei Height)
{
    ResetAppTime();	//time zero for spline animation
    SetGLProperties();
    SetGLMaterial();
    SetGLLighting();
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    SetGLWorld();
    SetGLCamera();
	SetGLSky();
	sphere = gluNewQuadric();      // sphere for control point selection
    SetSplines();                              // Create/Load splines from data file
	SplineFileName[0] = '\0';
	g_fGridColor[0]=0.0f;//set initial grid color
	g_fGridColor[1]=1.0f;
	g_fGridColor[2]=0.0f;
    // Init child windows
	splResetChildStruct();
    for (int loop = 0; loop < g_iMaxChild; loop++)
    {
        g_child[loop].Zoom = 5.0;             // Set default values
        g_child[loop].HorizontalShift = 0.0;
        g_child[loop].VerticalShift = 0.0;
    }

    // Create the font texture (looked up like the other data files, e.g. next to the .exe)
	const char* fontPath = GetGoodPath("roman.glf");
    if(!glFontCreate(&myFont, fontPath ? fontPath : "roman.glf", 0))
		TRACE("Unable to load the font roman.glf");

    if (!SetGLTexture())
        return 0;
    else
        return 1;
}
//load dome and box meshes
extern t3DModel* g_pSkyDome;
extern t3DModel* g_pSkyBox;
extern GLuint g_SkyTexture;
extern char g_SkyName[_MAX_PATH];//
extern BOOL LoadSkyTexture(const char *strTextureFileName);
void SetGLSky(void)
{
	ReleaseGLSky();

	g_pSkyDome = LoadModel("dome.obj");
	g_pSkyBox  = LoadModel("box.obj");
	LoadSkyTexture("sky.png");

}
void ReleaseGLSky(void)//to be called at shutdown
{
	delete g_pSkyDome;
	delete g_pSkyBox;
	if(GL_TRUE == glIsTexture(g_SkyTexture))
		glDeleteTextures(1,&g_SkyTexture);

	g_pSkyDome = g_pSkyBox = NULL;
	g_SkyTexture = 0xFFFFFFFF;
	g_SkyName[0] = '\0';
}
//Releases everything that lives in the OpenGL context, then the context itself.
//Called from the main window's WM_DESTROY, while its device context is still valid.
void splShutdownOGL(void)
{
	if(g_hRC)
	{
		wglMakeCurrent(g_hDC, g_hRC);
		PropList.DeleteObjList();	//model textures
		ReleaseGLSky();
		glFontDestroy(&myFont);
		if(sphere)
		{
			gluDeleteQuadric(sphere);
			sphere = NULL;
		}
		wglMakeCurrent(NULL, NULL);
		wglDeleteContext(g_hRC);
		g_hRC = NULL;
	}
	if(g_hDC)
	{
		ReleaseDC(g_hMainWindow, g_hDC);
		g_hDC = NULL;
	}
}
void DrawGLSkyModel(t3DModel* pModel);
void DrawGLSky(void)
{

	switch(g_eSkyType){
	case TSKY_BOX:
		if(NULL == g_pSkyBox)return;
			g_pSkyBox->scale.x = g_pSkyBox->scale.y = g_pSkyBox->scale.z = g_fGridSize*3.0;
			DrawGLSkyModel(g_pSkyBox);
		break;
	case TSKY_DOME:
		if(NULL == g_pSkyDome)return;
			g_pSkyDome->scale.x =g_pSkyDome->scale.y = g_pSkyDome->scale.z = g_fGridSize*3.0;
			DrawGLSkyModel(g_pSkyDome);
		break;
	default:
		return;
	}
}
//A more general RenderModel() would allow us to use it to render the sky dome/box
void DrawGLSkyModel(t3DModel* pModel)
{
GLboolean bWasOn,bWasTex;

	//Push some settings
		glGetBooleanv(GL_LIGHTING ,&bWasOn);
		glGetBooleanv(GL_TEXTURE_2D,&bWasTex);

	//The sky is drawn first and is viewed from inside: draw it without depth so
	//everything else (including paths outside its radius) appears in front of it,
	//and without culling because its faces point outward.
	glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
	glDisable(GL_LIGHTING);
	// I am going to attempt to explain what is going on below up here as not to clutter the
	// code below.  We have a model that has a certain amount of objects and textures.  We want
	// to go through each object in the model, bind it's texture map to it, then render it.
	// To render the current object, we go through all of it's faces (Polygons).
	// What is a face you ask?  A face is just (in this case) a triangle of the object.
	// For instance, a cube has 12 faces because each side has 2 triangles.
	// You might be thinking.  Well, if there are 12 faces in a cube, that makes
	// 36 vertices that we needed to read in for that object.  Not really true.  Because
	// a lot of the vertices are the same, since they share sides, they only need to save
	// 8 vertices, and ignore the duplicates.  Then, you have an array of all the
	// unique vertices in that object.  No 2 vertices will be the same.  This cuts down
	// on memory.  Then, another array is saved, which is the index numbers for each face,
	// which index in to that array of vertices.  That might sound silly, but it is better
	// than saving tons of duplicate vertices.  The same thing happens for UV coordinates.
	// You don't save duplicate UV coordinates, you just save the unique ones, then an array
	// that index's into them.  This might be confusing, but most 3D files use this format.
	// This loop below will stay the same for most file formats that you load, so all you need
	// to change is the loading code.  You don't need to change this loop (Except for animation).
	glPushMatrix();
	glScalef(pModel->scale.x,pModel->scale.y,pModel->scale.z);

	// Since we know how many objects our model has, go through each of them.
	for(int i = 0; i < pModel->numOfObjects; i++)
	{
		// Make sure we have valid objects just in case. (size() is in the vector class)
		if(pModel->pObject.size() <= 0) break;

		// Get the current object that we are displaying
		t3DObject *pObject = &pModel->pObject[i];

		// Check to see if this object has a texture map, if so bind the texture to it.
		if(pObject->bHasTexture) {

			// Turn on texture mapping and turn off color
			glEnable(GL_TEXTURE_2D);

			// Reset the color to normal again
			glColor3ub(255, 255, 255);

			glBindTexture(GL_TEXTURE_2D, g_SkyTexture);

		} else {

			// Turn off texture mapping and turn on color
			glDisable(GL_TEXTURE_2D);

			// Reset the color to normal again
			glColor3ub(255, 255, 255);
		}

		// This determines if we are in wireframe or normal mode
		glBegin(GL_TRIANGLES);					// Begin drawing with our selected mode (triangles or lines)

			// Go through all of the faces (polygons) of the object and draw them
			for(int j = 0; j < pObject->numOfFaces; j++)
			{
				// Go through each corner of the triangle and draw it.
				for(int whichVertex = 0; whichVertex < 3; whichVertex++)
				{
					// Get the index for each point of the face
					int index = pObject->pFaces[j].vertIndex[whichVertex];

					// Give OpenGL the normal for this vertex.
					glNormal3f(pObject->pNormals[ index ].x, pObject->pNormals[ index ].y, pObject->pNormals[ index ].z);

					// If the object has a texture associated with it, give it a texture coordinate.
					if(pObject->bHasTexture) {

						// Make sure there was a UVW map applied to the object or else it won't have tex coords.
						if(pObject->pTexVerts) {
							// Texture coordinates have their own index per face corner
							int coordIndex = pObject->pFaces[j].coordIndex[whichVertex];
							if(coordIndex >= 0 && coordIndex < pObject->numTexVertex)
								glTexCoord2f(pObject->pTexVerts[ coordIndex ].x, pObject->pTexVerts[ coordIndex ].y);
						}
					} else {

						// Make sure there is a valid material/color assigned to this object.
						// You should always at least assign a material color to an object,
						// but just in case we want to check the size of the material list.
						// if the size is at least one, and the material ID != -1,
						// then we have a valid material.
						if(pModel->pMaterials.size() && pObject->materialID >= 0)
						{
							// Get and set the color that the object is, since it must not have a texture
							BYTE *pColor = pModel->pMaterials[pObject->materialID].color;

							// Assign the current color to this model
							glColor3ub(pColor[0], pColor[1], pColor[2]);
						}
					}

					// Pass in the current vertex of the object (Corner of current face)
					glVertex3f(pObject->pVerts[ index ].x, pObject->pVerts[ index ].y, pObject->pVerts[ index ].z);
				}
			}

		glEnd();								// End the drawing
	}
	glPopMatrix();
	//Pop light settings

	glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);

	if(GL_TRUE==bWasOn)
	glEnable(GL_LIGHTING);
	if(GL_FALSE==bWasTex)
		glDisable(GL_TEXTURE_2D);
}
// Sets the 3D Projection matrix. The Modelview matrix is set in the DrawGLScene routines
GLvoid Set3DProjection(GLsizei iWidth, GLsizei iHeight)
{
    if(iHeight == 0)
    {
        iHeight = 1;
    }
    glViewport(0, 0, iWidth, iHeight);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0,(GLfloat)iWidth/(GLfloat)iHeight, 0.8, 200.0);
}

// Sets the 2D Projection matrix.
GLvoid Set2DProjection(CHILD* Child, GLsizei iWidth, GLsizei iHeight)
{
    if(iHeight == 0)
    {
        iHeight = 1;
    }
    glViewport(0, 0, iWidth, iHeight);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    if (!Child->Zoom)
        Child->Zoom = 1.0;
    GLfloat Left = -(((GLfloat)iWidth * 0.5) / Child->Zoom) + Child->HorizontalShift;
    GLfloat Right = (((GLfloat)iWidth * 0.5) / Child->Zoom) + Child->HorizontalShift;
    GLfloat Top = -(((GLfloat)iHeight * 0.5) / Child->Zoom) + Child->VerticalShift;
    GLfloat Bottom = (((GLfloat)iHeight * 0.5) / Child->Zoom) + Child->VerticalShift;
    glOrtho(Left, Right, Top, Bottom, -200, 200);
}

GLvoid SetSplines()
{
	srand( (unsigned)time( NULL ) );	//for random colors of paths and of positions

}

GLvoid SetGLLighting()         // Loop through and reset all the lights
{
    glEnable(GL_LIGHTING);
    int temp;
    for (temp = 0; temp < numLights; temp++)
    {
		light[temp].LightNumber = temp;
        light[temp].Reset();	//materials and stuff are reset(LightNumber needs to be set)
	    light[temp].Positional = TRUE;
		light[temp].bActive = FALSE;
		if(0==temp)light[temp].bActive = TRUE;//have one light on to see things
		light[temp].Update();	//enable this one light
    }
}

GLvoid SetGLCamera()          // Loop through and reset all the cameras
{
    int temp;
    for(temp = 0; temp < numCameras; temp++)
        camera[temp].Reset();
}

GLvoid SetGLWorld()            // Initialize the world data
{
//Front
    polygon[0].Vertex[0].x = -1.0;
    polygon[0].Vertex[0].y = -1.0;
    polygon[0].Vertex[0].z = -4.0;
    polygon[0].Vertex[1].x = 1.0;
    polygon[0].Vertex[1].y = -1.0;
    polygon[0].Vertex[1].z = -4.0;
    polygon[0].Vertex[2].x = 1.0;
    polygon[0].Vertex[2].y = 1.0;
    polygon[0].Vertex[2].z = -4.0;

    polygon[1].Vertex[0].x = -1.0;
    polygon[1].Vertex[0].y = -1.0;
    polygon[1].Vertex[0].z = -4.0;
    polygon[1].Vertex[1].x = 1.0;
    polygon[1].Vertex[1].y = 1.0;
    polygon[1].Vertex[1].z = -4.0;
    polygon[1].Vertex[2].x = -1.0;
    polygon[1].Vertex[2].y = 1.0;
    polygon[1].Vertex[2].z = -4.0;
//Back
    polygon[2].Vertex[0].x = 1.0;
    polygon[2].Vertex[0].y = -1.0;
    polygon[2].Vertex[0].z = -6.0;
    polygon[2].Vertex[1].x = -1.0;
    polygon[2].Vertex[1].y = -1.0;
    polygon[2].Vertex[1].z = -6.0;
    polygon[2].Vertex[2].x = -1.0;
    polygon[2].Vertex[2].y = 1.0;
    polygon[2].Vertex[2].z = -6.0;

    polygon[3].Vertex[0].x = 1.0;
    polygon[3].Vertex[0].y = -1.0;
    polygon[3].Vertex[0].z = -6.0;
    polygon[3].Vertex[1].x = -1.0;
    polygon[3].Vertex[1].y = 1.0;
    polygon[3].Vertex[1].z = -6.0;
    polygon[3].Vertex[2].x = 1.0;
    polygon[3].Vertex[2].y = 1.0;
    polygon[3].Vertex[2].z = -6.0;
//Left
    polygon[4].Vertex[0].x = -1.0;
    polygon[4].Vertex[0].y = -1.0;
    polygon[4].Vertex[0].z = -6.0;
    polygon[4].Vertex[1].x = -1.0;
    polygon[4].Vertex[1].y = -1.0;
    polygon[4].Vertex[1].z = -4.0;
    polygon[4].Vertex[2].x = -1.0;
    polygon[4].Vertex[2].y = 1.0;
    polygon[4].Vertex[2].z = -4.0;

    polygon[5].Vertex[0].x = -1.0;
    polygon[5].Vertex[0].y = -1.0;
    polygon[5].Vertex[0].z = -6.0;
    polygon[5].Vertex[1].x = -1.0;
    polygon[5].Vertex[1].y = 1.0;
    polygon[5].Vertex[1].z = -4.0;
    polygon[5].Vertex[2].x = -1.0;
    polygon[5].Vertex[2].y = 1.0;
    polygon[5].Vertex[2].z = -6.0;
//Right
    polygon[6].Vertex[0].x = 1.0;
    polygon[6].Vertex[0].y = -1.0;
    polygon[6].Vertex[0].z = -4.0;
    polygon[6].Vertex[1].x = 1.0;
    polygon[6].Vertex[1].y = -1.0;
    polygon[6].Vertex[1].z = -6.0;
    polygon[6].Vertex[2].x = 1.0;
    polygon[6].Vertex[2].y = 1.0;
    polygon[6].Vertex[2].z = -6.0;

    polygon[7].Vertex[0].x = 1.0;
    polygon[7].Vertex[0].y = -1.0;
    polygon[7].Vertex[0].z = -4.0;
    polygon[7].Vertex[1].x = 1.0;
    polygon[7].Vertex[1].y = 1.0;
    polygon[7].Vertex[1].z = -6.0;
    polygon[7].Vertex[2].x = 1.0;
    polygon[7].Vertex[2].y = 1.0;
    polygon[7].Vertex[2].z = -4.0;
//Top
    polygon[8].Vertex[0].x = 1.0;
    polygon[8].Vertex[0].y = 1.0;
    polygon[8].Vertex[0].z = -4.0;
    polygon[8].Vertex[1].x = 1.0;
    polygon[8].Vertex[1].y = 1.0;
    polygon[8].Vertex[1].z = -6.0;
    polygon[8].Vertex[2].x = -1.0;
    polygon[8].Vertex[2].y = 1.0;
    polygon[8].Vertex[2].z = -6.0;

    polygon[9].Vertex[0].x = 1.0;
    polygon[9].Vertex[0].y = 1.0;
    polygon[9].Vertex[0].z = -4.0;
    polygon[9].Vertex[1].x = -1.0;
    polygon[9].Vertex[1].y = 1.0;
    polygon[9].Vertex[1].z = -6.0;
    polygon[9].Vertex[2].x = -1.0;
    polygon[9].Vertex[2].y = 1.0;
    polygon[9].Vertex[2].z = -4.0;
//Bottom
    polygon[10].Vertex[0].x = -1.0;
    polygon[10].Vertex[0].y = -1.0;
    polygon[10].Vertex[0].z = -4.0;
    polygon[10].Vertex[1].x = -1.0;
    polygon[10].Vertex[1].y = -1.0;
    polygon[10].Vertex[1].z = -6.0;
    polygon[10].Vertex[2].x = 1.0;
    polygon[10].Vertex[2].y = -1.0;
    polygon[10].Vertex[2].z = -6.0;

    polygon[11].Vertex[0].x = -1.0;
    polygon[11].Vertex[0].y = -1.0;
    polygon[11].Vertex[0].z = -4.0;
    polygon[11].Vertex[1].x = 1.0;
    polygon[11].Vertex[1].y = -1.0;
    polygon[11].Vertex[1].z = -6.0;
    polygon[11].Vertex[2].x = 1.0;
    polygon[11].Vertex[2].y = -1.0;
    polygon[11].Vertex[2].z = -4.0;

    polygon[0].SetNormal();
    polygon[1].SetNormal();
    polygon[2].SetNormal();
    polygon[3].SetNormal();
    polygon[4].SetNormal();
    polygon[5].SetNormal();
    polygon[6].SetNormal();
    polygon[7].SetNormal();
    polygon[8].SetNormal();
    polygon[9].SetNormal();
    polygon[10].SetNormal();
    polygon[11].SetNormal();
}

GLvoid SetGLProperties()
{
    glCullFace(GL_BACK);
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glClearDepth(1.0);
    glDepthFunc(GL_LESS);
    glEnable(GL_DEPTH_TEST);
    glShadeModel(GL_SMOOTH);
    glEnable(GL_NORMALIZE);
    glEnable(GL_CULL_FACE);
}

GLvoid SetGLProjection(GLsizei Width, GLsizei Height)
{
    if (Height==0)
        Height=1;
    glViewport(0, 0, Width, Height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0,(GLfloat)Width/(GLfloat)Height,0.5,200.0);
}

GLvoid SetGLView(GLsizei Width, GLsizei Height)
{
	SetGLProjection(Width, Height);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
}

GLvoid SetGLMaterial()
{
    GLfloat mat_ambient[] = { 1.0, 1.0, 1.0, 1.0 };
    GLfloat mat_diffuse[] = { 1.0, 1.0, 1.0, 1.0 };
    GLfloat mat_specular[] = { 0.9, 0.9, 0.9, 1.0 };
    GLfloat mat_emission[] = { 0.0, 0.0, 0.0, 1.0 };
    GLfloat mat_shininess[] = { 80.0 };

    glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
    glMaterialfv(GL_FRONT, GL_EMISSION, mat_emission);
    glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess);
}

int SetGLTexture()
{
	glEnable(GL_TEXTURE_2D);
	strcpy_s(texture[0].TexName, "tile.tga");
	if (!texture[0].LoadTGA())
	{
		MessageBox(g_hMainWindow,"Failed to load tile.tga","Error",MB_OK|MB_ICONERROR);
		return FALSE;
	}
	strcpy_s(texture[1].TexName, "halo.tga");
	if (!texture[1].LoadTGA())
	{
		MessageBox(g_hMainWindow,"Failed to load halo image","Error",MB_OK|MB_ICONERROR);
		return FALSE;
	}
	strcpy_s(texture[2].TexName, "fire.tga");
	if (!texture[2].LoadTGA())
	{
		MessageBox(g_hMainWindow,"Failed to load fire image","Error",MB_OK|MB_ICONERROR);
		return FALSE;
	}
	return TRUE;
}

//  A halo type billboard that always faces the camera
GLvoid DrawHalo()
{
    GLfloat halfwidth = 2;
    GLfloat halfheight = 2;

    MATRIX mat;
    glGetFloatv(GL_MODELVIEW_MATRIX, mat.Element);

    VECTOR right;
    right.x = mat.Element[0];
    right.y = mat.Element[4];
    right.z = mat.Element[8];
    right.Normalize();
    right.x *= halfwidth;
    right.y *= halfwidth;
    right.z *= halfwidth;

    VECTOR up;
    up.x = mat.Element[1];
    up.y = mat.Element[5];
    up.z = mat.Element[9];
    up.Normalize();
    up.x *= halfheight;
    up.y *= halfheight;
    up.z *= halfheight;

/*
   If you are using a quake style camera that doesn't roll
   then you can use the following commented code to make a conventional
   billboard remain vertical. If you are using a camera with 6DOF however,
   then this will not work.
*/

/*
    up.x = 0.0;
    up.z = 0.0;
    right.y = 0.0;
//*/

    GLfloat mat_ambient[] = { 0.2, 0.2, 0.2, 1.0 };
    GLfloat mat_diffuse[] = { 0.8, 0.8, 0.8, 1.0 };
    glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_ALPHA_TEST);
    glAlphaFunc(GL_GREATER, 0);
    glDisable(GL_LIGHTING);
    glColor4f(1.0, 1.0, 1.0, 1.0);
    glBindTexture(GL_TEXTURE_2D, texture[1].TexID);
    glPopMatrix();
        glBegin(GL_QUADS);
            glTexCoord2f(0.0f, 0.0f); glVertex3f(light[currentLight].Position.x + (-right.x - up.x), light[currentLight].Position.y + (-right.y - up.y), light[currentLight].Position.z + (-right.z - up.z));
            glTexCoord2f(1.0f, 0.0f); glVertex3f(light[currentLight].Position.x + (right.x - up.x), light[currentLight].Position.y + (right.y - up.y), light[currentLight].Position.z + (right.z - up.z));
            glTexCoord2f(1.0f, 1.0f); glVertex3f(light[currentLight].Position.x + (right.x + up.x), light[currentLight].Position.y + (right.y + up.y), light[currentLight].Position.z + (right.z + up.z));
            glTexCoord2f(0.0f, 1.0f); glVertex3f(light[currentLight].Position.x + (up.x - right.x), light[currentLight].Position.y + (up.y - right.y), light[currentLight].Position.z + (up.z - right.z));
        glEnd();
    glPopMatrix();
    glEnable(GL_LIGHTING);
    glDisable(GL_ALPHA);
    glDisable(GL_BLEND);
}

//  A fire type billboard that rotates to face the camera but remains vertical
GLvoid DrawFire()
{
    GLfloat halfwidth = 1.0;
    GLfloat halfheight = 2.0;
    VECTOR FirePosition(3.0, -2.0 + halfheight, -8.0);
//  Get the vector from the billboard position to the camera
    VECTOR A;
    A.x = (camera[currentCamera].Position.x - FirePosition.x);
    A.y = (camera[currentCamera].Position.y - FirePosition.y);
    A.z = (camera[currentCamera].Position.z - FirePosition.z);
    A.Normalize();
// Set a vector to the standard up vector
    VECTOR B;
    B.x = (0);
    B.y = (1);
    B.z = (0);
    B.Normalize();
// Take the cross product of these vectors to find a vector perpendicular to the camera
    VECTOR C = CrossVector(A, B);
    C.Normalize();

// Negate the perpendicular vector to make the billboard face the front
    VECTOR right;
    right.x = -C.x * halfwidth;
    right.y = -C.y * halfwidth;
    right.z = -C.z * halfwidth;

    VECTOR up;
    up.x = 0;
    up.y = 1 * halfheight;
    up.z = 0;

// Continue as normal
    GLfloat mat_ambient[] = { 0.2, 0.2, 0.2, 1.0 };
    GLfloat mat_diffuse[] = { 0.8, 0.8, 0.8, 1.0 };
    glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_ALPHA_TEST);
    glAlphaFunc(GL_GREATER, 0);
    glDisable(GL_LIGHTING);
    glColor4f(1.0, 1.0, 1.0, 1.0);
    glBindTexture(GL_TEXTURE_2D, texture[2].TexID);
    glPopMatrix();
        glBegin(GL_QUADS);
            glTexCoord2f(0.0f, 0.0f); glVertex3f(FirePosition.x + (-right.x - up.x), FirePosition.y + (-right.y - up.y), FirePosition.z + (-right.z - up.z));
            glTexCoord2f(1.0f, 0.0f); glVertex3f(FirePosition.x + (right.x - up.x), FirePosition.y + (right.y - up.y), FirePosition.z + (right.z - up.z));
            glTexCoord2f(1.0f, 1.0f); glVertex3f(FirePosition.x + (right.x + up.x), FirePosition.y + (right.y + up.y), FirePosition.z + (right.z + up.z));
            glTexCoord2f(0.0f, 1.0f); glVertex3f(FirePosition.x + (up.x - right.x), FirePosition.y + (up.y - right.y), FirePosition.z + (up.z - right.z));
        glEnd();
    glPopMatrix();
    glEnable(GL_LIGHTING);
    glDisable(GL_ALPHA);
    glDisable(GL_BLEND);
}

GLvoid DrawBillboards()
{
// Draw depth sorted billboards
    VECTOR FirePosition(3.0, -2.0, -8.0);

    VECTOR VectorToCone;
    VectorToCone.x = FirePosition.x - camera[currentCamera].Position.x;
    VectorToCone.y = FirePosition.y - camera[currentCamera].Position.y;
    VectorToCone.z = FirePosition.z - camera[currentCamera].Position.z;
    GLfloat FireDistance = VectorToCone.GetMagnitude();

    VECTOR VectorToLight;
    VectorToLight.x = light[currentLight].Position.x - camera[currentCamera].Position.x;
    VectorToLight.y = light[currentLight].Position.y - camera[currentCamera].Position.y;
    VectorToLight.z = light[currentLight].Position.z - camera[currentCamera].Position.z;
    GLfloat LightDistance = VectorToLight.GetMagnitude();

    if(LightDistance < FireDistance)
    {
        DrawFire();
        DrawHalo();
    }
    else
    {
        DrawHalo();
        DrawFire();
    }
}
extern BOOL g_bDropPoints;
GLvoid DrawGLText()
{
    glBlendFunc(GL_ONE,  GL_ONE_MINUS_SRC_ALPHA) ;
    glDisable(GL_LIGHTING);
    glColor3f(0.0, 1.0, 0.0);
    glEnable(GL_BLEND);
    glDisable(GL_DEPTH_TEST);
    glPushMatrix();
    glLoadIdentity();
    glFontBegin(&myFont);
    char text[256];

    glFontTextOut("Spline_Ed", -37, 27, -70);

    sprintf_s(text, "FPS = %d", fps);
    glFontTextOut(text, -52, 34, -100);

	if(CAM_AIRPLANE==cameraMode  )
	{
		if(TRUE == g_bDropPoints)
			glFontTextOut("Dropping Points", -0,0, -70);
		else
			glFontTextOut("Dropping Off", -0, 0, -70);
	}

    glFontEnd();
    glPopMatrix();
    glEnable(GL_DEPTH_TEST);
    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);
}

GLvoid DrawGrid()
{
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_LIGHTING);
    glPushMatrix();
    glTranslatef(0,-2.0,0);
    GLfloat Line = -g_fGridSize/2;//10;
	GLfloat halfsize = (-Line)+.01;
    float Grid;
    glBegin(GL_LINES);
    for(Grid = 0; Grid <= g_fGridSize; Grid += g_fGridStep)
    {
        glColor3f(g_fGridColor[0],g_fGridColor[1],g_fGridColor[2]);
        glVertex3f(Line + Grid	, 0.01, -halfsize);
        glVertex3f(Line + Grid	, 0.01, halfsize);
        glVertex3f(-halfsize	, 0.01, Line + Grid);
        glVertex3f(halfsize		, 0.01, Line + Grid);
    }
    glEnd();
    glPopMatrix();
    glEnable(GL_TEXTURE_2D);
    glEnable(GL_LIGHTING);
}

GLvoid DrawCube()
{
    	GLfloat mat_ambient[] = { 0.8, 0.8, 0.8, 1.0 };
    	GLfloat mat_diffuse[] = { 0.8, 0.8, 0.8, 1.0 };
    	glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
    	glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);

    	glBindTexture(GL_TEXTURE_2D, texture[0].TexID);

        glPushMatrix();
	glBegin(GL_TRIANGLES);
		// Front Face
        	glNormal3fv(&polygon[0].Vertex[0].nx);
		glTexCoord2f(0.0f, 0.0f); glVertex3fv(&polygon[0].Vertex[0].x);
		glTexCoord2f(1.0f, 0.0f); glVertex3fv(&polygon[0].Vertex[1].x);
		glTexCoord2f(1.0f, 1.0f); glVertex3fv(&polygon[0].Vertex[2].x);

		glTexCoord2f(0.0f, 0.0f); glVertex3fv(&polygon[1].Vertex[0].x);
		glTexCoord2f(1.0f, 1.0f); glVertex3fv(&polygon[1].Vertex[1].x);
		glTexCoord2f(0.0f, 1.0f); glVertex3fv(&polygon[1].Vertex[2].x);
		// Back Face
        	glNormal3fv(&polygon[2].Vertex[0].nx);
		glTexCoord2f(0.0f, 0.0f); glVertex3fv(&polygon[2].Vertex[0].x);
		glTexCoord2f(1.0f, 0.0f); glVertex3fv(&polygon[2].Vertex[1].x);
		glTexCoord2f(1.0f, 1.0f); glVertex3fv(&polygon[2].Vertex[2].x);

		glTexCoord2f(0.0f, 0.0f); glVertex3fv(&polygon[3].Vertex[0].x);
		glTexCoord2f(1.0f, 1.0f); glVertex3fv(&polygon[3].Vertex[1].x);
		glTexCoord2f(0.0f, 1.0f); glVertex3fv(&polygon[3].Vertex[2].x);
		// Top Face
        	glNormal3fv(&polygon[4].Vertex[0].nx);
		glTexCoord2f(0.0f, 0.0f); glVertex3fv(&polygon[4].Vertex[0].x);
		glTexCoord2f(1.0f, 0.0f); glVertex3fv(&polygon[4].Vertex[1].x);
		glTexCoord2f(1.0f, 1.0f); glVertex3fv(&polygon[4].Vertex[2].x);

		glTexCoord2f(0.0f, 0.0f); glVertex3fv(&polygon[5].Vertex[0].x);
		glTexCoord2f(1.0f, 1.0f); glVertex3fv(&polygon[5].Vertex[1].x);
		glTexCoord2f(0.0f, 1.0f); glVertex3fv(&polygon[5].Vertex[2].x);
		// Bottom Face
        	glNormal3fv(&polygon[6].Vertex[0].nx);
		glTexCoord2f(0.0f, 0.0f); glVertex3fv(&polygon[6].Vertex[0].x);
		glTexCoord2f(1.0f, 0.0f); glVertex3fv(&polygon[6].Vertex[1].x);
		glTexCoord2f(1.0f, 1.0f); glVertex3fv(&polygon[6].Vertex[2].x);

		glTexCoord2f(0.0f, 0.0f); glVertex3fv(&polygon[7].Vertex[0].x);
		glTexCoord2f(1.0f, 1.0f); glVertex3fv(&polygon[7].Vertex[1].x);
		glTexCoord2f(0.0f, 1.0f); glVertex3fv(&polygon[7].Vertex[2].x);
		// Right face
        	glNormal3fv(&polygon[8].Vertex[0].nx);
		glTexCoord2f(0.0f, 0.0f); glVertex3fv(&polygon[8].Vertex[0].x);
		glTexCoord2f(1.0f, 0.0f); glVertex3fv(&polygon[8].Vertex[1].x);
		glTexCoord2f(1.0f, 1.0f); glVertex3fv(&polygon[8].Vertex[2].x);

		glTexCoord2f(0.0f, 0.0f); glVertex3fv(&polygon[9].Vertex[0].x);
		glTexCoord2f(1.0f, 1.0f); glVertex3fv(&polygon[9].Vertex[1].x);
		glTexCoord2f(0.0f, 1.0f); glVertex3fv(&polygon[9].Vertex[2].x);
		// Left Face
        	glNormal3fv(&polygon[10].Vertex[0].nx);
		glTexCoord2f(0.0f, 0.0f); glVertex3fv(&polygon[10].Vertex[0].x);
		glTexCoord2f(1.0f, 0.0f); glVertex3fv(&polygon[10].Vertex[1].x);
		glTexCoord2f(1.0f, 1.0f); glVertex3fv(&polygon[10].Vertex[2].x);

		glTexCoord2f(0.0f, 0.0f); glVertex3fv(&polygon[11].Vertex[0].x);
		glTexCoord2f(1.0f, 1.0f); glVertex3fv(&polygon[11].Vertex[1].x);
		glTexCoord2f(0.0f, 1.0f); glVertex3fv(&polygon[11].Vertex[2].x);
	glEnd();
    	glPopMatrix();
}

GLvoid DrawGreenSphere()
{
    GLfloat mat_ambient[] = { 0.2, 1.0, 0.1, 1.0 };
    GLfloat mat_diffuse[] = { 0.2, 1.0, 0.1, 1.0 };
    glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
    glDisable(GL_TEXTURE_2D);
    glPushMatrix();
    glTranslatef(-2.0, -2.0, -8.0);
    GLUquadricObj * sphere = gluNewQuadric();
    gluQuadricOrientation(sphere, GLU_OUTSIDE);
    gluSphere(sphere,0.3,20.0,20.0);
    glPopMatrix();
    glEnable(GL_TEXTURE_2D);
}

GLvoid DrawSphere()
{
    GLfloat mat_ambient[] = { 0.8, 0.5, 0.1, 1.0 };
    GLfloat mat_diffuse[] = { 0.8, 0.5, 0.1, 1.0 };
    glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);

    glDisable(GL_TEXTURE_2D);
    glPushMatrix();
    glTranslatef(-3.0f,-1.0f,-8.0f);
    GLUquadricObj * sphere = gluNewQuadric();
    gluQuadricOrientation(sphere, GLU_OUTSIDE);
    gluSphere(sphere,1.0,50.0,50.0);
    glPopMatrix();
    glEnable(GL_TEXTURE_2D);
}

GLvoid DrawCone()
{
    GLfloat mat_ambient[] = { 0.1, 0.5, 1.0, 1.0 };
    GLfloat mat_diffuse[] = { 0.1, 0.5, 1.0, 1.0 };
    glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);

    glDisable(GL_TEXTURE_2D);
    glDisable(GL_CULL_FACE);
    glPushMatrix();
    glTranslatef(3.0f,-2.0f,-8.0f);
    glRotatef(-90,1,0,0);
    GLUquadricObj * cylinder = gluNewQuadric();
    gluQuadricOrientation(cylinder, GLU_OUTSIDE);
    gluCylinder(cylinder,1.0,0.0,2.0,20,20);
    glPopMatrix();
    glEnable(GL_CULL_FACE);
    glEnable(GL_TEXTURE_2D);
}


