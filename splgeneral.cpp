#include <windows.h>
#include <gl\gl.h>
#include <gl\glu.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#pragma warning( disable : 4244 ) //conversion from 'double' to 'float', possible loss of data
#pragma warning( disable : 4305 ) //truncation from 'const double' to 'float'
#pragma warning( once : 4800 ) //'unsigned int' : forcing value to bool 'true' or 'false' (performance warning)
#pragma warning( disable : 4018 )//signed/unsigned mismatch

#include "spline_ed.h"
#include "bspline.h"
#include "3ds.h"
#include "obj.h"
#include "spldialogs.h"
#include "common3d.h"
#include "object.h"
#include "splgeneral.h"
#include "splOGL.h"

///FLAGS FOR LOADING AND CREATING TEXTURES
#define F_WRAP 1   	//Repeating or clamped texture mapping
#define F_ALPHA 2		//bitmap needs conversion to a RGBA format
#define F_MIP  4		//texture uses MIP mapping
#define F_ALREADY_ALPHA 8	//texture is already in RGBA format
#define F_LUMINANCE 16		//data is liminance data (1byte)
#define F_LUMINANCE_ALPHA 32	//above plus alpha data  (2bytes)
#define F_USE_UPPERLEFT 64 //use upper-left corner of texture as transparent color
#define F_DONOT_USE_GLTEXIMAGE2D 128 //force un-use of glTexImage2D()(HACK)

typedef struct _SPOFHEADER{
	union{
	char	sig[4];		//signature = 'S','P','O','\0'
	DWORD   sig_int;
	};
	BYTE	major;		//version	=VER_MAJOR
	BYTE	minor;		//version   =VER_MINOR
	unsigned short   numSplines; // = SplineList.GetNumObjs();
}SPOFILEHEADER;
const DWORD sig_int = 0x004F5053;//0x53504F00; //whoops, gotta love the little endian thing
static SPOFILEHEADER staticFHEADER;	//for use in this file only
#define VER_MINOR 1
#define VER_MAJOR 1
//TODO: THis stuff belongs in a seperate file
void CheckWIN32Errors(void)
{
	LPVOID lpMsgBuf;

 DWORD err = GetLastError();

	FormatMessage( 
		FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM,
		NULL,
		err,
		MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), // Default language
		(LPTSTR) &lpMsgBuf,
		0,
		NULL 
		);

// Display the string.
//MessageBox(g_hMainWindow, (const char*)lpMsgBuf, "GetLastError", MB_OK|MB_ICONINFORMATION );
TRACE("ERROR:%s CODE:%lu",(char*)lpMsgBuf,err);
// Free the buffer.
LocalFree( lpMsgBuf );
}
void CheckGLErrors(char *file,int line)
{
int en;

   en = glGetError();

   if(GL_NO_ERROR != en){
   
   TRACE("CheckGLErrors()--FILE:%s LINE:%i",file,line);

   switch(en){
   case GL_NO_ERROR:
   TRACE("GL_NO_ERROR");
   break;
   case GL_INVALID_ENUM:
   TRACE("GL_INVALID_ENUM");
   break;
   case GL_INVALID_VALUE:
   TRACE("GL_INVALID_VALUE");
   break;
   case GL_INVALID_OPERATION:
   TRACE("GL_INVALID_OPERATION");
   break;
   case GL_STACK_OVERFLOW:
   TRACE("GL_STACK_OVERFLOW");
   break;
   case GL_STACK_UNDERFLOW:
   TRACE("GL_STACK_UNDERFLOW");
   break;
   case GL_OUT_OF_MEMORY:
   TRACE("GL_OUT_OF_MEMORY");
   break;
   default:
   break;
   }

   }
}
//sprinkle some of these calle around

void CheckGLErrors(void)
{
int en;

   en = glGetError();

   if(GL_NO_ERROR != en){
  TRACE("-----------------OPENGL ERROR OCCURED------------");
   switch(en){
   case GL_NO_ERROR:
   TRACE("GL_NO_ERROR");
   break;
   case GL_INVALID_ENUM:
   TRACE("GL_INVALID_ENUM");
   break;
   case GL_INVALID_VALUE:
   TRACE("GL_INVALID_VALUE");
   break;
   case GL_INVALID_OPERATION:
   TRACE("GL_INVALID_OPERATION");
   break;
   case GL_STACK_OVERFLOW:
   TRACE("GL_STACK_OVERFLOW");
   break;
   case GL_STACK_UNDERFLOW:
   TRACE("GL_STACK_UNDERFLOW");
   break;
   case GL_OUT_OF_MEMORY:
   TRACE("GL_OUT_OF_MEMORY");
   break;
   default:
   break;
   }

   }
}
//[SAK] TODO: Shouldn't these go in bspline.cpp
bool SPLINE::OpenSpline(FILE* fp,DWORD dwSize)
{
int nOut,nCntrl;

fread(&Id,sizeof(DWORD),1,fp);
fread(&Degree,sizeof(int),1,fp);
fread(&NumPoints,sizeof(int),1,fp);
fread(&StartTime,sizeof(GLfloat),1,fp);
fread(&EndTime,sizeof(GLfloat),1,fp);
fread(&Speed,sizeof(GLfloat),1,fp);
fread(&Active,sizeof(bool),1,fp);
fread(&Repeat,sizeof(bool),1,fp);
fread(&Red,sizeof(GLfloat),1,fp);
fread(&Green,sizeof(GLfloat),1,fp);
fread(&Blue,sizeof(GLfloat),1,fp);
fread(&iDrawType,sizeof(int),1,fp);

	Control.clear();
	Output.clear();
	fread(&nCntrl,sizeof(int),1,fp);
	fread(&nOut,sizeof(int),1,fp);

int i;
VECTOR in;

	for(i = 0;i < nCntrl;i++)
	{
		fread(&in,sizeof(VECTOR),1,fp);
		Control.push_back(in);
	}
	for(i = 0;i < nOut;i++)
	{
		fread(&in,sizeof(VECTOR),1,fp);
		Output.push_back(in);
	}
	return false;
}
bool SPLINE::SaveSpline(FILE* fp)
{
int num;
//[SAK] I am not sure writing the class to a file is safe.
// So I just writing each field individually.
fwrite(&Id,sizeof(DWORD),1,fp);
fwrite(&Degree,sizeof(int),1,fp);
fwrite(&NumPoints,sizeof(int),1,fp);
fwrite(&StartTime,sizeof(GLfloat),1,fp);
fwrite(&EndTime,sizeof(GLfloat),1,fp);
fwrite(&Speed,sizeof(GLfloat),1,fp);
fwrite(&Active,sizeof(bool),1,fp);
fwrite(&Repeat,sizeof(bool),1,fp);
fwrite(&Red,sizeof(GLfloat),1,fp);
fwrite(&Green,sizeof(GLfloat),1,fp);
fwrite(&Blue,sizeof(GLfloat),1,fp);
fwrite(&iDrawType,sizeof(int),1,fp);

	
	num = Control.size();
	fwrite(&num,sizeof(int),1,fp);
	num = Output.size();
	fwrite(&num,sizeof(int),1,fp);

num = Control.size();
int i;
	for(i = 0;i < num;i++)
		fwrite(&(Control[i]),sizeof(VECTOR),1,fp);

num = Output.size();
	for(i = 0;i < num;i++)
		fwrite(&(Output[i]),sizeof(VECTOR),1,fp);

	return false;
}

