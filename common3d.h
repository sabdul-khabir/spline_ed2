#ifndef _COMMON3D_H
#define _COMMON3D_H

//#include "sys_hdr.h"
//#pragma hdrstop


//#include <fstream>
//#include <vector.h>
#include <windows.h>
#include <math.h>
#include <string.h>
#include <gl\gl.h>										// Header File For The OpenGL32 Library
#include <gl\glu.h>										// Header File For The GLu32 Library
#include <memory>
#include <vector>

//#define SCREEN_WIDTH 800								// We want our screen width 800 pixels
//#define SCREEN_HEIGHT 600								// We want our screen height 600 pixels
//#define SCREEN_DEPTH 16									// We want 16 bits per pixel


//////////// *** NEW *** ////////// *** NEW *** ///////////// *** NEW *** ////////////////////

// We added a lot of structures for our model.  If you want to do animation
// you will need to add some more information.  We will save that for another tutorial.

//#define MAX_TEXTURES 100								// The maximum amount of textures to load


class CVector3
{
public:
	float x, y,z;
};

//#include "splcvector.h"
// This is our 2D point class.  This will be used to store the UV coordinates.
class CVector2
{
public:
	float x,y;
	
};

// This is our face structure.  This is is used for indexing into the vertex
// and texture coordinate arrays.  From this information we know which vertices
// from our vertex array go to which face, along with the correct texture coordinates.
struct tFace
{
	int vertIndex[3];			// indicies for the verts that make up this triangle
	int coordIndex[3];			// indicies for the tex coords to texture this face
};

// This holds the information for a material.  It may be a texture map of a color.
// Some of these are not used, but I left them because you will want to eventually
// read in the UV tile ratio and the UV tile offset for some models.
struct tMaterialInfo
{
	char  strName[255];			// The texture name
	char  strFile[255];			// The texture file name (If this is set it's a texture map)
	BYTE  color[3];				// The color of the object (R, G, B)
	int   texureId;				// the texture ID
	float uTile;				// u tiling of texture  (Currently not used)
	float vTile;				// v tiling of texture	(Currently not used)
	float uOffset;			    // u offset of texture	(Currently not used)
	float vOffset;				// v offset of texture	(Currently not used)
} ;

// This holds all the information for our model/scene.
// You should eventually turn into a robust class that
// has loading/drawing/querying functions like:
// LoadModel(...); DrawObject(...); DrawModel(...); DestroyModel(...);
struct t3DObject
{
	int  numOfVerts;			// The number of verts in the model
	int  numOfFaces;			// The number of faces in the model
	int  numTexVertex;			// The number of texture coordinates
	int  materialID;			// The texture ID to use, which is the index into our texture array
	bool bHasTexture;			// [sak] true if texture coordinates in the file //This is TRUE if there is a texture map for this object
	char strName[255];			// The name of the object
	// The arrays below are owned by the object and freed with it. Objects can be
	// moved (e.g. when the containing std::vector grows) but not copied.
	std::unique_ptr<CVector3[]>  pVerts;		// The object's vertices
	std::unique_ptr<CVector3[]>  pNormals;		// The object's normals
	std::unique_ptr<CVector2[]>  pTexVerts;		// The texture's UV coordinates
	std::unique_ptr<tFace[]> pFaces;			// The faces information of the object
   t3DObject(){
   	numOfVerts = numOfFaces = numTexVertex = 0;
      bHasTexture = false;
      strcpy_s(strName,"DefaultObjectName");
	  materialID = -1;
   }
};
#define T3D_MAX_TEXTURES 64	//max textures per model
// This holds our model information.  This should also turn into a robust class.
// We use STL's (Standard Template Library) vector class to ease our link list burdens. :)
struct t3DModel
{
	DWORD Id;							//[SAK] for linked list
	struct t3DModel* next;				//[SAK] for linked list
	//[SAK] Below counter are redundant but too much trouble to take out of the code
	int numOfObjects;					// The number of objects in the model
	int numOfMaterials;					// The number of materials for the model
	std::vector<tMaterialInfo> pMaterials;	// The list of material information (Textures and colors)
	std::vector<t3DObject> pObject;			// The object list for our model
	char strName[255];					// [SAK] Model file name
	CVector3 translate,rotate,scale;	// [SAK] Simple orientation
	bool bLit;							// [SAK] use GL_LIGHTING
	bool bWireFrame;					// [SAK] draw lines only
	GLuint Textures[T3D_MAX_TEXTURES];///OpenGL texture names
   t3DModel(){Id = 0;next = NULL;numOfObjects = numOfMaterials = 0;strName[0] = '\0';bLit = true;bWireFrame = false;memset(Textures,0,T3D_MAX_TEXTURES*sizeof(GLuint));}
   t3DModel(const t3DModel&) = delete;
   t3DModel& operator=(const t3DModel&) = delete;
   ~t3DModel()
   {
	   int i;
	   
	   for(i = 0;i < T3D_MAX_TEXTURES;i++)
	   {
		   if(GL_TRUE == glIsTexture(Textures[i]))
			   glDeleteTextures(1,&Textures[i]);
	   }
	   pObject.clear();//the destructors could take care of these, but do it explicitly anyways
	   pMaterials.clear();//
   }
};

//////////// *** NEW *** ////////// *** NEW *** ///////////// *** NEW *** ////////////////////
#endif