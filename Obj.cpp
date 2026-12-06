//***********************************************************************//
//																		 //
//		- "Talk to me like I'm a 3 year old!" Programming Lessons -		 //
//                                                                       //
//		$Author:		DigiBen		digiben@gametutorials.com			 //
//																		 //
//		$Program:		Obj Loader										 //
//																		 //
//		$Description:	Demonstrates how to load a .Obj file format		 //
//																		 //
//		$Date:			10/11/01										 //
//																		 //
//***********************************************************************//

//#include "main.h"
#include <share.h>	//_fsopen sharing modes
//#include "mmgr.h"
#include <string.h>
#include <stdio.h>
#include "herrors.h"
#include "common3d.h"
#include "splcvector.h"
#include "Obj.h"


///////////////////////////////// IMPORT OBJ \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*
/////
/////	This function loads a .obj file into a specified model by a .obj file name
/////
///////////////////////////////// IMPORT OBJ \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*

bool CLoadObj::ImportObj(t3DModel *pModel, const char *strFileName)
{

	// Make sure we have a valid model and file name
	if(!pModel || !strFileName) return false;

	// Here we open the desired file for read only and return the file pointer
	m_FilePointer = _fsopen(strFileName, "r", _SH_DENYNO);

	// Check to make sure we have a valid file pointer
	if(!m_FilePointer) {
		return false;
	}
	// Now that we have a valid file and it's open, let's read in the info!
	ReadObjFile(pModel);
	// Now that we have the file read in, let's compute the vertex normals for lighting
	ComputeNormals(pModel);
	// Close the .obj file that we opened
	fclose(m_FilePointer);
	// Return a success!
	return true;
}
///////////////////////////////// READ EXTENSIONS FILE \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*
/////
/////	This function checks for custom extensions in lines to be skip 
/////
///////////////////////////////// READ EXTENSIONS FILE \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*

