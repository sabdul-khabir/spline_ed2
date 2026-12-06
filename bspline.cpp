#include <windows.h>
#include <math.h>
#include <vector>
#include "bspline.h"
#include "a_timer.h"
#pragma warning( disable : 4244 ) //conversion from 'double' to 'float', possible loss of data
#pragma warning( disable : 4305 ) //truncation from 'const double' to 'float'
#pragma warning( once : 4800 ) //'unsigned int' : forcing value to bool 'true' or 'false' (performance warning)


/*********************************************************************

 Simple b-spline curve algorithm

 Copyright 1994 by Keith Vertanen (vertankd@cda.mrs.umn.edu)
 Released to the public domain (your mileage may vary)
    Modified by Alan Baylis 2001 (thegoodalien@inorbit.com)

**********************************************************************/

void compute_intervals(int *u, int n, int t);
void compute_point(int *u, int n, int t, GLfloat v, VECTOR *control, VECTOR *output);
void compute_point(int *u, int n, int t, GLfloat v, std::vector<VECTOR>* control, VECTOR *output);
// puts the number of points specified by NumPoints in the spline's Output array

double vecDistance(VECTOR& v1,VECTOR& v2)
{
	return sqrt(pow(v1.x-v2.x,2)+pow(v1.y-v2.y,2)+pow(v1.z-v2.z,2));
}
//We could use elliptical intergrals to find the length, but that equals more maths
// so we take a guess
//Jim FitzSimons pdf bezlenjf
double splineLength(SPLINE& tSpline)
{
	int t = tSpline.Degree;
	int n = (int)tSpline.Control.size()-1;
	if(n < 1 || tSpline.NumPoints < 2)return 0.0;
	int num_output = tSpline.NumPoints;
    std::vector<VECTOR>* control = &tSpline.Control;
	std::vector<VECTOR> Output;
	double dist;
	int* u;

	u = new int[n+t+1];
	compute_intervals(u,n,t);

	int output_index;
	GLfloat increment,interval;
	VECTOR calcxyz;

	Output.clear();

	increment = (GLfloat)(n-t+2)/(num_output-1);
	interval = 0;
	dist = 0.0f;

	for(output_index=0;output_index < (num_output -1);output_index++)
	{
		compute_point(u,n,t,interval,control,&calcxyz);
		Output.push_back(calcxyz);
		interval = interval + increment;
			if(output_index > 0)
			{
				dist+=vecDistance(calcxyz,Output[output_index-1]);
			}
	}
	//include last point
	dist+=vecDistance((*control)[n],Output[output_index-1]);

	delete [] u;
	Output.clear();

return dist;
}
void bspline(SPLINE* pSpline)
{
    int t = pSpline->Degree+1;
    int n = (int)pSpline->Control.size()-1;
    int num_output = pSpline->NumPoints;

	pSpline->Output.clear();
	if(n < 0)return;	//no control points yet
	if(num_output < 2){pSpline->Output.push_back(pSpline->Control[n]);return;}
    std::vector<VECTOR>* control = &pSpline->Control;

	int* u;

	int output_index;
	GLfloat increment,interval;
	VECTOR calcxyz;

	u = new int[n+t+1];
	compute_intervals(u, n, t);

	increment = (GLfloat) (n-t+2) / (num_output-1);  // how much parameter goes up each time
	interval = 0;

	pSpline->Output.clear();

	for (output_index = 0; output_index < num_output - 1; output_index++)
	{
		compute_point(u, n, t, interval, control, &calcxyz);
		pSpline->Output.push_back(calcxyz);
		interval = interval + increment;  // increment our parameter
	}

	pSpline->Output.push_back((*control)[n]);


	delete [] u;
}

// returns a single point based on the spline start and end times
void GetStartEndTime(SPLINE* pSpline)
{
	double dist = splineLength(*pSpline);
	//m/s = v;
	//m = s*v;
	//s = m/v;
	pSpline->StartTime = 0;
	pSpline->EndTime = (dist/pSpline->Speed)*1000;
	float totaltime = pSpline->EndTime - pSpline->StartTime;
    pSpline->CopyOfStartTime = GetAppTimeMs();
    pSpline->CopyOfEndTime = pSpline->CopyOfStartTime + totaltime;

}
void GetSpeed(SPLINE* pSpline)
{
	double dist = splineLength(*pSpline);

	double e = (pSpline->EndTime - pSpline->StartTime)/1000;
	pSpline->Speed = dist/e;
}

