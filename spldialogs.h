#ifndef SPLDIALOGS_H
#define SPLDIALOGS_H

int DoOptionsDialog();
int DoEditPathDialog();
int DoNewPathDialog();
int DoEditPropsDialog();
int DoAboutDialog();
int DoHelpDialog(int whichhelptext);
BOOL DoCommonGetColor(const char* wincaption,COLORREF* initcolor);
//Get IO names
//File name buffers must hold _MAX_PATH characters; extension buffers SPL_EXT_BUFFER characters.
#define SPL_EXT_BUFFER 8
BOOL GetOpenPathFilename(char* strOpenBuf);
BOOL GetOpenPropFilename(char* strOpenBuf,char* strExtBuf);
BOOL GetOpenImageFilename(char* strOpenBuf,char* strExtBuf);
BOOL GetSavePathFileName(char* strSaveBuf);
BOOL GetSaveWorkspaceFileName(char* strSaveBuf);
#endif