void CLoadObj::ReadProprietaryExtension(t3DModel* pModel,char* sLine)
{
static int bFoundPE = 0;
static GLfloat fColorPE[4]={1.0,1.0,1.0,1.0};//an extra float for future ?
char* ptr,*toks;
char* context = NULL;
int cnt = 0;
	//Check the throw away line for out extension string
//NOTE: MTEXTURE should always appear after MCOLOR (so that the texture name doesn't have to be stored)
//NOTE: 1 space exactly between extension name and data
//NOTE: extensions should go Before the definition of the faces in the object
//NOTE: no checks are done to make sure the texture file exists
//MCOLOR 1.0000 .32432 1.00023	
//MTEXTURE C:\DATA\FACE.BMP
//...face info next
	if(0==_strnicmp("MTEXTURE",sLine,8))
	{
		ptr = strchr(sLine,' ');
		if(NULL == ptr)return;
		ptr++;//skip space
		bFoundPE++;
		if(2 == bFoundPE)
		{
		AddMaterial(pModel,"namepe",ptr,(int)(fColorPE[0]*255),(int)(fColorPE[1]*255),(int)(fColorPE[2]*255));
		m_bHasMatlib = true;
		bFoundPE = 0;	
		}
	}
	else if(0 == _strnicmp("MCOLOR",sLine,6))
	{
		ptr = strchr(sLine,' ');
		if(NULL == ptr)return;
		ptr++;//skip space
		//strtok_s keeps its position in 'context', so nesting is safe
		toks = strtok_s(ptr," ",&context);
		while(NULL!= toks && cnt < 4)
		{
			fColorPE[cnt] = (GLfloat)atof(toks);
			toks = strtok_s(NULL," ",&context);
			cnt++;
		}
		bFoundPE++;
	}
	//
}
///////////////////////////////// READ MTL FILE \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*
/////
/////	This function is the main loop for .mtl files (proprietary?)
/////
///////////////////////////////// READ MTL FILE \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*
extern const char* GetGoodPath(const char* sname);//from splgeneral.cpp
void CLoadObj::ReadMTLLIB(t3DModel *pModel)
{
char strLine[255];
char ch;
FILE *fp;
GLfloat dColor[3];

		dColor[0] = dColor[1] = dColor[2] = 1.0f;

		 ungetc('m',m_FilePointer);
		fgets(strLine, 254, m_FilePointer);
		if(0==_strnicmp("mtllib",strLine,6))
		{
			//Ahh ha , we found a material library
			char* pFN = strchr(strLine,' ');
			if(NULL == pFN)return;
			pFN++;	//skip the blank
			//skip new lines
			char* pNew = strrchr(pFN,'\n');
			while(NULL!=pNew)
			{
				*pNew = '\0';
				pNew = strrchr(pFN,'\n');
			}
			//Check if we can open this file
			const char *pFNMTL = GetGoodPath(pFN);//from splgeneral.cpp
			if(NULL == pFNMTL)return;

			if((fp = _fsopen(pFNMTL, "rt", _SH_DENYNO)) == NULL)return;
			//Ahh we found the file
			//look for diffused color and diffused bitmap
			while(!feof(fp)){

				ch = fgetc(fp);
				while(isspace((unsigned char)ch))ch = fgetc(fp);//eat whitespace

				switch(ch){
				case 'K':	//get the diffsed color if possible
				case 'k':
					ch = fgetc(fp);
					if('d'==ch)
					{
						ch = fgetc(fp);//skip space
						if(ch == ' ' || isspace((unsigned char)ch))
						{
							fscanf_s(fp,"%f %f %f",&dColor[0],&dColor[1],&dColor[2]);
						}
					}
				
						fgets(strLine,100,fp);//get rest of line
					break;
				case 'm':
				case 'M':
					if('M'==ch)
						ungetc('M',fp);
					else
						ungetc('m',fp);

					fgets(strLine,254,fp);
					if(0 == _strnicmp("map_Kd",strLine,6))
					{
						char* ptrTexStr = strchr(strLine,' ');
						if(NULL == ptrTexStr)break;
						ptrTexStr++;	//read pass space
						char* pNew = strrchr(ptrTexStr,'\n');
						while(pNew!=NULL)
						{
							*pNew = '\0';
							pNew = strrchr(ptrTexStr,'\n');
						}
						//Ahh HA!! we have a file name
						const char* ptrTexFileName = GetGoodPath(ptrTexStr);
						if(NULL!= ptrTexFileName)
						{
							//We've found the file tooo!!!
							AddMaterial(pModel,"namemtl",ptrTexFileName,(int)(dColor[0]*255),(int)(dColor[1]*255),(int)(dColor[2]*255));
							m_bHasMatlib = true;
							//Since the object of pmodel most likely has not been created yet
							//we cannot call SetObjectMaterial().This will be done
							//in FillInObjectInfo().
						}
					}
					break;
				default:
					fgets(strLine,100,fp);
					break;
				}//end switch

			}//while !EOF
			fclose(fp);
		}//end string is matlib
		else
					ReadProprietaryExtension(pModel,strLine);
}
///////////////////////////////// READ OBJ FILE \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*
/////
/////	This function is the main loop for reading in the .obj file
/////
///////////////////////////////// READ OBJ FILE \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*

void CLoadObj::ReadObjFile(t3DModel *pModel)
{
	char strLine[255]		= {0};
	char ch					= 0;

   m_bJustReadAFace = false;
   
	while(!feof(m_FilePointer))
	{
		float x = 0.0f, y = 0.0f, z = 0.0f;

		// Get the beginning character of the current line in the .obj file
		ch = fgetc(m_FilePointer);

		switch(ch)
		{
		case 'v':						// Check if we just read in a 'v' (Could be a vertice/normal/textureCoord)
			
			// If we just read in a face line, then we have gone to another object,
			// so we need to save the last object's data before moving onto the next one.
			if(m_bJustReadAFace) {
				// Save the last object's info into our model structure
				FillInObjectInfo(pModel);
			}

			// Decipher this line to see if it's a vertex ("v"), normal ("vn"), or UV coordinate ("vt")
			ReadVertexInfo();
			break;

		case 'f':						// Check if we just read in a face header ('f')
			
			// If we get here we then we need to read in the face information.
			// The face line holds the vertex indices into our vertex array, or if
			// the object has texture coordinates then it holds those too.
			ReadFaceInfo();
			break;
      case '\n'://Does the line begin with a newline (2 in a row)
      	//Read one pass the newline
         //NOTE: Without this check, fgets would read to the next newline,
         //effectively skipping a valid line.
      break;
	  case 'm':
	  case 'M':
		ReadMTLLIB(pModel);
		  break;
		default:

			// If we get here then we don't care about the line being read, so read past it.
			fgets(strLine, 254, m_FilePointer);
			break;
		}
	}
	// Now that we are done reading in the file, we have need to save the last object read.
	FillInObjectInfo(pModel);
}


