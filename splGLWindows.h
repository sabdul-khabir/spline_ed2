#ifndef SPLGLWINDOWS_H
#define SPLGLWINDOWS_H

void splResetChildStruct(void);
void splFreeChild(CHILD* pChild);
CHILD* splMatchChildHandle(HWND hMatch);
CHILD* splCreateNewChild(int iType);
BOOL splRegisterGLChildren(HINSTANCE hInst);


#endif