GLvoid AddSpline(int iType,int iNumRand,bool bGenRand)
{
    SPLINE* spline2 = SplineList.AllocNewObj();//SPLINE;
    spline2->Active = true;
    spline2->Repeat = true;
    spline2->Degree = 3;
    spline2->NumPoints = 100;

    spline2->StartTime = 5000;
    spline2->EndTime = 25000;
	float totaltime = spline2->EndTime - spline2->StartTime;
    spline2->CopyOfStartTime = (GLfloat)GetTickCount() - ApplicationStartTime;//spline2->StartTime;
    spline2->CopyOfEndTime = spline2->CopyOfStartTime + totaltime;//spline2->EndTime;
	//Times are in milliseconds (1/1000th of a second)
	//
	spline2->Speed = 1.0f;
    spline2->Red = ((GLfloat)(rand()%(226)) + 30.0) / 255.0f;
    spline2->Green = ((GLfloat)(rand()%(226)) + 30.0) / 255.0f;
    spline2->Blue = ((GLfloat)(rand()%(226)) + 30.0) / 255.0f;

	spline2->iDrawType = iType;

	if(true == bGenRand){
		double dist = 0;	
		for (int loop = 0; loop < iNumRand; loop++)
		{
			VECTOR randpnt;
			randpnt.x = (rand()%60)-29;
			randpnt.y = (rand()%60)-29;
			randpnt.z = (rand()%60)-29;
			spline2->Control.push_back(randpnt);
			if(loop > 0)
			{
				dist+=vecDistance(randpnt,spline2->Control[loop-1]);
			}
		}
		spline2->Speed =dist/((spline2->EndTime - spline2->StartTime)/1000);//rough estimate
	}

  
    SplineList.Insert(spline2);       //Insert spline in linked list
	currentSpline = SplineList.GetNumObjs()-1;

	if(-1 == lookAtPath)lookAtPath = currentSpline;
}
//Argument must be the Id of the spline
GLvoid DeleteSpline(int NumberID)
{
SPLINE* p;
	p = SplineList.GetObj(NumberID);
	if(p)
		DeleteSpline(p);

}
//Pointer to SPLINE is invalid after calling this
//NOTE: Only should get called by DeleteNthSpline since no check for NULL pointers
GLvoid DeleteSpline(SPLINE* pSpline)
{
	SplineList.RemoveObj(pSpline->Id);
	currentSpline = SplineList.GetNumObjs()-1;
	if(currentSpline < 0)lookAtPath = -1;

}
GLvoid DeleteNthSpline(int nth)
{
	SPLINE* pSpline = SplineList.GetNthObj(nth);
	if(pSpline)
		DeleteSpline(pSpline);
}
static char s_lName[_MAX_PATH];//
BOOL s_lRes;
void LoadPathOptions(void);
void LoadPathOptions2(void);
extern void UpdateMainMenu(void);
//Use wants to load a path file
void MOpenPath(void)
{
FILE* fp;
int num,i;
char TempOpenName[_MAX_PATH];

	s_lRes = GetOpenPathFilename(TempOpenName);
	if(FALSE == s_lRes)return;


	fp = fopen(TempOpenName,"rb");
	if(NULL == fp){MessageBox(g_hMainWindow,"File not found","Error",MB_OK|MB_ICONERROR);return;}

	fread(&staticFHEADER,sizeof(SPOFILEHEADER), 1,fp);

	if(staticFHEADER.sig_int != sig_int)
	{
		MessageBox(g_hMainWindow,"Not a spline file","File Error",MB_OK);
		return;
	}
	if(staticFHEADER.major != VER_MAJOR || staticFHEADER.minor!= VER_MINOR)
	{
		MessageBox(g_hMainWindow,"Incorrect Version","File Error",MB_OK);
		return;
	}
	strcpy(SplineFileName,TempOpenName);
	num  = staticFHEADER.numSplines;

	SplineList.DeleteObjList();	//Is this already called earlier in the flow?If it was, it shouldn't have been
	for(i = 0;i < num;i++)
	{
		SPLINE* pSpline = SplineList.AllocNewObj();
		pSpline->OpenSpline(fp,sizeof(SPLINE));
		SplineList.AddToObjList(pSpline,&pSpline->Id);//TODO: Is it necessary to set the ID here
	}


	fclose(fp);
	
	LoadPathOptions2();
	UpdateMainMenu();
	InvalidateRect(g_hToolBar, 0, 0);
	currentSpline = SplineList.GetNumObjs()-1;

	if(-1 == lookAtPath)lookAtPath = currentSpline;
}
void SavePathOptions(bool bGetNewName);
void MSavePath(void)
{
FILE* fp;
int num,i;

	if(NULL == SplineFileName[0]){MSaveAsPath();return;}


	fp = fopen(SplineFileName,"wb");
	if(NULL == fp){MessageBox(g_hMainWindow,"Unable to open save file","Save Error",MB_OK);return;}


	num = SplineList.GetNumObjs();
	staticFHEADER.major = VER_MAJOR;
	staticFHEADER.minor = VER_MINOR;
	staticFHEADER.numSplines = num;
	staticFHEADER.sig_int = sig_int;
	fwrite(&staticFHEADER,sizeof(SPOFILEHEADER),1,fp);

	for(i = 0;i < num;i++)
		(SplineList.GetNthObj(i))->SaveSpline(fp);

	fclose(fp);
	SavePathOptions(false);
}
extern GLuint g_SkyTexture;
extern char g_SkyName[_MAX_PATH];//