///////////////////////////////// READ VERTEX INFO \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*
/////
/////	This function reads in the vertex information ("v" vertex : "vt" UVCoord)
/////
///////////////////////////////// READ VERTEX INFO \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*
//SAK: v,tex,norm
#include <ctype.h>
void CLoadObj::ReadVertexInfo()
{
	CVector3 vNewVertex		= {0};
	CVector2 vNewTexCoord	= {0};
	char strLine[255]		= {0};
	char ch = 0;

	// Read the next character in the file to see if it's a vertice/normal/UVCoord
	ch = fgetc(m_FilePointer);

	if(ch == ' ' || isspace((unsigned char)ch))				// If we get a space it must have been a vertex ("v")
	{
		// Here we read in a vertice.  The format is "v x y z"
		fscanf_s(m_FilePointer, "%f %f %f", &vNewVertex.x, &vNewVertex.y, &vNewVertex.z);

		// Read the rest of the line so the file pointer returns to the next line.
		fgets(strLine, 100, m_FilePointer);
  
		// Add a new vertice to our list
		m_pVertices.push_back(vNewVertex);
	}
	else if(ch == 't')			// If we get a 't' then it must be a texture coordinate ("vt")
	{
		// Here we read in a texture coordinate.  The format is "vt u v"
		fscanf_s(m_FilePointer, "%f %f", &vNewTexCoord.x, &vNewTexCoord.y);

		// Read the rest of the line so the file pointer returns to the next line.
		fgets(strLine, 100, m_FilePointer);

		// Add a new texture coordinate to our list
		m_pTextureCoords.push_back(vNewTexCoord);

		// Set the flag that tells us this object has texture coordinates.
		// Now we know that the face information will list the vertice AND UV index.
		// For example, ("f 1 3 2" verses "f 1/1 2/2 3/3")
		m_bObjectHasUV = true;
	}
	else						// Otherwise it's probably a normal so we don't care ("vn")
	{
		// We calculate our own normals at the end so we read past them.
		fgets(strLine, 100, m_FilePointer);
      m_bObjectHasNormals = true;
	}
}


///////////////////////////////// READ FACE INFO \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*
/////
/////	This function reads in the face information ("f")
/////
///////////////////////////////// READ FACE INFO \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*

