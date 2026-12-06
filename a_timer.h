#ifndef A_TIMER_H
#define A_TIMER_H

#include <windows.h>

	void InitTimer(void);
	void GetTickCountM(DWORD *nowtime);
	DWORD GetTickCountM(void);
	DWORD GetOldTickCountM(void);
	double GetElaspedTimeM(void);	//seconds since the previous call
	double GetTimeScale(void);

	//Spline animation clock. Times are kept relative to the start of the program so
	//they stay small enough for float precision (raw GetTickCount() values do not).
	void ResetAppTime(void);
	float GetAppTimeMs(void);		//milliseconds since ResetAppTime()

#endif	//end SOI_TIMER_H
