#ifndef SPLGENERAL_H
#define SPLGENERAL_H

void DrawModel(t3DModel* pModel);
GLvoid AddSpline(int iType,int iNumRand,bool bGenRand);
GLvoid DeleteSpline(int NumberID);
GLvoid DeleteSpline(SPLINE* pSpline);
GLvoid DeleteNthSpline(int nth);
//BOOL LoadModel(const char* strFileName);
t3DModel* LoadModel(const char* strFileName);
void DeleteModel(DWORD modelID);
void DrawModelList(void);
BOOL CreateTexture(unsigned int* texs,const char* strFname,unsigned int ind,DWORD f);
GLuint LoadPoolTexture(const char* fname,DWORD flags);

void MOpenPath(void);
void MSavePath(void);
void MSaveAsPath(void);
void MLoadProp(void);
void MChangeSkyTexture(void);

void ResetOptions(void);

const char* GetGoodPath(const char* sname);
#endif