void CLoadObj::ReadFaceInfo()
{
	tFace newFace			= {0};
	char strLine[255]		= {0};
   int normals[3];
	// This function reads in the face information of the object.
	// A face is a polygon (a triangle in this case) that has information about it.
	// It has the 3D points that make up the polygon and may also have texture coordinates.
	// When reading in an .obj, objects don't have to have UV texture coordinates so we
	// need to read in the face information differently in that case.  If the object does have
	// UV coordinates, then the format will look like this:
	// "f vertexIndex1/coordIndex1 vertexIndex2/coordIndex2 vertexIndex3/coordIndex3"
	// otherwise the format will look like this:"f vertexIndex1 vertexIndex2 vertexIndex3"
	// The index values index into our vertice and texture coordinate arrays.  More explained in RenderScene().
	// *Note* Make sure if you cut this code out for your own use you minus 1 from the indices.
	// This is because arrays are zero based and the .obj indices start at 1.  Look at FillInObjectInfo().
 
	// Check if this object has texture coordinates before reading in the values
   if(m_bObjectHasNormals && m_bObjectHasUV)
   {
		// Here we read in the object's vertex , texture coordinate indices, and normals coordinates.
		// Here is the format: "f vertexIndex1/coordIndex1/normIndex1 vertexIndex2/coordIndex2/normIndex2 vertexIndex3/coordIndex3/normIndex3"
		fscanf_s(m_FilePointer, "%d/%d/%d %d/%d/%d %d/%d/%d", &newFace.vertIndex[0], &newFace.coordIndex[0],&normals[0],
												   &newFace.vertIndex[1], &newFace.coordIndex[1],&normals[1],
												   &newFace.vertIndex[2], &newFace.coordIndex[2],&normals[2]);
   }
   else
	if(m_bObjectHasUV )
	{
		// Here we read in the object's vertex and texture coordinate indices.
		// Here is the format: "f vertexIndex1/coordIndex1 vertexIndex2/coordIndex2 vertexIndex3/coordIndex3"
		fscanf_s(m_FilePointer, "%d/%d %d/%d %d/%d", &newFace.vertIndex[0], &newFace.coordIndex[0],
												   &newFace.vertIndex[1], &newFace.coordIndex[1],
												   &newFace.vertIndex[2], &newFace.coordIndex[2]);
	}
	else										// The object does NOT have texture coordinates
	{
		// Here we read in just the object's vertex indices.
		// Here is the format: "f vertexIndex1 vertexIndex2 vertexIndex3"
		fscanf_s(m_FilePointer, "%d %d %d", &newFace.vertIndex[0],
										  &newFace.vertIndex[1],
										  &newFace.vertIndex[2]);				
	}

	// Read the rest of the line so the file pointer returns to the next line.
	fgets(strLine, 100, m_FilePointer);
		
	// Add the new face to our face list
	m_pFaces.push_back(newFace);

	// We set this flag to TRUE so we know that we just read in some face information.
	// Since face information is the last thing we read in for an object we will check
	// this flag when we read in a vertice.  If it's true, then we just finished reading
	// in an object and we need to save off the information before going to the next object.
	// Since there is no standard header for objects in a .obj file we do it this way.
	m_bJustReadAFace = true;
}


///////////////////////////////// FILL IN OBJECT INFO \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*
/////
/////	This function is called after an object is read in to fill in the model structure
/////
///////////////////////////////// FILL IN OBJECT INFO \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*

