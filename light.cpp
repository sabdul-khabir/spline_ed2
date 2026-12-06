#include <windows.h>
#include <gl\gl.h>
#include "light.h"
#pragma hdrstop
#pragma warning( disable : 4244 ) //conversion from 'double' to 'float', possible loss of data
#pragma warning( disable : 4305 ) //truncation from 'const double' to 'float'
#pragma warning( once : 4800 ) //'unsigned int' : forcing value to bool 'true' or 'false' (performance warning)

extern int GL_LIGHT[8];//= {GL_LIGHT0, GL_LIGHT1, GL_LIGHT2, GL_LIGHT3, GL_LIGHT4, GL_LIGHT5, GL_LIGHT6, GL_LIGHT7};


LIGHT::LIGHT()
{

}

LIGHT::~LIGHT()
{
}

GLvoid LIGHT::Reset()
{
    Orientation.Reset();
    Position.Set(-3.0, 3.0, -8.0);
    Delta_x = 0.0;
    Delta_y = 0.0;
    Delta_z = 0.0;
    Movement_x = 0.0;
    Movement_y = 0.0;
    Movement_z = 0.0;
    Ambient[0] = 0.0;
    Ambient[1] = 0.0;
    Ambient[2] = 0.0;
    Ambient[3] = 1.0;
    Diffuse[0] = 1.0;
    Diffuse[1] = 1.0;
    Diffuse[2] = 1.0;
    Diffuse[3] = 1.0;
    Specular[0] = 1.0;
    Specular[1] = 1.0;
    Specular[2] = 1.0;
    Specular[3] = 1.0;
    SpotLight = GL_FALSE;
    SpotDirection = GetZUnit();
    SpotExponent = 0.0;
    SpotCutoff = 180.0;
    Constant = 1.0;
    Linear = 0.0;
    Quadratic = 0.0;
    GlobalAmbient[0] = 0.2;
    GlobalAmbient[1] = 0.2;
    GlobalAmbient[2] = 0.2;
    GlobalAmbient[3] = 1.0;
    Positional = GL_FALSE;
    LocalViewer = GL_FALSE;
    TwoSided = GL_FALSE;
    GLfloat LightPosition[] = {Position.x, Position.y, Position.z, (GLfloat)Positional};
    glLightfv(GL_LIGHT[LightNumber], GL_POSITION, LightPosition);
    glLightfv(GL_LIGHT[LightNumber], GL_AMBIENT, Ambient);
    glLightfv(GL_LIGHT[LightNumber], GL_DIFFUSE, Diffuse);
    glLightfv(GL_LIGHT[LightNumber], GL_SPECULAR, Specular);
	if(bActive)
    glEnable(GL_LIGHT[LightNumber]);
}

GLvoid LIGHT::Update()
{
	if(bActive){
    glLightfv(GL_LIGHT[LightNumber], GL_AMBIENT, Ambient);
    glLightfv(GL_LIGHT[LightNumber], GL_DIFFUSE, Diffuse);
    glLightfv(GL_LIGHT[LightNumber], GL_SPECULAR, Specular);
	glEnable(GL_LIGHT[LightNumber]);
	}
	else
	{
			glDisable(GL_LIGHT[LightNumber]);
	}
}

GLvoid LIGHT::Apply()
{
    UpdatePosition();
    GLfloat LightPosition[] = {Position.x, Position.y, Position.z, (GLfloat)Positional};
    glLightfv(GL_LIGHT[LightNumber], GL_POSITION, LightPosition);
}
