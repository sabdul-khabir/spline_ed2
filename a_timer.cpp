/*******************************************************************************
Module		:
Description	:
Notes			:
*******************************************************************************/
#include <windows.h>
#include<windowsx.h> 
#include <mmsystem.h> // multi media 
//#pragma hdrstop
#include "herrors.h"
#include "a_timer.h"


enum timertype{NOTIMER,MMTIMER,PERFTIMER};

/*
QueryPerformanceFrequency() freq = 1000 (cycles or ticks) / seconds
1 over freq is time_scale = .001
QueryPerformanceCounter()  count = 1000
fraction of sec is count/freq
	or count * tiimescale
Ships_Position=Ships_Position+(Ships_Speed*Time_Elapsed); //Time_Elasped in fraction of second
																			 //Ships_Speed is in units per second
                                                          //Ships_Position is in units
*/
timertype timerType = NOTIMER;
double timeScale = 0;
DWORD mold_time,mnew_time,mfreq;
DWORD firstCount;
SYSTEMTIME sysTime;

double GetTimeScale(void)
{
	return timeScale;
}
void InitTimer(void)
{

mold_time = mnew_time = 0;

   	{
      	timerType = MMTIMER;
         timeScale = 1.0/1000.0f;
         mfreq = 1000;
         TRACE("Multimedia timer found");
         //Prime timer
         GetElaspedTimeM();
         firstCount = mnew_time;
      }

   GetSystemTime(&sysTime);   
  // #endif
}

void GetTickCountM(DWORD *nowtime)
{
		*nowtime=timeGetTime();
}

DWORD GetTickCountM(void)
{
	return timeGetTime();
}

DWORD GetOldTickCountM(void)
{
	return mold_time;//ticks when GetElaspedTimeM() was last called
}

double GetElaspedTimeM(void)
{
		mnew_time=timeGetTime();

	double Time_Elapsed=	(( (float)mnew_time - (float)mold_time ) * timeScale);
	mold_time=mnew_time;

   return Time_Elapsed;
}