void CLoadObj::FillInObjectInfo(t3DModel *pModel)
{
	int textureOffset = 0, vertexOffset = 0;
	int i = 0;
  	// If we get here then we just finished reading in an object
	// and need to increase the object count.
	pModel->numOfObjects++;
 	// Add a new object to the list of objects in our model
	pModel->pObject.emplace_back();

 	// Get a pointer to the current object so our code is easier to read
	t3DObject *pObject = &(pModel->pObject[pModel->numOfObjects - 1]);

int curObjectInd = (int)pModel->pObject.size()-1;
int curMatInd = (int)pModel->pMaterials.size()-1;

	// Now that we have our list's full of information, we can get the size
	// of these lists by calling size() from our vectors.  That is one of the
	// wonderful things that the Standard Template Library offers us.  Now you
	// never need to write a link list or constantly call malloc()/new.

	// Here we get the number of faces, vertices and texture coordinates
	pObject->numOfFaces   = (int)m_pFaces.size();
	pObject->numOfVerts   = (int)m_pVertices.size();
	pObject->numTexVertex = (int)m_pTextureCoords.size();

  	// If we read in any faces for this object (required)
	if(pObject->numOfFaces) {

		// Allocate enough memory to store all the faces in our object
		pObject->pFaces.reset(new tFace [pObject->numOfFaces]);
	}

	// If we read in any vertices for this object (required)
	if(pObject->numOfVerts) {

		// Allocate enough memory to store all the vertices in our object
		pObject->pVerts.reset(new CVector3 [pObject->numOfVerts]);
	}

	// If we read in any texture coordinates for this object (optional)
	if(pObject->numTexVertex) {
		pObject->pTexVerts.reset(new CVector2 [pObject->numTexVertex]);
		pObject->bHasTexture = true;
	}

	// Go through all of the faces in the object
	for(i = 0; i < pObject->numOfFaces; i++)
	{
		// Copy the current face from the temporary list to our Model list
		pObject->pFaces[i] = m_pFaces[i];
		// Because of the problem with .obj files not being very object friendly,
		// if a new object is found in the file, the face and texture indices start
		// from the last index that was used in the last object.  That means that if
		// the last one was 8, it would then go to 9 for the next object.  We need to
		// bring that back down to 1, so we just create an offset that we subtract from
		// the vertex and UV indices.

		// Check if this is the first face of the object
		if(i == 0) 
		{
			// If the first index is NOT 1, then we must be past the first object
			if(pObject->pFaces[0].vertIndex[0] != 1) {

				// To create the offset we take the current starting point and then minus 1.
				// Lets say the last object ended at 8.  Well we would then have 9 here.
				// We want to then subtract 8 from the 9 to get back to 1.
				vertexOffset = pObject->pFaces[0].vertIndex[0] - 1;

				// The same goes for texture coordinates, if we have them do the same
				if(pObject->numTexVertex > 0) {

					// Take the current index and minus 1 from it
					textureOffset = pObject->pFaces[0].coordIndex[0] - 1;
				}
			}					
		}
  		// Because the face indices start at 1, we need to minus 1 from them due
		// to arrays being zero based.  This is VERY important!
		for(int j = 0; j < 3; j++)
		{
			// For each index, minus 1 to conform with zero based arrays.
			// We also need to add the vertex and texture offsets to subtract
			// the total amount necessary for this to work.  The first object
			// will have a offset of 0 for both since it starts at 1.
			pObject->pFaces[i].vertIndex[j]  -= 1 + vertexOffset;
			pObject->pFaces[i].coordIndex[j] -= 1 + textureOffset;
		}
	}
	// Go through all the vertices in the object
	for(i = 0; i < pObject->numOfVerts; i++)
	{
		// Copy the current vertice from the temporary list to our Model list
		pObject->pVerts[i] = m_pVertices[i];//*whereTEX;//
	}

	// Go through all of the texture coordinates in the object (if any)
	for(i = 0; i < pObject->numTexVertex; i++)
	{
		// Copy the current UV coordinate from the temporary list to our Model list
		pObject->pTexVerts[i] = m_pTextureCoords[i];//*whereTEX;//
	}

	// Since .OBJ files don't have materials, we set the material ID to -1.
	// We need to manually give it a material using AddMaterial().
	pObject->materialID = -1;
	//[SAK] now we do
	if(true == m_bHasMatlib){
		SetObjectMaterial(pModel,curObjectInd,curMatInd);
		pObject->bHasTexture = true;
	}
	// Now that we have all the information from out list's, we need to clear them
	// so we can be ready for the next object that we read in.
	m_pVertices.clear();
  
	m_pFaces.clear();
  
	m_pTextureCoords.clear();
	// Reset these booleans to be prepared for the next object
	m_bObjectHasUV   = false;
	m_bJustReadAFace = false;
	m_bHasMatlib = false;
   
}


///////////////////////////////// SET OBJECT MATERIAL \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*
/////
/////	This function assigns a material to a specific object in our array of objects
/////
///////////////////////////////// SET OBJECT MATERIAL \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*

void CLoadObj::SetObjectMaterial(t3DModel *pModel, int whichObject, int materialID)
{
	// Make sure we have a valid model or else quit the function
	if(!pModel) return;

	// Make sure we don't index over the array of objects
	if(whichObject >= pModel->numOfObjects) return;

	// Here we set the material ID assigned to this object

	pModel->pObject[whichObject].materialID = materialID;

}


///////////////////////////////// ADD MATERIAL \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*
/////
/////	This function adds a material to our model manually since .obj has no such info
/////
///////////////////////////////// ADD MATERIAL \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*

