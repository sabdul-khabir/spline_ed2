#include <windows.h>
#include "camera.h"
#pragma hdrstop

CAMERA::CAMERA()
{
}

CAMERA::~CAMERA()
{
}

GLvoid CAMERA::Reset()
{
	Orientation.Reset();
	Position.Reset();
        Delta_x = 0.0;
        Delta_y = 0.0;
        Delta_z = 0.0;
        Matrix.LoadIdentity();
}

GLvoid CAMERA::Update()
{
    Rotate();

    UpdatePosition();
}

GLvoid CAMERA::Apply()
{
    Matrix.QuatToMatrix(Orientation);
    Matrix.MatrixInverse();

    glLoadMatrixf(Matrix.Element);
    glTranslatef(-Position.x,-Position.y,-Position.z);
}