const  char *GetDefaultWorkspaceFileName(void);
void SavePathOptions(bool bGetNewName)
{
FILE* fp;
char buf[64];

	if(bGetNewName)
		GetSaveWorkspaceFileName(s_lName);
	else
		GetDefaultWorkspaceFileName();


	fp = fopen(s_lName,"wt");

	if(NULL == fp && false == bGetNewName){SavePathOptions(true);return; }
	if(NULL == fp)return;
	///write options
	fprintf(fp,"[GRID OPTIONS]\n");
	fprintf(fp,"GridSize	=%5.5f\n",g_fGridSize);
	fprintf(fp,"GridStep	=%5.5f\n",g_fGridStep);
	fprintf(fp,"GridColor	=%5.5f %5.5f %5.5f\n",g_fGridColor[0],g_fGridColor[1],g_fGridColor[2]);
	fprintf(fp,"[SKY OPTIONS]\n");
	(g_eSkyType == TSKY_NONE)?(strcpy(buf,"NONE")):((g_eSkyType == TSKY_DOME)?(strcpy(buf,"DOME")):(strcpy(buf,"BOX")));
	fprintf(fp,"SkyType		= %s\n",buf);
	fprintf(fp,"SkyName		= %s\n",g_SkyName);
	fprintf(fp,"[LIGHT OPTIONS]\n");
	fprintf(fp,"NumLights	= %i\n",numLights);
	for(int loop =0;loop < numLights;loop++)
	{
		fprintf(fp,"LightPosition	= %5.5f %5.5f %5.5f %5.5f\n",light[loop].Position.x,light[loop].Position.y,light[loop].Position.z,(GLfloat)light[loop].Positional);
		fprintf(fp,"LightActive		= %s\n",(light[loop].bActive)?("TRUE"):("FALSE"));
		fprintf(fp,"LightColor		= %5.5f %5.5f %5.5f %5.5f\n",light[loop].Diffuse[0],light[loop].Diffuse[1],light[loop].Diffuse[2],light[loop].Diffuse[3]);	
	}

	fprintf(fp,"[APPLACEMENT OPTIONS]\n");
	fprintf(fp,"AirSpeed	= %5.5f\n",g_fAirSpeed);
	fprintf(fp,"BaseType	= %s\n",(g_eAirMode == TAIRMODE_DISTANCE)?("DISTANCE"):("TIME"));
	fprintf(fp,"DistanceBaseValue   = %5.5f\n",g_fPDistance);
	fprintf(fp,"TimeBaseValue   = %5.5f\n",g_fPTime);
	fprintf(fp,"[MISCELLANEOUS OPTIONS]\n");
	fprintf(fp,"MiscellaneousValue	= %s\n",(1)?("42"):("Tangerine"));
	fprintf(fp,"[MODELS]\n");
	fprintf(fp,"NumModels	= %i\n",PropList.GetNumObjs());
int i;
	for(i = 0;i < PropList.GetNumObjs();i++)
	{
		t3DModel* pModel;
		pModel = PropList.GetNthObj(i);
		
		fprintf(fp,"Name=%s\n",pModel->strName);
		fprintf(fp,"Translate	=%5.5f %5.5f %5.5f\n",pModel->translate.x,pModel->translate.y,pModel->translate.z);
		fprintf(fp,"Rotate		=%5.5f %5.5f %5.5f\n",pModel->rotate.x,pModel->rotate.y,pModel->rotate.z);
		fprintf(fp,"Scale		=%5.5f %5.5f %5.5f\n",pModel->scale.x,pModel->scale.y,pModel->scale.z);
	}
	fprintf(fp,"\n");

	fclose(fp);
}
BOOL LoadSkyTexture(const char *strTextureFileName);
BOOL LoadListModel(const char* strFN);
static char seps[]   = " \t";

