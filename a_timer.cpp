/*******************************************************************************
Module		: a_timer
Description	: Frame timing based on the high-resolution performance counter
Notes		: Replaces the multimedia timer (timeGetTime), whose default
			  resolution on current Windows versions is about 15.6 ms.
*******************************************************************************/
#include <windows.h>
#include "herrors.h"
#include "a_timer.h"

/*
QueryPerformanceFrequency() freq = counts per second
fraction of sec is count/freq
	or count * timeScale
Ships_Position=Ships_Position+(Ships_Speed*Time_Elapsed); //Time_Elasped in fraction of second
																			 //Ships_Speed is in units per second
                                                          //Ships_Position is in units
*/
static double s_timeScale = 0;		//seconds per counter tick
static LONGLONG s_oldCount = 0;		//counter value when GetElaspedTimeM() was last called
static ULONGLONG s_appStartTick = 0;	//GetTickCount64() at ResetAppTime()

static LONGLONG QueryCounter(void)
{
	LARGE_INTEGER now;
	QueryPerformanceCounter(&now);
	return now.QuadPart;
}

double GetTimeScale(void)
{
	return s_timeScale;
}
void InitTimer(void)
{
	LARGE_INTEGER freq;
	QueryPerformanceFrequency(&freq);	//always succeeds on Windows XP and later
	s_timeScale = 1.0 / (double)freq.QuadPart;
	s_oldCount = QueryCounter();
	TRACE("Performance counter timer, %lld ticks per second", freq.QuadPart);
}

void GetTickCountM(DWORD *nowtime)
{
	*nowtime = GetTickCountM();
}

DWORD GetTickCountM(void)
{
	return (DWORD)GetTickCount64();
}

DWORD GetOldTickCountM(void)
{
	//milliseconds value of the counter when GetElaspedTimeM() was last called
	return (DWORD)(s_oldCount * s_timeScale * 1000.0);
}

double GetElaspedTimeM(void)
{
	LONGLONG now = QueryCounter();
	double Time_Elapsed = (double)(now - s_oldCount) * s_timeScale;
	s_oldCount = now;

	return Time_Elapsed;
}

void ResetAppTime(void)
{
	s_appStartTick = GetTickCount64();
}

float GetAppTimeMs(void)
{
	return (float)(GetTickCount64() - s_appStartTick);
}
