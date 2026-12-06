#ifndef A_TIMER_H
#define A_TIMER_H

	void InitTimer(void);
	void GetTickCountM(DWORD *nowtime);
	DWORD GetTickCountM(void);
	DWORD GetOldTickCountM(void);
	double GetElaspedTimeM(void);
	double GetTimeScale(void);

#endif	//end SOI_TIMER_H