void CLoadObj::AddMaterial(t3DModel *pModel, const char *strName, const char *strFile,
									int r,			  int g,		 int b)
{
	tMaterialInfo newMaterial = {0};

	// Set the RGB value for this material [0 - RED		1 - GREEN	2 - BLUE]
	newMaterial.color[0] = (BYTE)r; newMaterial.color[1] = (BYTE)g; newMaterial.color[2] = (BYTE)b;

	// If we have a file name passed in, let's copy it to our material structure
	if(strFile) {
		strncpy_s(newMaterial.strFile, strFile, _TRUNCATE);
	}

	// If we have a material name passed in, let's copy it to our material structure
	if(strName) {
		strncpy_s(newMaterial.strName, strName, _TRUNCATE);
	}

	// Now we add this material to model's list.  Once again we use the incredibly
	// helpfull STL vector functions for allocating dynamic memory.
	pModel->pMaterials.push_back(newMaterial);

	// Increase the material count
	pModel->numOfMaterials++;
}

///////////////////////////////// COMPUTER NORMALS \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*
/////
/////	This function computes the normals and vertex normals of the objects
/////
///////////////////////////////// COMPUTER NORMALS \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*

void CLoadObj::ComputeNormals(t3DModel *pModel)
{
	CVector3 vVector1, vVector2, vNormal, vPoly[3];

	// If there are no objects, we can skip this part
	if(pModel->numOfObjects <= 0)
		return;

	// What are vertex normals?  And how are they different from other normals?
	// Well, if you find the normal to a triangle, you are finding a "Face Normal".
	// If you give OpenGL a face normal for lighting, it will make your object look
	// really flat and not very round.  If we find the normal for each vertex, it makes
	// the smooth lighting look.  This also covers up blocky looking objects and they appear
	// to have more polygons than they do.    Basically, what you do is first
	// calculate the face normals, then you take the average of all the normals around each
	// vertex.  It's just averaging.  That way you get a better approximation for that vertex.

	// Go through each of the objects to calculate their normals
	int i; //{SAK] here because of scoping issues
	for(int index = 0; index < pModel->numOfObjects; index++)
	{
		// Get the current object
		t3DObject *pObject = &(pModel->pObject[index]);//&(*whereTEX);//
 		// Here we allocate all the memory we need to calculate the normals
		CVector3 *pNormals		= new CVector3 [pObject->numOfFaces];
		CVector3 *pTempNormals	= new CVector3 [pObject->numOfFaces];
		pObject->pNormals.reset(new CVector3 [pObject->numOfVerts]);

		// Go though all of the faces of this object
		for(i=0; i < pObject->numOfFaces; i++)		{
 			// To cut down LARGE code, we extract the 3 points of this face
			vPoly[0] = pObject->pVerts[pObject->pFaces[i].vertIndex[0]];
     
			vPoly[1] = pObject->pVerts[pObject->pFaces[i].vertIndex[1]];
        
			vPoly[2] = pObject->pVerts[pObject->pFaces[i].vertIndex[2]];
        
			// Now let's calculate the face normals (Get 2 vectors and find the cross product of those 2)

			vVector1 = Vector(vPoly[0], vPoly[2]);		// Get the vector of the polygon (we just need 2 sides for the normal)
      
			vVector2 = Vector(vPoly[2], vPoly[1]);		// Get a second vector of the polygon
       
			vNormal  = Cross(vVector1, vVector2);		// Return the cross product of the 2 vectors (normalize vector, but not a unit vector)
       
			pTempNormals[i] = vNormal;					// Save the un-normalized normal for the vertex normals
         
			vNormal  = Normalize(vNormal);				// Normalize the cross product to give us the polygons normal
		
			pNormals[i] = vNormal;						// Assign the normal to the list of normals
		}

		//////////////// Now Get The Vertex Normals /////////////////

		CVector3 vSum = {0.0, 0.0, 0.0};
		CVector3 vZero = vSum;
		int shared=0;

		for (i = 0; i < pObject->numOfVerts; i++)			// Go through all of the vertices
		{
			for (int j = 0; j < pObject->numOfFaces; j++)	// Go through all of the triangles
			{												// Check if the vertex is shared by another face
				if (pObject->pFaces[j].vertIndex[0] == i || 
					pObject->pFaces[j].vertIndex[1] == i || 
					pObject->pFaces[j].vertIndex[2] == i)
				{
					vSum = AddVector(vSum, pTempNormals[j]);// Add the un-normalized normal of the shared face
					shared++;								// Increase the number of shared triangles
				}
			}      
			
			// Get the normal by dividing the sum by the shared.  We negate the shared so it has the normals pointing out.
			pObject->pNormals[i] = DivideVectorByScaler(vSum, float(-shared));

			// Normalize the normal for the final vertex normal
			pObject->pNormals[i] = Normalize(pObject->pNormals[i]);	

			vSum = vZero;									// Reset the sum
			shared = 0;										// Reset the shared
		}
	
		// Free our memory and start over on the next object
		delete [] pTempNormals;
		delete [] pNormals;
	}
}


