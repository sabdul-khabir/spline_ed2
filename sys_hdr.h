#ifndef SYS_HDR_SOI_H
#define SYS_HDR_SOI_H

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif	//end WIN32_LEAN_AND_MEAN

//#define INITGUID //<--alternatively we could include dxguid.lib (or simular name)

#include <windows.h>
#include <windowsx.h> //32 bit
#include <mmsystem.h> // multi media
#include <stdlib.h> 	//strings
#include <stdio.h>	//gotta have it (files etc)
#include <stdarg.h>
#include <math.h>
#include <float.h>
#include <string.h>
#include <limits.h>
//#include <iostream.h>
#include <conio.h>
#include <ctype.h>
//#include <dir.h>
//
//#include <except.h>  //for xallox
#if defined(BI_PLAT_WIN16)
#include <ver.h>
#endif
//#include <values.h>
#include <dos.h>
//
#endif	//end SYS_HDR_SOI_H