BOOL GetNInts(char* str,int *res,int n )
{
char* pstr;
char* ptok;
int cnt = 0;

	pstr = strchr(str,'=');
	if(NULL == pstr)return FALSE;

	pstr++;	//go pass equal sign

	ptok = strtok(pstr,seps);//

	while(NULL!=ptok)
	{
		res[cnt] = atoi(ptok);
		ptok = strtok(NULL,seps);
		cnt++;
	}
	if(cnt != n)TRACE("ERROR IN GetNInts");//could be a low or high count which make it bad
return TRUE;
}
BOOL GetNFloats(char* str,GLfloat *res,int n)
{
char* pstr;
char* ptok;
int cnt = 0;

	pstr = strchr(str,'=');
	if(NULL == pstr)return FALSE;

	pstr++;	//go pass equal sign

	ptok = strtok(pstr,seps);//

	while(NULL!=ptok)
	{
		res[cnt] = atof(ptok);
		ptok = strtok(NULL,seps);
		cnt++;
	}
	if(cnt != n)TRACE("ERROR IN GetNFloats");//could be a low or high count which make it bad
return TRUE;
}
BOOL Get1String(const char* str,char* res)
{
char* pstr;
char* pNew;

	pstr = strchr(str,'=');
	if(NULL == pstr)return FALSE;
	pstr++;

	while(isspace(*pstr))pstr++;

	//strtok(pstr," "); won't work with name that have gaps
	pNew = strrchr(pstr,'\n');//kill the newline character
	if(pNew)
		*pNew = NULL;
//NOTE: The invisible newline was preventing the file from loading using fopen (problem)
	strcpy(res,pstr);
int len = strlen(res);

	res[len] = NULL;

return TRUE;
}
void LoadPathOptions2(void)
{
FILE* fp;
char buf[_MAX_PATH];
char buf2[_MAX_PATH];
//char strE[8];
//int  temp[4];
flushall();
	GetDefaultWorkspaceFileName();


	ResetOptions();

	fp = fopen(s_lName,"rt");
	if(NULL == fp)return;
	/***Read in options***/

	//skip section header
	fgets(buf,_MAX_PATH,fp);
	//grid options
	fgets(buf,_MAX_PATH,fp);
	GetNFloats(buf,&g_fGridSize,1);
	fgets(buf,_MAX_PATH,fp);
	GetNFloats(buf,&g_fGridStep,1);
	fgets(buf,_MAX_PATH,fp);
	GetNFloats(buf,&g_fGridColor[0],3);

	//Skip section header
	fgets(buf,_MAX_PATH,fp);
	//sky options
	fgets(buf,_MAX_PATH,fp);
	Get1String(buf,buf2);
	g_eSkyType = TSKY_NONE;//default
	if(_strnicmp(buf2,"DOME",4)==0)g_eSkyType = TSKY_DOME;
	if(_strnicmp(buf2,"BOX",3)==0)g_eSkyType = TSKY_BOX;
	fgets(buf,_MAX_PATH,fp);
	Get1String(buf,g_SkyName);
	LoadSkyTexture(g_SkyName);

	//Skip section header
	fgets(buf,_MAX_PATH,fp);
	//light options
	int nLights;
	fgets(buf,_MAX_PATH,fp);
	GetNInts(buf,&nLights,1);

	for(int loop =0;loop < nLights;loop++)
	{
		GLfloat ftemp[4];

		fgets(buf,_MAX_PATH,fp);
		GetNFloats(buf,ftemp,4);

		fgets(buf,_MAX_PATH,fp);
		Get1String(buf,buf2);

		light[loop].bActive = FALSE;
		if(_strnicmp(buf2,"TRUE",4)==0)light[loop].bActive = TRUE;

		fgets(buf,_MAX_PATH,fp);
		GetNFloats(buf,light[loop].Diffuse,4);

		light[loop].Update();
		light[loop].Apply();
	}


	//skip section header
	fgets(buf,80,fp);
	//Airplane placement options
	fgets(buf,_MAX_PATH,fp);
	GetNFloats(buf,&g_fAirSpeed,1);

	fgets(buf,_MAX_PATH,fp);
	Get1String(buf,buf2);
	if(_strnicmp(buf2,"TIME",4)==0)g_eAirMode = TAIRMODE_TIME;

	fgets(buf,_MAX_PATH,fp);
	GetNFloats(buf,&g_fPDistance,1);

	fgets(buf,_MAX_PATH,fp);
	GetNFloats(buf,&g_fPTime,1);

	//Skip section header
	fgets(buf,80,fp);
	fgets(buf,80,fp);//skip miscellaneous junk

	//skip section header
	fgets(buf,80,fp);
	int nModels;
	fgets(buf,_MAX_PATH,fp);
	GetNInts(buf,&nModels,1);

int i;
int j;

	for(i = 0;i < nModels;i++)
	{
		BOOL bRes;
	fgets(buf,_MAX_PATH,fp);
	Get1String(buf,buf2);
	bRes = LoadListModel(buf2);
		if(bRes)
		{
			t3DModel* pModel = PropList.GetNthObj(PropList.GetNumObjs()-1);
			if(pModel)
			{
				fgets(buf,_MAX_PATH,fp);
				GetNFloats(buf,&pModel->translate.x,3);

				fgets(buf,_MAX_PATH,fp);
				GetNFloats(buf,&pModel->rotate.x,3);

				fgets(buf,_MAX_PATH,fp);
				GetNFloats(buf,&pModel->scale.x,3);
			}
			else
			{
				for(j=0;j<3;j++)
					fgets(buf,80,fp);
			}
		}
		else
		{
			TRACE("Unable to auto-load:%s",buf2);
				for(j=0;j<3;j++)
					fgets(buf,80,fp);
		}
	}

	fclose(fp);	


}

void ResetOptions(void)
{

	SetGLLighting() ;

	g_eSkyType =  TSKY_NONE;
	g_SkyName[0] = NULL;

	g_fGridSize = 20.0f;
	g_fGridStep = 1.0f;
	g_fGridColor[0] = 0.0;//red
	g_fGridColor[1] = 1.0;//green
	g_fGridColor[2] = 0.0;//blue


	g_fAirSpeed = 53.0f;
	g_fPDistance = 13.0f;
	g_fPTime     = 3.0f;
	g_eAirMode = TAIRMODE_DISTANCE;


	//then misc
}

void MSaveAsPath(void)
{
	//get filename
	s_lRes = GetSavePathFileName(SplineFileName);
	if(FALSE == s_lRes)return;
	MSavePath();
}
BOOL LoadListModel(void);
void MLoadProp(void)
{

	LoadListModel();	
}

BOOL LoadSkyTexture(const char *strTextureFileName)
{
GLuint temptex;

	s_lRes = CreateTexture(&temptex,strTextureFileName,0,F_MIP);
	if(TRUE == s_lRes)
	{
		if(GL_TRUE == glIsTexture(g_SkyTexture))
			glDeleteTextures(1,&g_SkyTexture);

		g_SkyTexture = temptex;

		if(g_SkyName!=strTextureFileName)//auto-load from ini? 
			strcpy(g_SkyName,strTextureFileName);

		return TRUE;
	}

return FALSE;
}
void MChangeSkyTexture(void)
{
char texExtBuf[8];//buffer to hold filename extension

	s_lRes = GetOpenImageFilename(s_lName,texExtBuf);
	if(FALSE == s_lRes)return ;

	if(FALSE ==LoadSkyTexture(s_lName))
		MessageBox(NULL,"Unable to load texture","ERROR",MB_OK|MB_ICONERROR);
}
//path and name of were to space the options file
const  char *GetDefaultWorkspaceFileName(void)
{
    char drive[_MAX_DRIVE];
    char dir[_MAX_DIR];
    char file[_MAX_FNAME];
    char ext[_MAX_EXT];

		_splitpath(SplineFileName,drive,dir,file,ext);
		_makepath(s_lName,drive,dir,file,"spc");

return (const char*)s_lName;
}

