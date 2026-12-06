#include <stdio.h>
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

int TRACE(char *szError,...)
{
    char                        szBuff[128];
    va_list                     vl;

    if(g_hDebug == NULL)return 1;
    va_start(vl, szError);
    vsprintf(szBuff, szError, vl);
    if(g_cErrorLevel > 0)
    	{
      //write error to file
      	fprintf(g_hDebug,"%s\n",szBuff);
    //use szBuff to write message to file
    	}
    else
    	{
      	fprintf(g_hDebug,"INFO: %s\n",szBuff);
      }//end if g_cErrorLevel > 0

    va_end(vl);
    fflush(g_hDebug);
    return 0;
}
//Same as above but no newline is appended to the string
int TRACERAW(char *szError,...)
{
    char                        szBuff[128];
    va_list                     vl;

    if(g_hDebug == NULL)return 1;
    va_start(vl, szError);
    vsprintf(szBuff, szError, vl);
    if(g_cErrorLevel > 0)
    	{
      //write error to file
      	fprintf(g_hDebug,"%s",szBuff);
    //use szBuff to write message to file
    	}
    else
    	{
      	fprintf(g_hDebug,"INFO: %s",szBuff);
      }//end if g_cErrorLevel > 0

    va_end(vl);
    fflush(g_hDebug);
    return 0;
}
int InitDebugFile(void)
{
	g_hDebug = fopen(DEBUG_FILE_NAME,"wt");
   if(g_hDebug == NULL)printf(DEBUG_FILE_ERROR);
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