/////////////////////////////////////////////////////////////////////////////////
//
// * QUICK NOTES * 
//
// This tutorial shows how to load an .obj file.  These files are ASCII text files
// that contain very few information about the models, but are great for importing/exporting
// into almost every 3D software package as well as being easy to read in.
// 
// I hope this code isn't too intimidating if you are looking at a model loader for
// the first time.  I would recommend this tutorial before our .3DS tutorial because
// it's easier to read in text files instead of binary files.
// 
// Let me mention that the math functions above are not so important and don't
// need to be in this file.  I wanted to show how to calculate vertex normals so your
// models would have some excellent lighting.  You most likely have functions already
// that do the basics so I encourage you to just use those.  This will cut down the code
// significantly.
// 
// * What's An STL (Standard Template Library) Vector? *
// Let me quickly explain the STL vector for those of you who are not familiar with them.
// To use a vector you must include <vector> and use the std namespace: using namespace std;
// A vector is an array based link list.  It allows you to dynamically add and remove nodes.
// This is a template class so it can be a list of ANY type.  To create a vector of type
// "int" you would say:  vector<int> myIntList;
// Now you can add a integer to the dynamic array by saying: myIntList.push_back(10);
// or you can say:  myIntList.push_back(num);.  The more you push back, the larger
// your array gets.  You can index the vector like an array.  myIntList[0] = 0;
// To get rid of a node you use the pop_back() function.  To clear the vector use clear().
// It frees itself so you don't need to worry about it, except if you have data
// structures that need information freed from inside them, like our objects.
//
// Let me go over the format of the .obj file:
// 
// First, no .obj file format is going to be the same.  When you import/export
// .obj files anywhere, each application has their own way of saving it.  Some
// save normals, some save extra comments, some save object names, etc...  That is
// why I calculate my own normals because rarely are they including as "vn" in the file.
// The only thing you can depend on is the headers:
//
// "v"  - This is a line that contains a vertex (x y z)
//
//		IE:			v	-1	-1	0
//
// After the 'v' it will list the X Y and Z information for that vertex.
//
// "vt" - This is a line that contains a UV texture coordinate (U V)
//
//		IE:			vt	.99998	.99936
//
// After the "vt" it will list the U and V information for a vertex.
// Note that this will ONLY appear in the file if the object has a UVW map.
// Just dragging a texture onto an object doesn't create a UVW map.
//
// "f"	- This is a line that contains the vertex indices into the vertex array.
//        If there are UV coordinates for that object, it also contains the UV indices.
//
//		IE (Just vertices):			f	1	2	3
//		
//		IE (Verts and UV Indices)	f	1/1 2/2	3/3
//
// After the f it will list the vertice indices, or the vertex / UV indices.
//
// Those are the only 3 you can count on 99% of the time.  The other one that
// isn't always there is "vn".  That is a vertex normal:  vn -1 0 0
// There are some other lines that are sometimes used by they can be generally ignored.
//
// Once again, I personally would not use this format for anything I do because it's
// huge in file size and doesn't contain much information about the model, but I would
// recommend that you start here, and then add your own information to the file and
// modify this tutorial to read it in.  Eventually jump on board with .3DS because it
// has key frame information and such for animation, where .obj does NOT.
//
// I will eventually add this to a 3D Loading Library along with the other formats.
// Let us know if this helps you out!
//
// 
// Ben Humphrey (DigiBen)
// Game Programmer
// DigiBen@GameTutorials.com
// Co-Web Host of www.GameTutorials.com
//
//