extern char* sl_AltPath;
t3DModel* LoadModel(const char* strFN)
{
bool res;
int mtype = -1;	//model type
CLoad3DS l3ds;
CLoadObj lobj;
char strExt[_MAX_EXT];
DWORD textureFlags = F_MIP;

	const char* ptrFILENAME = GetGoodPath(strFN);
	if(NULL == ptrFILENAME)return NULL;

	int len = strlen(ptrFILENAME)+1;

	char* pGoodPath = new  char[len];

	strcpy(pGoodPath,ptrFILENAME);

	sl_AltPath = pGoodPath;
		_splitpath(strFN,NULL,NULL,NULL,strExt);


	if(0 == _strnicmp(strExt,".obj",4))
		mtype = 0;
	else if(0 == _strnicmp(strExt,".3ds",4))
		mtype = 1;
	else
		return NULL;//unknown file extension

	t3DModel*	pModel = new t3DModel;

	if(1 == mtype)
	{
		res = l3ds.Import3DS(pModel,(char*)ptrFILENAME);
		textureFlags|=F_WRAP;
	}
	else
	{
		res = lobj.ImportObj(pModel,(char*)ptrFILENAME);
		if(0 == pModel->numOfMaterials)
		{
			lobj.AddMaterial(pModel,"defsky","sky.bmp");//add a default material
			lobj.SetObjectMaterial(pModel, 0, 0);//assign to object index 0 ID 0
		}
	
	
	}

	if(false == res)
		{
			delete pModel;
			delete []pGoodPath;
			return NULL;
		}
	/*
		.3DS files can have texture coordinates that are greater than one (non-normalized).
		If you create a OGL texture with the GL_CLAMP parameter, the texture will not
		fit your mesh correctly. Using GL_REPEAT, the textures will look fine.
		If you need your texture coordinates normalized, uncomment the code below
	*/
	/*
	if(1 == mtype)
	{
		for(int t = 0;t < pModel->numOfObjects;t++)
		{
			t3DObject* pObject = &pModel->pObject[t];
			for(int k = 0;k < pObject->numTexVertex;k++)
			{
				CVector2  *pTVerts = &pObject->pTexVerts[k];
				pTVerts->x = fmod(pTVerts->x,1);
				pTVerts->y = fmod(pTVerts->y,1);
			}
		}
	}
	*/


		// Go through all the materials
	for(int i = 0; i <pModel->numOfMaterials; i++)
	{
		// Check to see if there is a file name to load in this material
		if(strlen(pModel->pMaterials[i].strFile) > 0)
		{
			// Use the name of the texture file to load the bitmap, with a texture ID (i).
			// We pass in our global texture array, the name of the texture, and an ID to reference it.	
			CreateTexture(pModel->Textures, (pModel->pMaterials[i]).strFile, i,textureFlags);
			//TRACE("TEXTURE LOADED:%s ID:%lu",(pModel->pMaterials[i]).strFile,pModel->Textures[i]);
		}

		sl_AltPath = pGoodPath;
		// Set the texture ID for this material
		pModel->pMaterials[i].texureId = i;
	}

	strcpy(pModel->strName,pGoodPath); 
	delete []pGoodPath;

	pModel->translate.x = pModel->translate.y = pModel->translate.z = 0.0f;
	pModel->rotate.x = pModel->rotate.y = pModel->rotate.z = 0.0f;
	pModel->scale.x = pModel->scale.y = pModel->scale.z = 1.0f;
	pModel->bLit = true;
	pModel->bWireFrame = false;
	pModel->next = NULL;

return pModel;
}
BOOL LoadListModel(const char* strFN)//to load from .ini files
{
int mtype = -1;	//model type
CLoad3DS l3ds;
CLoadObj lobj;

	t3DModel*	pModel; 

	pModel = LoadModel(strFN);
	if(NULL == pModel)return FALSE;

	
	PropList.AddToObjList(pModel,NULL);

return TRUE;
}
BOOL LoadListModel(void)
{
char strFN[_MAX_PATH];
char strExt[8];
int res;
int mtype = -1;	//model type
CLoad3DS l3ds;
CLoadObj lobj;

	res = GetOpenPropFilename(strFN,strExt);
	if(FALSE == res)return FALSE;

	t3DModel*	pModel; 

	pModel = LoadModel(strFN);
	if(NULL == pModel){
		MessageBox(NULL,"Unable to load model","ERROR",MB_OK|MB_ICONERROR);
		return FALSE;
	}

	strcpy(pModel->strName,strFN);
	PropList.AddToObjList(pModel,NULL);

return TRUE;
}

void DeleteModel(DWORD modelID)
{
		PropList.RemoveObj(modelID);
}
void RenderModel(t3DModel* pModel);
void DrawModelList(void)
{
t3DModel* pModel;

	int i;
	int numObjs = PropList.GetNumObjs();
	for(i = 0;i < numObjs;i++)
	{
		pModel = PropList[i];
		RenderModel(pModel);
	}
}