VECTOR bsplinepoint(SPLINE* spline)
{
	int t = spline->Degree+1;
	int n = (int)spline->Control.size()-1;//NumControl;
	std::vector<VECTOR>* control = &spline->Control;

	GLfloat increment;
	VECTOR calcxyz(0,0,0);

	if(n < 0)return calcxyz;	//no control points yet

	GLfloat CurrentTime = GetAppTimeMs();
	GLfloat TotalTime = spline->EndTime - spline->StartTime;
	GLfloat Position;
	GLfloat ActualTime;

	if (CurrentTime <= spline->CopyOfStartTime)
	{
		calcxyz.x = ((*control)[0]).x;
		calcxyz.y = ((*control)[0]).y;
		calcxyz.z = ((*control)[0]).z;
		return calcxyz;
	}
	else if (CurrentTime >= spline->CopyOfEndTime)
	{
		if (spline->Repeat)
		{
			spline->CopyOfStartTime = CurrentTime;
			spline->CopyOfEndTime = CurrentTime + TotalTime;
		}
		calcxyz.x = ((*control)[n]).x;
		calcxyz.y = ((*control)[n]).y;
		calcxyz.z = ((*control)[n]).z;
		return calcxyz;
	}
	else
	{
		ActualTime = CurrentTime - spline->CopyOfStartTime;
		Position = 1 / (TotalTime / ActualTime);
	}
	increment = (n - t + 2) * Position;  // how much parameter goes up each time

	std::vector<int> u(n+t+1);
	compute_intervals(u.data(), n, t);
	compute_point(u.data(), n, t, increment, control, &calcxyz);

	return calcxyz;
}
GLfloat blend(int k, int t, int *u, GLfloat v)  // calculate the blending value
{
	GLfloat value;

	if (t == 1)			// base case for the recursion
	{
		if ((u[k] <= v) && (v < u[k+1]))
			value = 1;
		else
			value = 0;
	}
	else
	{
		if ((u[k+t-1] == u[k]) && (u[k+t] == u[k+1]))         // check for divide by zero
			value = 0;
		else
			if (u[k+t-1] == u[k])           // if a term's denominator is zero,use just the other
				value = (u[k+t] - v) / (u[k+t] - u[k+1]) * blend(k+1, t-1, u, v);
			else
				if (u[k+t]==u[k+1])
					value = (v - u[k]) / (u[k+t-1] - u[k]) * blend(k, t-1, u, v);
				else
					value = (v - u[k]) / (u[k+t-1] - u[k]) * blend(k, t-1, u, v) + (u[k+t] - v) / (u[k+t] - u[k+1]) * blend(k+1, t-1, u, v);
	}
	return value;
}

void compute_intervals(int *u, int n, int t)   // figure out the knots
{
	int j;

	for (j = 0; j <= n+t; j++)
	{
		if (j<t)
			u[j]=0;
		else
			if ((t <= j) && (j <= n))
				u[j] = j-t+1;
			else
				if (j > n)
					u[j] = n-t+2;  // if n-t=-2 then we're screwed, everything goes to 0
	}
}

void compute_point(int *u, int n, int t, GLfloat v, VECTOR *control, VECTOR *output)
{
	int k;
	GLfloat temp;

	// initialize the variables that will hold our outputted point
	output->x=0;
	output->y=0;
	output->z=0;

	for (k = 0; k <= n; k++)
	{
		temp = blend(k,t,u,v);  // same blend is used for each dimension coordinate
		output->x = output->x + (control[k]).x * temp;
		output->y = output->y + (control[k]).y * temp;
		output->z = output->z + (control[k]).z * temp;
	}
}
void compute_point(int *u, int n, int t, GLfloat v, std::vector<VECTOR> *control, VECTOR *output)
{
	int k;
	GLfloat temp;

	// initialize the variables that will hold our outputted point
	output->x=0;
	output->y=0;
	output->z=0;

	for (k = 0; k <=n; k++)
	{
		temp = blend(k,t,u,v);  // same blend is used for each dimension coordinate
		output->x = output->x + ((*control)[k]).x * temp;
		output->y = output->y + ((*control)[k]).y * temp;
		output->z = output->z + ((*control)[k]).z * temp;
	}
}
//{sak} Just investigating this (modified from original)
//DeCasteljau Algorithm
//Hamburg (Germany), the 19th September 1999. Written by Nils Pipenbrinck aka Submissive/Cubic & $eeN
//http://www.cubic.org/~submissive/sourcerer/source.htm
//submissive@cubic.org
// -------------------------------------------------
// simple linear interpolation between two points
// -------------------------------------------------
void splLerp (VECTOR* dest, VECTOR* a,VECTOR *b, GLfloat t)
{
  dest->x = a->x + (b->x - a->x)*t;
  dest->y = a->y + (b->y - a->y)*t;
  dest->z = a->z + (b->z - a->z)*t;
}


//end points are VECTOR a(start point) and VECTOR b(end point)
// --------------------------------------------------------
// evaluate a point on a bezier-curve. t goes from 0 to 1.0
// --------------------------------------------------------
VECTOR splBezier (VECTOR& a,VECTOR& b,VECTOR& c,VECTOR& d, GLfloat t)
{
	VECTOR dest;
  VECTOR ab,bc,cd,abbc,bccd;
  splLerp (&ab, &a,&b,t);           // point between a and b (green)
  splLerp (&bc, &b,&c,t);           // point between b and c (green)
  splLerp (&cd, &c,&d,t);           // point between c and d (green)
  splLerp (&abbc, &ab,&bc,t);       // point between ab and bc (blue)
  splLerp(&bccd, &bc,&cd,t);       // point between bc and cd (blue)
  splLerp (&dest, &abbc,&bccd,t);   // point on the bezier-curve (black)

  return dest;
}


