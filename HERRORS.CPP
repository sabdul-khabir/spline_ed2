#include <stdio.h>
#include <share.h>	//_fsopen sharing modes
#include <stdlib.h>
#include <stdarg.h>
#include "herrors.h"

#define _SPLINE_ED_ 1

#ifdef _SPLINE_ED_
#define DEBUG_FILE_NAME  "splinetst.txt"
#define DEBUG_FILE_ERROR "Unable to create a debug file for spline app"
#define DEBUG_FILE_INIT "----Spline Editor DEBUG FILE-%s %s\n\n\n"
#define DEBUG_FILE_CLOSE "\n\n\n------END OF Spline Editor DEBUG FILE-------\n\n\n"
#endif

static FILE *g_hDebug = NULL;
static int g_cErrorLevel = 1;//hardcoded

// Writes one formatted message to the debug file; long messages are truncated, not overrun.
static int WriteTrace(const char *szError, va_list vl, const char *newline)
{
    char szBuff[512];

    if(g_hDebug == NULL)return 1;
    vsnprintf(szBuff, sizeof(szBuff), szError, vl);
    if(g_cErrorLevel > 0)
        fprintf(g_hDebug,"%s%s",szBuff,newline);
    else
        fprintf(g_hDebug,"INFO: %s%s",szBuff,newline);

    fflush(g_hDebug);
    return 0;
}

int TRACE(const char *szError,...)
{
    va_list vl;
    va_start(vl, szError);
    int res = WriteTrace(szError, vl, "\n");
    va_end(vl);
    return res;
}
//Same as above but no newline is appended to the string
int TRACERAW(const char *szError,...)
{
    va_list vl;
    va_start(vl, szError);
    int res = WriteTrace(szError, vl, "");
    va_end(vl);
    return res;
}
int InitDebugFile(void)
{
	if((g_hDebug = _fsopen(DEBUG_FILE_NAME, "wt", _SH_DENYWR)) == NULL)
	{
		g_hDebug = NULL;
		printf(DEBUG_FILE_ERROR);
		return 1;
	}
	fprintf(g_hDebug,DEBUG_FILE_INIT,__DATE__,__TIME__);
	return 0;
}
void CloseDebugFile(void)
{
	if(g_hDebug!=NULL){
	fprintf(g_hDebug,DEBUG_FILE_CLOSE);
	fflush(g_hDebug);
	fclose(g_hDebug);
	g_hDebug = NULL;
	}
}

void SetErrorLevel(int errorlevel)
{
	g_cErrorLevel = errorlevel;
}