///////////////////////////////// RENDER SCENE \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*
/////
/////	This function renders the entire scene.
/////
///////////////////////////////// RENDER SCENE \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\*
//from www.gametutorial.com objLoader_OGL.zip
const int   g_ViewMode	  = GL_TRIANGLES;	
void RenderModel(t3DModel* pModel) 
{

	glPushMatrix();
//glEnable(GL_COLOR_MATERIAL);
//glDisable(GL_CULL_FACE);
//glPolygonMode(GL_FRONT_AND_BACK,GL_FILL);
					if (pModel->bWireFrame)
					{
						glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
					}

					if(!pModel->bLit)
					{
						glDisable(GL_LIGHTING);
					}

	glScalef(pModel->scale.x,pModel->scale.y,pModel->scale.z);
	OBJECT3D Orient;
	Orient.Reset();
	Orient.Delta_x = pModel->rotate.x;
	Orient.Delta_y = pModel->rotate.y;
	Orient.Delta_z = pModel->rotate.z;
	Orient.Rotate();
	MATRIX Matrix;
	Matrix.LoadIdentity();
    Matrix.QuatToMatrix(Orient.Orientation);
 
	glMultMatrixf(Matrix.Element);
	glTranslatef(pModel->translate.x,pModel->translate.y,pModel->translate.z);

	// Since we know how many objects our model has, go through each of them.
	for(int i = 0; i < pModel->pObject.size();i++)//g_3DModel.numOfObjects; i++)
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
			glColor3ub(128,128,128);//255, 255, 255);

			// Bind the texture map to the object by it's materialID (*ID Current Unused*)
			glBindTexture(GL_TEXTURE_2D, pModel->Textures[pObject->materialID]);//g_Texture[pObject->materialID]);

		} else {

			// Turn off texture mapping and turn on color
			glDisable(GL_TEXTURE_2D);

			// Reset the color to normal again
			glColor3ub(128,128,128);//255, 255, 255);
		}

		// This determines if we are in wire frame or normal mode
		glBegin(g_ViewMode);					// Begin drawing with our selected mode (triangles or lines)

			// Go through all of the faces (polygons) of the object and draw them
			for(int j = 0; j < pObject->numOfFaces; j++)
			{
				// Go through each corner of the triangle and draw it.
				for(int whichVertex = 0; whichVertex < 3; whichVertex++)
				{
					// Get the vertex index for each point of the face
					int vertIndex = pObject->pFaces[j].vertIndex[whichVertex];
			
					// Give OpenGL the normal for this vertex.
					glNormal3f(pObject->pNormals[ vertIndex ].x, pObject->pNormals[ vertIndex ].y, pObject->pNormals[ vertIndex ].z);
				
					// If the object has a texture associated with it, give it a texture coordinate.
					if(pObject->bHasTexture) {

						// Make sure there was a UVW map applied to the object or else it won't have tex coords.
						if(pObject->pTexVerts) {

							// Get the texture coordinate index
							int coordIndex = pObject->pFaces[j].coordIndex[whichVertex];

							// Assign the UV coordinates to the current vertex being rendered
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
					glVertex3f(pObject->pVerts[ vertIndex ].x, pObject->pVerts[ vertIndex ].y, pObject->pVerts[ vertIndex ].z);
				}
			}

		glEnd();								// End the drawing
	}
					if (pModel->bWireFrame)
					{
						glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);//fill mode on
					}

					if(!pModel->bLit)
					{
						glEnable(GL_LIGHTING);//turn back on
					}
glPopMatrix();
//////////// *** NEW *** ////////// *** NEW *** ///////////// *** NEW *** ////////////////////
	glEnable(GL_TEXTURE_2D);//TODO: 
						
}

//Lets not reinvent too many wheels
#include "il.h"
#include "ilu.h"
ILHANDLE ILAPIENTRY iOpenRead(const char *FileName)
{
	return (ILHANDLE)fopen(FileName, "rb");
}

ILvoid ILAPIENTRY iCloseRead(ILHANDLE Handle)
{
	fclose((FILE*)Handle);
	return;
}

ILHANDLE ILAPIENTRY iOpenWrite(const char *FileName)
{
	return (ILHANDLE)fopen(FileName, "wb");
}

ILvoid ILAPIENTRY iCloseWrite(ILHANDLE Handle)
{
	fclose((FILE*)Handle);
	return;
}

ILboolean ILAPIENTRY iEof(ILHANDLE Handle)
{
	return (feof((FILE*)Handle) != 0);
}

ILint ILAPIENTRY iGetc(ILHANDLE Handle)
{
	return fgetc((FILE*)Handle);
}

ILint ILAPIENTRY iPutc(ILubyte Char, ILHANDLE Handle)
{
	return fputc(Char, (FILE*)Handle);
}

ILint ILAPIENTRY iRead(ILvoid *Buffer, ILuint Size, ILuint Number, ILHANDLE Handle)
{
	return fread(Buffer, Size, Number, (FILE*)Handle);
}

ILint ILAPIENTRY iWrite(const ILvoid *Buffer, ILuint Size, ILuint Number, ILHANDLE Handle)
{
	return fwrite(Buffer, Size, Number, (FILE*)Handle);
}

ILint ILAPIENTRY iReadSeek(ILHANDLE Handle, ILint Offset, ILint Mode)
{
	return fseek((FILE*)Handle, Offset, Mode);
}

ILint ILAPIENTRY iWriteSeek(ILHANDLE Handle, ILint Offset, ILint Mode)
{
	return fseek((FILE*)Handle, Offset, Mode);
}

ILint ILAPIENTRY iReadTell(ILHANDLE Handle)
{
	return ftell((FILE*)Handle);
}

ILint ILAPIENTRY iWriteTell(ILHANDLE Handle)
{
	return ftell((FILE*)Handle);
}

 char* envsep=";";
