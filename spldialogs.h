#ifndef SPLDIALOGS_H
#define SPLDIALOGS_H

int DoOptionsDialog();
int DoEditPathDialog();
int DoNewPathDialog();
int DoEditPropsDialog();
int DoAboutDialog();
int DoHelpDialog(int whichhelptext);
BOOL DoCommonGetColor(char* wincaption,COLORREF* initcolor);
BOOL OpenSomeFile(char *open_name_buffer);
BOOL SaveAsSomeFile(char *save_file_name);
//Get IO names
BOOL GetOpenPathFilename(char* strOpenBuf);
BOOL GetOpenPropFilename(char* strOpenBuf,char* strExtBuf);
BOOL GetOpenImageFilename(char* strOpenBuf,char* strExtBuf);
BOOL GetSavePathFileName(char* strSaveBuf);
BOOL GetSaveWorkspaceFileName(char* strSaveBuf);
#endif