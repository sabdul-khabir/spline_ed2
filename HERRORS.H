#ifndef HERRORS_H
#define HERRORS_H
#include <stdarg.h>

#ifdef __cplusplus 
extern "C" {
#endif
int TRACE(char *szError,...);
int TRACERAW(char *szError,...);
int InitDebugFile(void);
void CloseDebugFile(void);
void SetErrorLevel(int errorlevel);
#ifdef __cplusplus
}
#endif

#endif