bool GetNthPath(int n,char* buf)
{
char* path,*ptr,*toks;
int i,len;

	i = len = 0;
   if(buf == NULL){return false;}

   ptr = getenv("PATH");
	if(NULL == ptr){return false; }

	len = strlen(ptr)+1;//plus one for null to append

   //When need to copy the string single strtok alters
   path = (char*)malloc(len);
   if(NULL == path){return false;}

   strcpy(path,ptr);

   toks = strtok(path,envsep);
   while(toks!=NULL)
   {
  	//printf("Nth1[%i]%s\n",i,toks);
	if(i == n){
      strcpy(buf,toks);
      free(path);//safe to free this now
      return true;
   }
      toks = strtok(NULL,envsep);
   i++;
   }

   free(path);
    
return false;
}
/*
	To Use:
	Pass in a file name; it can have a path or it can be without a path.
	It will return a pointer to a string you can try to use to open your file.
	If your file does not open, call DoPathSearch Again with a NULL arguement;
	it will return a different path that you can try to use.
	Keep passing it NULL until it returns NULL or your file can be opened
NOTE:
	The string you passed in the first time should remain in scope(valid) as long 
	as you call the function.
*/
//TODO: These follow path search functions need a seperate file
static int sl_SearchIndex = 0;
static char* sl_SearchName = NULL;
static int sl_SrcENVPATHIndex = 0;
char* sl_AltPath = NULL;	//global, set before you call a function where calls GetGoodPath
BOOL FileExist(const char* strfile)
{
FILE* fp;

	fp = fopen(strfile,"rt");
	if(NULL == fp)return FALSE;
	fclose(fp);

return TRUE;
}
BOOL FileExist2(const char *fname)
{
HANDLE		hBitmap = CreateFile(
   							fname,
                        GENERIC_READ,
                        FILE_SHARE_READ,
                        NULL,
                        OPEN_EXISTING	 ,
                        FILE_ATTRIBUTE_NORMAL|FILE_FLAG_SEQUENTIAL_SCAN,
                        NULL);
if(hBitmap == INVALID_HANDLE_VALUE){CheckWIN32Errors();return FALSE;}

	CloseHandle(hBitmap);
return TRUE;
}
//ARGUEMENT IS YOUR FILE NAME
//RETURN A STATIC STRING IF YOUR FILE IS FOUND
//RETURNS NULL IF YOU FILE IS NOT FOUND
const char* DoPathSearch(const char* strFName);
const char* GetGoodPath(const char* sname)
{
const char* ptr = NULL;

	ptr = DoPathSearch(sname);
		
	while(NULL!= ptr)
	{

		if(TRUE == FileExist(ptr))return ptr;

			ptr = DoPathSearch(NULL);		
	}

return NULL;
}
//NOTE:Some of the paths return may be identical
const char* DoPathSearch(const char* strFName)
{
static char srcpath[_MAX_PATH];
    char drive[_MAX_DRIVE];
    char dir[_MAX_DIR];
    char file[_MAX_FNAME];
    char ext[_MAX_EXT];

	if(NULL!=strFName){	
			sl_SearchIndex = 0;
			sl_SearchName = (char*)strFName;
			sl_SrcENVPATHIndex = 0;

	char* p = (char*)sl_SearchName;

	char* pn;
//TODO: The below code should be in GetGoodPath , also it is not nice to modify const strings
//Get rid pf newlines and other control characters that might throw us off
	pn = strrchr(p,'\n');
	while(pn)
	{
		*pn  = NULL;
		pn = strrchr(p,'\n');
	}
	pn = strrchr(p,'\r');
	while(pn)
	{
		*pn  = NULL;
		pn = strrchr(p,'\r');
	}
		}

	if(NULL == sl_SearchName)return NULL;//shouldn't happen

	switch(sl_SearchIndex){
	case 0:	//no alterations
		strcpy(srcpath,strFName);
		sl_SearchIndex++;
		return srcpath;
	case 1:	//look for file in the application's directory
			//assume strFName has no drive or dir paths
		_splitpath(AppDirectory,drive,dir,file,ext);
		strcpy(srcpath,drive);
		strcat(srcpath,dir);
		strcat(srcpath,sl_SearchName);
		sl_SearchIndex++;
		return srcpath;
	case 2:	//Look for the file in the current directory
			//assume the file string has a bogus dir or drive
				_splitpath(sl_SearchName,drive,dir,file,ext);
				strcpy(srcpath,file);
				strcat(srcpath,ext);
				sl_SearchIndex++;
		return srcpath;
	case 3://look for file in the applications' directory
			//assume strFName has bogus drive and dir paths
			_splitpath(sl_SearchName,NULL,NULL,file,ext);
			_splitpath(AppDirectory,drive,dir,NULL,NULL);	
			_makepath(srcpath,drive,dir,file,ext);
			sl_SearchIndex++;
		return srcpath;
	case 4://Check for file use environment PATHs

		if(false == GetNthPath(sl_SrcENVPATHIndex,srcpath))
		{
			sl_SearchIndex++;//

		}
		else
		{
			_splitpath(sl_SearchName,NULL,NULL,file,ext);
			_splitpath(srcpath,drive,dir,NULL,NULL);
			_makepath(srcpath,drive,dir,file,ext);
			sl_SrcENVPATHIndex++;
			return srcpath;
		}
//	break;
	case 5://if user set an alernate path to try, then try it
		if(NULL!=sl_AltPath)
		{
			_splitpath(sl_AltPath,drive,dir,NULL,NULL);
			_splitpath(sl_SearchName,NULL,NULL,file,ext);
			_makepath(srcpath,drive,dir,file,ext);
			sl_SearchIndex++;
			return srcpath;
		}

					sl_SearchIndex++;
		//ALLOW FALL THROUGH
	case 6://Check for file in a resource/lump/pig file
	//ALLOW FALL THROUGH HERE FOR NOW
	default://file not found on any of these paths
		break;
	}

	sl_SearchIndex	= 0;
	sl_SearchName	= NULL;
	sl_SrcENVPATHIndex = 0;
	sl_AltPath = NULL;
return NULL;
}
//
BOOL CreateTexture(unsigned int* texs,const char* strFname,unsigned int ind,DWORD tex_flags)
{
	GLuint tex;
	char* p = (char*)strFname;

	char* pn;
//TODO: The below code should be in GetGoodPath , also it is not nice to modify const strings
	pn = strrchr(p,'\n');
	while(pn)
	{
		*pn  = NULL;
		pn = strrchr(p,'\n');
	}
	pn = strrchr(p,'\r');
	while(pn)
	{
		*pn  = NULL;
		pn = strrchr(p,'\r');
	}
	const char* ptr = GetGoodPath(strFname);
	if(NULL == ptr)return FALSE;

	tex = LoadPoolTexture(ptr,tex_flags);
	if(0 == tex)return FALSE;//I am assume 0 cannot be a valid texture name

		texs[ind] = tex;

return TRUE;
}

