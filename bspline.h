// Spline Class    by Alan Baylis 2001

#ifndef SplineH
#define SplineH
#include <stdio.h>	//pull in FILE struct
#include <vector>
#include "vector.h"

class SPLINE
{
public:
  	SPLINE():Id(0),next(NULL),Degree(3),NumPoints(100),StartTime(0),EndTime(0),Speed(1.0f),
		CopyOfStartTime(0),CopyOfEndTime(0),Active(true),Repeat(true),Red(1.0f),Green(1.0f),Blue(1.0f),iDrawType(0){}
	DWORD Id;		//for linked list
	SPLINE* next;	//for linked list
	int Degree;                   // the degree of the polynomial plus 1
	int NumPoints;                // number of points to output      *not used in bsplinepoint()
	std::vector<VECTOR> Control;
	std::vector<VECTOR> Output;
	GLfloat StartTime;            // start of spline movement        *used in bsplinepoint()
	GLfloat EndTime;              // end of spline movement          *used in bsplinepoint()
	GLfloat Speed;					//[SAK]units per second
	GLfloat CopyOfStartTime;      // work variable
	GLfloat CopyOfEndTime;        // work variable
	/*	Conversion of Speed to Start/EndTime and of Start/EndTime to Speed

	*/
	bool Active;                  // active flag [SAK] now it is the visibility flag
	bool Repeat;                  // flag for looped output          *used in bsplinepoint()
	GLfloat Red;                  // color
	GLfloat Green;
	GLfloat Blue;
	int iDrawType;				//[SAK]spline,beizer,line,points

	bool SaveSpline(FILE*fp);
	bool OpenSpline(FILE*fp,DWORD dwSize);
};

// puts the number of points specified by NumPoints in the spline's Output array
void bspline(SPLINE* spline);
// returns a single point based on the spline start and end times
VECTOR bsplinepoint(SPLINE* spline);
GLfloat blend(int k, int t, int *u, GLfloat v);  // calculate the blending value
double vecDistance(VECTOR& v1,VECTOR& v2);	//distance between two points
double splineLength(SPLINE& tSpline);		//total length of line segment in Output
void GetStartEndTime(SPLINE* pSpline);		//Convert speed to start end times
void GetSpeed(SPLINE* pSpline);				//Covert start&end times to speed

#endif