GLuint LoadPoolFlareTexture(const char* resNumber,int flags);
GLuint LoadPoolTexture(const char* fname,DWORD flags)
{
GLuint tex;
ILuint	ImgId;
//ILenum	Error;
ILubyte*  pData;



    if(flags&F_LUMINANCE || flags&F_LUMINANCE)
    	return LoadPoolFlareTexture(fname,flags);



	// Initialize DevIL.
	ilInit();
	// Generate the main image name to use.
	ilGenImages(1, &ImgId);
	// Bind this image name.
	ilBindImage(ImgId);
	// Override the reading functions.
	ilSetRead((fOpenRProc)iOpenRead, iCloseRead, iEof, iGetc, iRead, iReadSeek, iReadTell);
	ilSetWrite((fOpenWProc)iOpenWrite, iCloseWrite, iPutc, iWriteSeek, iWriteTell, iWrite);

	if (!ilLoadImage((const ILstring)fname)) {
		TRACE("In LoadPoolTexture(), Can't load texture: %s",fname);
      return 0;
	}
   //Get Info
	ILint info,width,height;
   width = ilGetInteger(IL_IMAGE_WIDTH);
   height = ilGetInteger(IL_IMAGE_HEIGHT);
   info = ilGetInteger(IL_IMAGE_FORMAT);
   
   if((flags&F_ALPHA)&& (info!= IL_RGBA))//convert to RGBA
   	ilConvertImage(IL_RGBA,IL_UNSIGNED_BYTE);
   else
   	if(info!=IL_RGB)
    		ilConvertImage(IL_RGB,IL_UNSIGNED_BYTE); //IL_LUMINANCE
 	// allocate a texture name
  	glGenTextures( 1, &tex);
   //CheckGLErrors(__FILE__,__LINE__);
	// select our current texture
  	glBindTexture( GL_TEXTURE_2D, tex );
   //CheckGLErrors(__FILE__,__LINE__);
	glTexParameterf( GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, (flags&F_WRAP)?GL_REPEAT:GL_CLAMP);
	glTexParameterf( GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, (flags&F_WRAP)?GL_REPEAT:GL_CLAMP);
   //CheckGLErrors(__FILE__,__LINE__);
 	glTexParameterf( GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,(flags&F_MIP)?GL_LINEAR_MIPMAP_LINEAR:GL_NEAREST );
   //CheckGLErrors(__FILE__,__LINE__);
	glTexParameterf( GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER,(flags&F_MIP)?GL_LINEAR:GL_NEAREST );
  //CheckGLErrors(__FILE__,__LINE__);
  pData = ilGetData();
	// build our texture MIP maps   //BGR -A
  if(flags&F_MIP || (flags&F_DONOT_USE_GLTEXIMAGE2D))
  	gluBuild2DMipmaps( GL_TEXTURE_2D,(flags&F_ALPHA)?4:3,width, height,(flags&F_ALPHA)?GL_RGBA:GL_RGB, GL_UNSIGNED_BYTE,pData);
  else
  glTexImage2D(GL_TEXTURE_2D,0,(flags&F_ALPHA)?4:3,width,height,0,(flags&F_ALPHA)?GL_RGBA:GL_RGB,GL_UNSIGNED_BYTE,pData);
 //CheckGLErrors(__FILE__,__LINE__);
	// Reset the reading / writing functions when we're done loading specially.
	//  This isn't required here, since we're exiting, but here's how it's done:
	ilResetRead();
	ilResetWrite();


	// We're done with the image, so let's delete it.
	ilDeleteImages(1, &ImgId);
   return tex;

}
//
GLuint LoadPoolFlareTexture(const char* resNumber,int flags)
{
GLuint tex;
ILuint	ImgId;
ILubyte*  pData;
	//
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
	// Initialize DevIL.
	ilInit();
	// Generate the main image name to use.
	ilGenImages(1, &ImgId);
	// Bind this image name.
	ilBindImage(ImgId);
	// Override the reading functions.
	ilSetRead((fOpenRProc)iOpenRead, iCloseRead, iEof, iGetc, iRead, iReadSeek, iReadTell);
	ilSetWrite((fOpenWProc)iOpenWrite, iCloseWrite, iPutc, iWriteSeek, iWriteTell, iWrite);

	if (!ilLoadImage((const ILstring)resNumber)) {
		TRACE("In LoadPoolFlareTexture(), Can't load flare texture: %s",resNumber);
      return 0;
	}
   //Get Info
	ILint info,width,height;
   width = ilGetInteger(IL_IMAGE_WIDTH);
   height = ilGetInteger(IL_IMAGE_HEIGHT);
   info = ilGetInteger(IL_IMAGE_FORMAT);

   if((flags&F_ALPHA)&& (info!= IL_LUMINANCE))//convert to RGBA
   	ilConvertImage(IL_LUMINANCE,IL_UNSIGNED_BYTE);

 	// allocate a texture name
  	glGenTextures( 1, &tex);

	// select our current texture
  	glBindTexture( GL_TEXTURE_2D, tex );

	glTexParameterf( GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, (flags&F_WRAP)?GL_REPEAT:GL_CLAMP);
	glTexParameterf( GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, (flags&F_WRAP)?GL_REPEAT:GL_CLAMP);
   glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
	glTexParameterf( GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,(flags&F_MIP)?GL_LINEAR_MIPMAP_LINEAR:GL_NEAREST );
	glTexParameterf( GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER,(flags&F_MIP)?GL_LINEAR_MIPMAP_LINEAR:GL_NEAREST );

  pData = ilGetData();
	// build our texture MIP maps   //BGR -A
  if(flags&F_MIP)	gluBuild2DMipmaps( GL_TEXTURE_2D,(flags&F_ALPHA)?2:1,width, height,(flags&F_ALPHA)?GL_LUMINANCE_ALPHA:GL_LUMINANCE, GL_UNSIGNED_BYTE,pData);
  else
  glTexImage2D(GL_TEXTURE_2D,0,(flags&F_ALPHA)?2:1,width,height,0,(flags&F_ALPHA)?GL_LUMINANCE_ALPHA:GL_LUMINANCE,GL_UNSIGNED_BYTE,pData);

	// Reset the reading / writing functions when we're done loading specially.
	//  This isn't required here, since we're exiting, but here's how it's done:
	ilResetRead();
	ilResetWrite();

	// We're done with the image, so let's delete it.
	ilDeleteImages(1, &ImgId);
   return tex;
}