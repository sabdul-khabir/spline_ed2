// spline_ed2.cpp : Defines the entry point for the application.
//
#include <windows.h>
#include <mmsystem.h>
#include <commctrl.h>
#include <gl\gl.h>
#include <gl\glu.h>
#include <math.h>
#include <stdio.h>
#include <objbase.h>
#include "sglobals.h"
#pragma warning( disable : 4244 ) //conversion from 'double' to 'float', possible loss of data
#pragma warning( disable : 4305 ) //truncation from 'const double' to 'float'
#pragma warning( once : 4800 ) //'unsigned int' : forcing value to bool 'true' or 'false' (performance warning)
#include "resource.h"
#include "resource.rh"
#include "herrors.h"
#include "splglwindows.h"
#include "splogl.h"
#include "spldialogs.h"
#include "common3d.h"
#include "splgeneral.h"
#include "a_timer.h"
#include "imageload.h"

// Use version 6 of the common controls (current Windows visual styles).
#pragma comment(linker, "/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")

LRESULT CALLBACK WndProc(HWND hWnd, UINT uMessage, WPARAM wParam, LPARAM lParam);
void ProcessInput(int ind);
void splAddWindowDecorations(HWND hWnd);
t3DModel* g_pSkyDome=NULL;
t3DModel* g_pSkyBox=NULL;
GLuint g_SkyTexture = 0x0;
char g_SkyName[_MAX_PATH];//
double gElapsed = 0;
BOOL g_bDropPoints = FALSE;
GLfloat g_fRoll = 0.0f;//
GLfloat g_fDistTime;//
extern void UprightCam(void);

//
void UpdateMainMenu(void)
{
HMENU hMenu;

          hMenu = GetMenu(g_hMainWindow);
		//Handles toolbar at the same time
	if(SplineList.GetNumObjs() > 0)
	{

		EnableMenuItem(hMenu,ID_EDIT_EDITPATH,MF_BYCOMMAND|MF_ENABLED	);
		SendMessage(g_hToolBar,TB_SETSTATE,(WPARAM) ID_EDITPATH,(LPARAM) MAKELONG(TBSTATE_ENABLED	, 0));

		EnableMenuItem(hMenu,ID_EDIT_DELETEPATH,MF_BYCOMMAND|MF_ENABLED	);
		SendMessage(g_hToolBar,TB_SETSTATE,(WPARAM) ID_DELETEPATH,(LPARAM) MAKELONG(TBSTATE_ENABLED	, 0));
		//
	SendMessage(g_hToolBar,TB_SETSTATE,(WPARAM) 103,(LPARAM) MAKELONG(TBSTATE_ENABLED, 0));

		//tool
		if((currentSpline-1)>=0)
		{
			//enable previous
			SendMessage(g_hToolBar,TB_SETSTATE,(WPARAM) ID_PREVIOUSPATH,(LPARAM) MAKELONG(TBSTATE_ENABLED	, 0));
		}
		else
		{
			//disable previous
	SendMessage(g_hToolBar,TB_SETSTATE,(WPARAM) ID_PREVIOUSPATH,(LPARAM) MAKELONG(TBSTATE_INDETERMINATE, 0));

		}
		if((currentSpline+1)<SplineList.GetNumObjs())
		{
			//enable next
			SendMessage(g_hToolBar,TB_SETSTATE,(WPARAM) ID_NEXTPATH,(LPARAM) MAKELONG(TBSTATE_ENABLED	, 0));

		}
		else
		{
			//disable next
	SendMessage(g_hToolBar,TB_SETSTATE,(WPARAM) ID_NEXTPATH,(LPARAM) MAKELONG(TBSTATE_INDETERMINATE, 0));

		}
	}
	else
	{
		//Disable delete path(tool),edit path(tool)
		EnableMenuItem(hMenu,ID_EDIT_EDITPATH,MF_BYCOMMAND|MF_GRAYED);
		SendMessage(g_hToolBar,TB_SETSTATE,(WPARAM) ID_EDITPATH,(LPARAM) MAKELONG(TBSTATE_INDETERMINATE, 0));

		EnableMenuItem(hMenu,ID_EDIT_DELETEPATH,MF_BYCOMMAND|MF_GRAYED);
		SendMessage(g_hToolBar,TB_SETSTATE,(WPARAM) ID_DELETEPATH,(LPARAM) MAKELONG(TBSTATE_INDETERMINATE, 0));

		//next and prev(tool)
		//disable prev
	SendMessage(g_hToolBar,TB_SETSTATE,(WPARAM) ID_PREVIOUSPATH,(LPARAM) MAKELONG(TBSTATE_INDETERMINATE, 0));
			//disable next
	SendMessage(g_hToolBar,TB_SETSTATE,(WPARAM) ID_NEXTPATH,(LPARAM) MAKELONG(TBSTATE_INDETERMINATE, 0));

	SendMessage(g_hToolBar,TB_SETSTATE,(WPARAM) 103,(LPARAM) MAKELONG(TBSTATE_INDETERMINATE, 0));


	}

/***************************/
	//MENU CHECK STUFF
					CheckMenuItem(hMenu ,ID_CAMMODE_AIRPLANE,MF_UNCHECKED);
					CheckMenuItem(hMenu ,ID_CAMMODE_LOOK,MF_UNCHECKED);
					CheckMenuItem(hMenu ,ID_CAMMODE_FOLLOW,MF_UNCHECKED);
					CheckMenuItem(hMenu ,ID_CAMMODE_FREE,MF_UNCHECKED);
					switch(cameraMode){
					case CAM_FREE:
						CheckMenuItem(hMenu ,ID_CAMMODE_FREE,MF_CHECKED	);
						g_bDropPoints = FALSE;
						break;
					case CAM_FOLLOW:
						CheckMenuItem(hMenu ,ID_CAMMODE_FOLLOW,MF_CHECKED	);
						g_bDropPoints = FALSE;
						break;
					case CAM_LOOK:
						CheckMenuItem(hMenu ,ID_CAMMODE_LOOK,MF_CHECKED	);
						g_bDropPoints = FALSE;
						break;
					case CAM_AIRPLANE:
						CheckMenuItem(hMenu ,ID_CAMMODE_AIRPLANE,MF_CHECKED);
						break;
					default:
						TRACE("In UpdateMainMenu(), INVALID CURRENT CAMERA");
						cameraMode = CAM_FREE;
						break;
					}
}
//

//
int APIENTRY WinMain(_In_ HINSTANCE hInstance,
                     _In_opt_ HINSTANCE hPrevInstance,
                     _In_ LPSTR     lpCmdLine,
                     _In_ int       nCmdShow)
{
    MSG Msg = {};
    WNDCLASSEX wc;

	InitDebugFile();

	// COM is needed by the Windows Imaging Component (texture loading) and the common dialogs
	HRESULT hrCom = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);

    g_hInst = hInstance;
    GetWindowRect(GetDesktopWindow(), &screen);

	INITCOMMONCONTROLSEX icc;
	icc.dwSize = sizeof(icc);
	icc.dwICC = ICC_BAR_CLASSES | ICC_UPDOWN_CLASS | ICC_STANDARD_CLASSES;	// toolbar, status bar, spinners
	InitCommonControlsEx(&icc);

	// The directory holding the executable (and its data files), with a trailing backslash
	{
		char exePath[MAX_PATH];
		DWORD len = GetModuleFileName(NULL, exePath, MAX_PATH);
		char* lastSlash = (len > 0 && len < MAX_PATH) ? strrchr(exePath, '\\') : NULL;
		if(lastSlash)
		{
			lastSlash[1] = '\0';
			strcpy_s(AppDirectory, exePath);
		}
		else
			GetCurrentDirectory(MAX_PATH, AppDirectory);
	}


	// Register child window classes
	splRegisterGLChildren(hInstance);

    // Register the frame window
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WndProc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = hInstance;
    wc.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_ICON_QUESTION));
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_3DSHADOW+1);
    wc.lpszMenuName = MAKEINTRESOURCE(IDR_MENU1);
    wc.lpszClassName = g_szMainClassName;
    wc.hIconSm = (HICON)LoadImage(hInstance, MAKEINTRESOURCE(IDI_ICON_QUESTION), IMAGE_ICON,
                                  GetSystemMetrics(SM_CXSMICON), GetSystemMetrics(SM_CYSMICON), LR_DEFAULTCOLOR);

    if(!RegisterClassEx(&wc))
    {
        MessageBox(0, "Failed to register the main window.", "Error",
        MB_ICONEXCLAMATION | MB_OK);
        return -1;
    }

	//create a main window
    g_hMainWindow = CreateWindowEx(0, g_szMainClassName, "Al's Spline Editor",
    WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN | WS_MAXIMIZE,
    CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
    NULL, NULL, hInstance, NULL);

	//Retrieve a rendering context
	splInitOGLContext();

	//Do OpenGL Initialization (textures,materials,etc)
	splInitOGL(screen.right - screen.left,screen.bottom - screen.top);

	//Begin other initiations
    ShowWindow(g_hMainWindow, SW_SHOW);
	MoveWindow(g_hMainWindow,0,0,screen.right,screen.bottom,FALSE);//fullscreen at startup
    UpdateWindow(g_hMainWindow);
    SetFocus(g_hMainWindow);
	UpdateMainMenu();

     // Create four windows on startup
	SendMessage(g_hMainWindow, WM_COMMAND, IDC_NEWFRONT, 0);
	SendMessage(g_hMainWindow, WM_COMMAND, IDC_NEWTOP, 0);
	SendMessage(g_hMainWindow, WM_COMMAND, IDC_NEWLEFT, 0);
	SendMessage(g_hMainWindow, WM_COMMAND, IDC_NEW3D, 0);
	SendMessage(g_hMainWindow, WM_COMMAND, CM_TILEV, 0);

	//
	InitTimer();
   //frame counter vars
   DWORD dwFrameCount = 0;
   double ecount;
  //
  	gElapsed =  GetElaspedTimeM();
  	ecount = 0;
   //
   fps = 0;
   //
			//
	//begin THE loop
	bool bQuit = false;
	while (!bQuit)
	{
        while(PeekMessage(&Msg, NULL, 0, 0, PM_REMOVE))
        {
            if (WM_QUIT == Msg.message)
            {
                bQuit = true;
                break;
            }
            if(!TranslateMDISysAccel(g_hMDIClient, &Msg))
            {
                TranslateMessage(&Msg);
                DispatchMessage(&Msg);
            }
        }
		if(bQuit)break;
		//Update windows etc..
		int iLoop;
		if(g_iNumChild)
		{
		for(iLoop = 0;iLoop < g_iMaxChild;iLoop++)
		{
			if(g_child[iLoop].bActive&&!IsIconic(g_child[iLoop].hWnd))
			{
				//Render Scene
				g_child[iLoop].DrawScene();
				//Process Input
				ProcessInput(iLoop);

			}
		}
		//
				gElapsed =  GetElaspedTimeM();
               dwFrameCount++;
               ecount+=gElapsed*1000.0f;

               if(ecount >= 1000.0f)//averages out peaks and valleys
               {
               	fps = (double)dwFrameCount;
                  dwFrameCount = 0;
               	ecount = 0;
               }
		//
		}

	}//

	//OpenGL resources were released in WM_DESTROY (splShutdownOGL) while the context still existed
	SplineList.DeleteObjList();//these are cleared in the destructor but do it explicitly
	ShutdownImageLoader();
	if(SUCCEEDED(hrCom))
		CoUninitialize();
	return (int)Msg.wParam;
}

#define IDC_CAM_MODE_TEXT			100
#define IDC_CAM_MODE_TOGGLE			101
#define IDC_TARGET_SPLINE_TEXT		102
#define IDC_TARGET_SPLINE_TOGGLE	103	/*used up above*/
#define IDC_CUR_PATH_TEXT			104
#define IDC_TOOLBARID				200

TBBUTTON toolbb[13]={
{0,ID_NEW_PROJECT	,TBSTATE_ENABLED,TBSTYLE_BUTTON,0,0 },
{1,ID_FILE_OPENPATH	,TBSTATE_ENABLED,TBSTYLE_BUTTON,0,1  },
{2,ID_SAVEPATH		,TBSTATE_ENABLED,TBSTYLE_BUTTON,0,2  },
{0,0,TBSTATE_ENABLED,TBSTYLE_SEP,0,0  },
{3,ID_ADDPATH		,TBSTATE_ENABLED,TBSTYLE_BUTTON,0,3  },
{4,ID_DELETEPATH	,TBSTATE_ENABLED,TBSTYLE_BUTTON,0,4  },
{0,0,TBSTATE_ENABLED,TBSTYLE_SEP,0,0  },
{5,ID_PREVIOUSPATH	,TBSTATE_ENABLED,TBSTYLE_BUTTON,0,5  },
{6,ID_NEXTPATH		,TBSTATE_ENABLED,TBSTYLE_BUTTON,0,6  },
{0,0,TBSTATE_ENABLED,TBSTYLE_SEP,0,0  },
{7,ID_EDITPATH		,TBSTATE_ENABLED,TBSTYLE_BUTTON,0,7  },
{8,ID_OPTIONS		,TBSTATE_ENABLED,TBSTYLE_BUTTON,0,8  },
{0,0,TBSTATE_ENABLED,TBSTYLE_SEP,0,0  }
};

//text camera mode
//button toggle look follow free airplace
//text Target	//enabled only in camera follow mode
//button interates all splines
//text current spline number
void splAddWindowDecorations(HWND hWnd)
{
HWND hButton;
//int value;

//TODO: Standard size of toolbar buttons is 24x24 on WinXP
            //Create a toolbar
		g_hToolBar = CreateWindowEx(0, TOOLBARCLASSNAME, NULL,
           WS_CHILD | WS_VISIBLE, 0, 0, 0, 0,
            hWnd, (HMENU)IDC_TOOLBARID, g_hInst, NULL);

//For compatibility
		SendMessage(g_hToolBar, TB_BUTTONSTRUCTSIZE, (WPARAM)sizeof(TBBUTTON), 0);

//Set buttom image size
		SendMessage(g_hToolBar,TB_SETBITMAPSIZE ,(WPARAM)0,(LPARAM) MAKELONG(20, 20));

//Add bitmap to the toolbar
TBADDBITMAP tbbm;

		tbbm.hInst = g_hInst;
		tbbm.nID = IDR_TOOLBAR1;

		SendMessage(g_hToolBar,TB_ADDBITMAP,(WPARAM) 9,(LPARAM) (LPTBADDBITMAP) &tbbm);

//Set button size
		SendMessage(g_hToolBar,TB_SETBUTTONSIZE,(WPARAM)0,(LPARAM) MAKELONG(20, 20));

//Add an array of buttons
		SendMessage(g_hToolBar, TB_ADDBUTTONS, (WPARAM) 13, (LPARAM) (LPTBBUTTON) &toolbb);

//Create ownerdrawn buttons
            hButton = CreateWindowEx(0, "BUTTON", NULL,
            BS_OWNERDRAW | WS_CHILD | WS_VISIBLE, 279, 2, 56, 26,
            g_hToolBar, (HMENU)IDC_CAM_MODE_TEXT, g_hInst, NULL);

            hButton = CreateWindowEx(0, "BUTTON", NULL,
            BS_OWNERDRAW | WS_CHILD | WS_VISIBLE, 341, 2, 56, 26,
            g_hToolBar, (HMENU)IDC_CAM_MODE_TOGGLE, g_hInst, NULL);

            hButton = CreateWindowEx(0, "BUTTON", NULL,
            BS_OWNERDRAW | WS_CHILD | WS_VISIBLE, 403, 2, 56, 26,
            g_hToolBar, (HMENU)IDC_TARGET_SPLINE_TEXT, g_hInst, NULL);

            hButton = CreateWindowEx(0, "BUTTON", NULL,
            BS_OWNERDRAW | WS_CHILD | WS_VISIBLE, 465, 2, 56, 26,
            g_hToolBar, (HMENU)IDC_TARGET_SPLINE_TOGGLE, g_hInst, NULL);

            hButton = CreateWindowEx(0, "BUTTON", NULL,
            BS_OWNERDRAW | WS_CHILD | WS_VISIBLE, 527, 2, 56, 26,
            g_hToolBar, (HMENU)IDC_CUR_PATH_TEXT, g_hInst, NULL);


//Autosize OK
	SendMessage(g_hToolBar,TB_AUTOSIZE,(WPARAM) 0,(LPARAM)0);

//Place the owner-drawn controls just after the last toolbar item. Button sizes differ
//between common-controls versions and DPI settings, so measure instead of hard-coding.
	{
		RECT rcLast;
		int x = 279, y = 2, h = 26;		//original layout, used if the measurement fails
		if(SendMessage(g_hToolBar, TB_GETITEMRECT, (WPARAM)(13-1), (LPARAM)&rcLast))
		{
			x = rcLast.right + 4;
			y = rcLast.top;
			h = rcLast.bottom - rcLast.top;
		}
		const int ids[5] = {IDC_CAM_MODE_TEXT, IDC_CAM_MODE_TOGGLE, IDC_TARGET_SPLINE_TEXT, IDC_TARGET_SPLINE_TOGGLE, IDC_CUR_PATH_TEXT};
		for(int i = 0; i < 5; i++)
			SetWindowPos(GetDlgItem(g_hToolBar, ids[i]), NULL, x + i*62, y, 56, h, SWP_NOZORDER|SWP_NOACTIVATE);
	}

//Show toolbar
	ShowWindow(g_hToolBar,SW_SHOW);

//Create status bar
	g_hStatusBar = CreateWindowEx(0, STATUSCLASSNAME, "Al's Spline Editor *",
    WS_CHILD|WS_VISIBLE|SBARS_SIZEGRIP,
    0, 0, 0, 0,
    hWnd, (HMENU)(INT_PTR)ID_STATUSBAR, g_hInst, NULL);

  if(NULL == g_hStatusBar)TRACE("FAILED TO CREATE STATUS BAR");
     //Create the MDI Client window
     CLIENTCREATESTRUCT ccs;

     // Find window menu where children will be listed
     ccs.hWindowMenu = (HMENU)GetSubMenu(GetMenu(hWnd), 5);
     ccs.idFirstChild = ID_MDI_FIRSTCHILD;

     g_hMDIClient = CreateWindowEx(WS_EX_CLIENTEDGE, "MDICLIENT", NULL,
     WS_CHILD | WS_CLIPCHILDREN | WS_CLIPSIBLINGS,
     CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
      hWnd, (HMENU)ID_MDI_CLIENT, g_hInst, (LPVOID)&ccs);

	if(NULL == g_hMDIClient)TRACE("FAILED TO CREATE CLIENT FRAME WINDOW");

	//Show it (could also specify WS_VISIBLE flag)
	ShowWindow(g_hMDIClient,SW_SHOW);
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT uMessage, WPARAM wParam, LPARAM lParam)
{
    switch(uMessage)
    {
        case WM_DRAWITEM:
        {
				LPDRAWITEMSTRUCT lpdis = (DRAWITEMSTRUCT*)lParam;// item-drawing information
				UINT idCtl = (UINT) wParam;             // control identifier
				char text[64];

//return TRUE if we process this
//the itemAction member of the DRAWITEMSTRUCT structure specifies the drawing operation that an application should perform.
				spline = SplineList.GetNthObj(currentSpline);
//TODO: Use DrawText() instead of ExTextOut to easily center strings
if(lpdis->CtlType==ODT_BUTTON)
{

	{
		switch(idCtl){
		case IDC_CAM_MODE_TEXT:
	ExtTextOut(lpdis->hDC,lpdis->rcItem.left+3,lpdis->rcItem.top,ETO_CLIPPED|ETO_OPAQUE,&lpdis->rcItem,"C-Mode",6,NULL);
	DrawEdge(lpdis->hDC,&lpdis->rcItem,EDGE_ETCHED,BF_RECT);
		break;
		case IDC_CAM_MODE_TOGGLE:
            text[0] = '\0';
            if (cameraMode == CAM_FREE)
                strcpy_s(text, "Free");
            else if (cameraMode == CAM_FOLLOW)
            {
                //MainRect.left = 192;	[SAK]?
                strcpy_s(text, "Follow");
            }
            else if(cameraMode == CAM_LOOK)
            {
                strcpy_s(text, "Look");
            }
			else if(cameraMode == CAM_AIRPLANE)
				strcpy_s(text,"Airplane");

ExtTextOut(lpdis->hDC,lpdis->rcItem.left+3,lpdis->rcItem.top,ETO_CLIPPED|ETO_OPAQUE,&lpdis->rcItem,text,(UINT)strlen(text),NULL);
                DrawEdge(lpdis->hDC, &lpdis->rcItem,
                    (lpdis->itemState & ODS_SELECTED ?
                    EDGE_SUNKEN : EDGE_RAISED ), BF_RECT);
		break;
		case IDC_TARGET_SPLINE_TEXT:
ExtTextOut(lpdis->hDC,lpdis->rcItem.left+3,lpdis->rcItem.top,ETO_CLIPPED|ETO_OPAQUE,&lpdis->rcItem,"T-Path",6,NULL);
DrawEdge(lpdis->hDC,&lpdis->rcItem,EDGE_ETCHED,BF_RECT);
		break;
		case IDC_TARGET_SPLINE_TOGGLE:
                spline = SplineList.Get(lookAtPath);
                sprintf_s(text, "%d", lookAtPath);
//                GetTextExtentPoint32(lpdis->hDC, text, strlen(text), &size);
                SetTextColor(lpdis->hDC, RGB(0, 0, 0));

				if(spline){
					SetBkColor(lpdis->hDC, RGB(spline->Red * 255, spline->Green * 255, spline->Blue *255));
				}
				else
					SetBkColor(lpdis->hDC,RGB(0,255,0));

	ExtTextOut(lpdis->hDC,lpdis->rcItem.left+3,lpdis->rcItem.top,ETO_CLIPPED|ETO_OPAQUE,&lpdis->rcItem,text,(UINT)strlen(text),NULL);
                DrawEdge(lpdis->hDC, &lpdis->rcItem,
                    (lpdis->itemState & ODS_SELECTED ?
                    EDGE_SUNKEN : EDGE_RAISED ), BF_RECT);
		break;
		case IDC_CUR_PATH_TEXT:
			sprintf_s(text,"Cur:%i",currentSpline);
				if(spline)
					SetBkColor(lpdis->hDC, RGB(spline->Red * 255, spline->Green * 255, spline->Blue *255));

	ExtTextOut(lpdis->hDC,lpdis->rcItem.left+3,lpdis->rcItem.top,ETO_CLIPPED|ETO_OPAQUE,&lpdis->rcItem,text,(UINT)strlen(text),NULL);
	DrawEdge(lpdis->hDC,&lpdis->rcItem,EDGE_BUMP	,BF_RECT);
		break;
		default:
			break;
		}//end switch
	}

}

        }
        return TRUE;

        case WM_CREATE:
        {
			splAddWindowDecorations(hWnd);
        }

        case WM_SIZE:
        {
            RECT rectClient, rectStatus, rectTool;
            UINT uToolHeight, uStatusHeight, uClientAlreaHeight;
            SendMessage(g_hToolBar, TB_AUTOSIZE, 0, 0);
            SendMessage(g_hStatusBar, WM_SIZE, 0, 0);
            GetClientRect(hWnd, &rectClient);
            GetWindowRect(g_hStatusBar, &rectStatus);
            GetWindowRect(g_hToolBar, &rectTool);
            uToolHeight = rectTool.bottom - rectTool.top;
            uStatusHeight = rectStatus.bottom - rectStatus.top;
            uClientAlreaHeight = rectClient.bottom;
            MoveWindow(g_hMDIClient, 0, uToolHeight, rectClient.right,uClientAlreaHeight - uStatusHeight - uToolHeight, TRUE);
        }
        break;

        case WM_COMMAND:
        {

            switch(LOWORD(wParam))
            {
				//New Project
			case ID_NEW_PROJECT://both toolbar and menu
				if(SplineList.GetNumObjs()>0)
				{
					if(IDNO == MessageBox(hWnd,"Current work will be erased if you continue.\n\xBF" "Continue?","Warning",MB_YESNO|MB_ICONWARNING))
						return TRUE;
				}
				//
				SplineList.DeleteObjList();
				currentSpline = lookAtPath = -1;
				cameraMode = CAM_FREE;
				SplineFileName[0]= '\0';
				PropList.DeleteObjList();
				ResetOptions();

				UpdateMainMenu();
				InvalidateRect(g_hToolBar, 0, 0);
				//
				return TRUE;

			case ID_EDITPATH:	//from toolbar
			case  ID_EDIT_EDITPATH://from menu
				//bring up dialog
				DoEditPathDialog();
			return TRUE;

			case IDC_OPTIONS://PARAM:
			case ID_OPTIONS://CM_EDIT_PARAM: for toolbar
				//bring up dialog
				DoOptionsDialog();
            return TRUE;

                case ID_FILE_OPENPATH:
                {
					MOpenPath();

                }
                return TRUE;

                case ID_SAVEPATH://FILE_SAVE:
                {
					MSavePath();
                }
                return TRUE;

                case ID_FILE_SAVEAS://CM_FILE_SAVEAS:
                {
					MSaveAsPath();
                 }
                return TRUE;
				case ID_SENERY_LOADPROP:	//from menu
					MLoadProp();
					return TRUE;
				case ID_SENERY_REMOVEPROP:
						DoEditPropsDialog();
					return TRUE;
				case ID_SCENERY_EDITPROP:
						DoEditPropsDialog();
					return TRUE;
				case ID_SCENERY_SKYTEXTURE://change skytexture (if any)
					MChangeSkyTexture();
					return TRUE;
				case ID_CAMMODE_LOOK:
					cameraMode = CAM_LOOK;
					UpdateMainMenu();
                    InvalidateRect(g_hToolBar, 0, 0);
					return TRUE;
				case ID_CAMMODE_FOLLOW:
					cameraMode = CAM_FOLLOW;
					UpdateMainMenu();
                    InvalidateRect(g_hToolBar, 0, 0);
					return TRUE;
				case ID_CAMMODE_FREE:
					cameraMode = CAM_FREE;
					UpdateMainMenu();
                    InvalidateRect(g_hToolBar, 0, 0);
					return TRUE;
				case ID_CAMMODE_AIRPLANE:
					cameraMode = CAM_AIRPLANE;
					UpdateMainMenu();
                    InvalidateRect(g_hToolBar, 0, 0);
					return TRUE;
				case ID_PREVIOUSPATH://Make the previous path current
					if((currentSpline-1)>=0)
						currentSpline--;
					else
						currentSpline = (SplineList.GetNumObjs()-1);//wrap

					UpdateMainMenu();
                    InvalidateRect(g_hToolBar, 0, 0);
                    SetFocus(hWnd);

					return TRUE;
				case ID_NEXTPATH:	//Make the next path current
				     if (currentSpline < (SplineList.GetNumObjs()-1))
                        currentSpline++;
                    else
                        currentSpline = 0;//wrap-around behavior

					UpdateMainMenu();
                    InvalidateRect(g_hToolBar, 0, 0);
                    SetFocus(hWnd);
					return TRUE;

                case IDC_TARGET_SPLINE_TOGGLE://IDC_COLOR2: from toolbar
                {
					if(SplineList.GetNumObjs()>0){
                    if (lookAtPath < SplineList.GetNumObjs() - 1)
                        lookAtPath++;
                    else
                        lookAtPath = 0;
                    InvalidateRect(g_hToolBar, 0, 0);
                    SetFocus(hWnd);
					}
                }
                break;

                case IDC_CAM_MODE_TOGGLE://IDC_CAMERA:
                {
                    if (cameraMode < (4-1))
                        cameraMode++;
                    else
                        cameraMode = 0;

					UpdateMainMenu();
                    InvalidateRect(g_hToolBar, 0, 0);
                    SetFocus(hWnd);
                }
                return TRUE;

                case ID_EDIT_NEWPATH://add path from menu
					//bring up dialog
					DoNewPathDialog();
					return TRUE;
                case ID_ADDPATH://add path from toolbar
                {
                    if (SplineList.GetNumObjs() < SPL_MAXSPLINES)
                    {
						AddSpline(TPATH_SPLINE,7,true);
                        InvalidateRect(g_hToolBar, 0, 0);
                    }
                    UpdateMainMenu();
                    SetFocus(hWnd);
                }
                return TRUE;

                case ID_EDIT_DELETEPATH://IDC_DELETE://delete a path from the menu
					//bring up menu
					DoEditPathDialog();
					return TRUE;
                case ID_DELETEPATH://CM_EDIT_DELETE://delete current path from toolbar
                {

					DeleteNthSpline(currentSpline);
                    UpdateMainMenu();
					InvalidateRect(g_hToolBar, 0, 0);
                    SetFocus(hWnd);
                }
                return TRUE;
				case IDC_ABOUT_SPLINE_ED:
					DoAboutDialog();
				break;
				case ID_HELP_GENERALHELP:
					DoHelpDialog(HELP_GENERALHELP);
					break;
                case CM_RESTORE://CM_WINDOW_RESTORE:
                	int loop;// ed sak;
                    for (loop = 0; loop < g_iNumChild; loop++)
                    {
						if(g_child[loop].bActive)
                        ShowWindow(g_child[loop].hWnd, SW_SHOWNORMAL);
                    }
                break;

                case ID_FILE_EXIT://CM_FILE_EXIT://exit from menu
                    PostMessage(hWnd, WM_CLOSE, 0, 0);
                break;

                case IDC_NEW3D://CM_FILE_NEW_3D:
                {
					splCreateNewChild(T_3D);
                }
                break;

                case IDC_NEWFRONT://CM_FILE_NEW_FRONT:
                {
					splCreateNewChild(T_FRONT);
				}
                break;

                case IDC_NEWTOP://CM_FILE_NEW_TOP:
                {
					splCreateNewChild(T_TOP);
				}
                break;

                case IDC_NEWLEFT://CM_FILE_NEW_LEFT:
                {
					splCreateNewChild(T_LEFT);
				}
                break;

                case CM_TILEH://CM_WINDOW_TILEHORZ:
                    PostMessage(g_hMDIClient, WM_MDITILE, MDITILE_HORIZONTAL, 0);
                break;

                case CM_TILEV://CM_WINDOW_TILEVERT:
                    PostMessage(g_hMDIClient, WM_MDITILE, MDITILE_VERTICAL, 0);
                break;

                case CM_CASCADE://CM_WINDOW_CASCADE:
                    PostMessage(g_hMDIClient, WM_MDICASCADE, 0, 0);
                break;

                case CM_ARRANGEICON://CM_WINDOW_ARRANGE:
                    PostMessage(g_hMDIClient, WM_MDIICONARRANGE, 0, 0);
                break;

                default:
                {
                    if(LOWORD(wParam) >= ID_MDI_FIRSTCHILD)
                    {
                        DefFrameProc(hWnd, g_hMDIClient, uMessage, wParam, lParam);
                    }
                    else
                    {
                        HWND hChild;
                        hChild = (HWND)SendMessage(g_hMDIClient, WM_MDIGETACTIVE, 0, 0);
                        if(hChild)
                        {
                            SendMessage(hChild, WM_COMMAND, wParam, lParam);
                        }
                    }
                }
            }
        }
        break;

        case WM_CLOSE:
        {
            int iLoop;
            if(g_iNumChild)                                      // If there are any children
            {
                // Children can sit anywhere in the array and g_iNumChild drops as each one closes
                for(iLoop = 0; iLoop < g_iMaxChild; iLoop++)     // Send all children the WM_CLOSE to free up their DC and RC
                {
					if(g_child[iLoop].bActive)
                    SendMessage(g_child[iLoop].hWnd, WM_CLOSE, 0, 0);
                }
            }


			CloseDebugFile();

            DestroyWindow(hWnd);
        }
        break;

        case WM_DESTROY:
			splShutdownOGL();	//free textures/models and the rendering context while the DC is valid
            PostQuitMessage(0);
        break;

        default:
            return DefFrameProc(hWnd, g_hMDIClient, uMessage, wParam, lParam);
    }
    return 0;
}

void ProcessInput(int iLoop)
{
   if (key['C'] && released_key['C'] == 0)
                    {
                        if (currentCamera < numCameras)
                            currentCamera++;
                        else
                            currentCamera = 0;
                        released_key['C'] = 1;
                    }

                    if (!key['C'])
                        released_key['C'] = 0;

                    if (key['L'] && released_key['L'] == 0)
                    {
                        if (currentLight < numLights)
                            currentLight++;
                        else
                            currentLight = 0;
                        released_key['L'] = 1;
                    }

                    if (!key['L'])
                        released_key['L'] = 0;

                    if (key['Q'] && released_key['Q'] == 0)
                    {

                        Color[0] = light[currentLight].Ambient[0];
                        Color[1] = light[currentLight].Ambient[1];
                        Color[2] = light[currentLight].Ambient[2];
						crColor = RGB(255*Color[0],255*Color[1],255*Color[2]);
						DoCommonGetColor("Choose Ambient Color",&crColor);
						Color[0] =  GetRValue(crColor)/255.0f;
						Color[1] =  GetGValue(crColor)/255.0f;
						Color[2] =  GetBValue(crColor)/255.0f;
                        key['Q'] = 0;
                        SetCursorPos(screen.right / 2, screen.bottom / 2);
                        light[currentLight].Ambient[0] = Color[0];
                        light[currentLight].Ambient[1] = Color[1];
                        light[currentLight].Ambient[2] = Color[2];
                        light[currentLight].Update();

                    }

                    if (!key['Q'])
                        released_key['Q'] = 0;

                    if (key['W'] && released_key['W'] == 0)
                    {

                        Color[0] = light[currentLight].Diffuse[0];
                        Color[1] = light[currentLight].Diffuse[1];
                        Color[2] = light[currentLight].Diffuse[2];
						crColor = RGB(255*Color[0],255*Color[1],255*Color[2]);
						DoCommonGetColor("Choose Diffuse Color",&crColor);
						Color[0] =  GetRValue(crColor)/255.0f;
						Color[1] =  GetGValue(crColor)/255.0f;
						Color[2] =  GetBValue(crColor)/255.0f;
                        key['W'] = 0;
                        SetCursorPos(screen.right / 2, screen.bottom / 2);
                        light[currentLight].Diffuse[0] = Color[0];
                        light[currentLight].Diffuse[1] = Color[1];
                        light[currentLight].Diffuse[2] = Color[2];
                        light[currentLight].Update();

                    }

                    if (!key['W'])
                        released_key['W'] = 0;

                    if (key['E'] && released_key['E'] == 0)
                    {

                        Color[0] = light[currentLight].Specular[0];
                        Color[1] = light[currentLight].Specular[1];
                        Color[2] = light[currentLight].Specular[2];
						crColor = RGB(255*Color[0],255*Color[1],255*Color[2]);
						DoCommonGetColor("Choose Specular Color",&crColor);
						Color[0] =  GetRValue(crColor)/255.0f;
						Color[1] =  GetGValue(crColor)/255.0f;
						Color[2] =  GetBValue(crColor)/255.0f;
                        key['E'] = 0;
                        SetCursorPos(screen.right / 2, screen.bottom / 2);
                        light[currentLight].Specular[0] = Color[0];
                        light[currentLight].Specular[1] = Color[1];
                        light[currentLight].Specular[2] = Color[2];
                        light[currentLight].Update();

                    }

                    if (!key['E'])
                        released_key['E'] = 0;

                    if (key['P'])
                    {
                        DoEditPathDialog();
                        key['P'] = false;
                    }

                    if (key['S'] && released_key['S'] == 0)
                    {
                        if (currentSpline < SplineList.GetNumObjs() - 1)
                            currentSpline++;
                        else
                            currentSpline = 0;
                        released_key['S'] = 1;
                        InvalidateRect(g_hToolBar, 0, 0);
                        SetFocus(g_hMainWindow);
                    }

                    if (!key['S'])
                        released_key['S'] = 0;

                    if (key['T'] && released_key['T'] == 0)
                    {
                        if (lookAtPath < SplineList.GetNumObjs() - 1)
                            lookAtPath++;
                        else
                            lookAtPath = 0;
                        released_key['T'] = 1;
                        InvalidateRect(g_hToolBar, 0, 0);
                        SetFocus(g_hMainWindow);
                    }

                    if (!key['T'])
                        released_key['T'] = 0;

                    if (key['M'] && released_key['M'] == 0)
                    {
                        if (cameraMode < 3)
                            cameraMode++;
                        else
                            cameraMode = 0;
                        released_key['M'] = 1;
                        InvalidateRect(g_hToolBar, 0, 0);
                        SetFocus(g_hMainWindow);
                    }

                    if (!key['M'])
                        released_key['M'] = 0;

                    if (key['A'] && released_key['A'] == 0)
                    {
                        SendMessage(g_hMainWindow, WM_COMMAND,ID_ADDPATH,0);// IDC_ADD, 0);
                        released_key['A'] = 1;
                    }

                    if (!key['A'])
                        released_key['A'] = 0;

                    if (key['D'])
                    {
                        key['D'] = 0;
                        char text[BUFFER_SIZE];
                        sprintf_s(text, "Delete spline number %d?", currentSpline );
                        int result = 0;
                        result = MessageBox(g_hMainWindow, text, "Confirm", MB_OKCANCEL | MB_ICONQUESTION);
                        if (result == IDOK)DeleteNthSpline(currentSpline);
                            //SendMessage(g_hMainWindow, WM_COMMAND, IDC_DELETE, 0);
                   }

					if(key['R']&& released_key['R'] == 0)
					{
						//camera[currentCamera].Orientation.Reset();
						UprightCam();
						released_key['R'] = 1;
					}
					 if (!key['R'])
                        released_key['R'] = 0;

					if(key['I'] && released_key['I'] == 0)
					{
						//Toogle Drop Mode
						if(CAM_AIRPLANE==cameraMode){
							g_bDropPoints = !g_bDropPoints;

							if(TRUE == g_bDropPoints)
							{
								spline = SplineList.Get(currentSpline);
								if(spline && !spline->Control.empty())
								camera[currentCamera].Position = spline->Control.back();
								UprightCam();
							}
						}
						released_key['I'] = 1;
					}
					 if (!key['I'])
                        released_key['I'] = 0;

					if(key['B']&& released_key['B'] == 0)
					{
							spline = SplineList.Get(currentSpline);
								if(spline)
									GetSpeed(spline);
						released_key['B'] = 1;
					}
					 if (!key['B'])
                        released_key['B'] = 0;

					if(key['F']&& released_key['F'] == 0)
					{
							spline = SplineList.Get(currentSpline);
								if(spline)
									GetStartEndTime(spline);
						released_key['F'] = 1;
					}
					 if (!key['F'])
                        released_key['F'] = 0;

					//Camera speed
                    if (key['1'])
                    {
                        step = 1.0;
                    }

                    if (key['2'])
                    {
                        step = 2.0;
                    }

                    if (key['3'])
                    {
                        step = 3.0;
                    }

                    if (key['4'])
                    {
                        step = 4.0;
                    }

                    if (key['5'])
                    {
                        step = 5.0;
                    }

                    if (key['6'])
                    {
                        step = 6.0;
                    }

                    if (key['7'])
                    {
                        step = 7.0;
                    }

                    if (key['8'])
                    {
                        step = 8.0;
                    }

                    if (key['9'])
                    {
                        step = 9.0;
                    }

                    if (key[VK_NUMPAD6])
                    {
                        light[currentLight].Movement_x += step;
                    }

                    if (key[VK_NUMPAD4])
                    {
                        light[currentLight].Movement_x -= step;
                    }

                    if (key[VK_NUMPAD2])
                    {
                        light[currentLight].Movement_z += step;
                    }

                    if (key[VK_NUMPAD8])
                    {
                        light[currentLight].Movement_z -= step;
                    }

                    if (key[VK_NUMPAD7])
                    {
                        light[currentLight].Movement_y += step;
                    }

                    if (key[VK_NUMPAD9])
                    {
                        light[currentLight].Movement_y -= step;
                    }

                    if (key[VK_NUMPAD5] && released_key[VK_NUMPAD5] == 0)
                    {
                        if (light[currentLight].Positional == FALSE)
                            light[currentLight].Positional = TRUE;
                        else
                            light[currentLight].Positional = FALSE;
                        released_key[VK_NUMPAD5] = 1;
                    }

                    if (!key[VK_NUMPAD5])
                        released_key[VK_NUMPAD5] = 0;


                    if (key[VK_RIGHT])
                    {
                        if (g_child[iLoop].hWnd == GetFocus())
                            if (g_child[iLoop].iType == T_3D)
							{
								if((CAM_AIRPLANE==cameraMode))
								{
									if(TRUE==g_bDropPoints)camera[currentCamera].Delta_y = 123;//[SAK] Trial -N- Error
								}
								else
									camera[currentCamera].Movement_x += step;
							}
                            else
                                g_child[iLoop].HorizontalShift += 1.0;
                    }

                    if (key[VK_LEFT])
                    {
                        if (g_child[iLoop].hWnd == GetFocus())
                            if (g_child[iLoop].iType == T_3D)
							{
								if((CAM_AIRPLANE==cameraMode))
								{
									if(TRUE==g_bDropPoints)camera[currentCamera].Delta_y = -123;
								}
								else
									camera[currentCamera].Movement_x -= step;
							}
                            else
                                g_child[iLoop].HorizontalShift -= 1.0;
                    }

                    if (key[VK_DOWN])
                    {
                        if (g_child[iLoop].hWnd == GetFocus())
                            if (g_child[iLoop].iType == T_3D)
							{
								if((CAM_AIRPLANE==cameraMode))
								{
									if(TRUE==g_bDropPoints)camera[currentCamera].Delta_x = -123;
								}
								else
									camera[currentCamera].Movement_y -= step;
							}
                            else
                                g_child[iLoop].VerticalShift -= 1.0;
                    }

                    if (key[VK_UP])
                    {
                        if (g_child[iLoop].hWnd == GetFocus())
                            if (g_child[iLoop].iType == T_3D)
							{
								if((CAM_AIRPLANE==cameraMode))
								{
									if(TRUE==g_bDropPoints)camera[currentCamera].Delta_x = 123;
								}
								else
                                camera[currentCamera].Movement_y += step;
							}
                            else
                                g_child[iLoop].VerticalShift += 1.0;
                    }

                    if (key[VK_PRIOR])//[SAK] Page Up
                    {
                        if (g_child[iLoop].hWnd == GetFocus())
                            if (g_child[iLoop].iType == T_3D)
							{
								if((CAM_AIRPLANE==cameraMode))
								{
									if(TRUE==g_bDropPoints){g_fRoll++;camera[currentCamera].Delta_z = -123;}
								}
								else
									camera[currentCamera].Movement_z -= step;
							}
                            else if (g_child[iLoop].Zoom < 100)
                                g_child[iLoop].Zoom += 1;
                    }

                    if (key[VK_NEXT])	//[SAK] Page Down
                    {
                        if (g_child[iLoop].hWnd == GetFocus())
                            if (g_child[iLoop].iType == T_3D)
							{
								if((CAM_AIRPLANE==cameraMode))
								{
									if(TRUE==g_bDropPoints){g_fRoll--;camera[currentCamera].Delta_z = 123;}
								}
								else
									camera[currentCamera].Movement_z += step;
							}
                            else if (g_child[iLoop].Zoom > 1)
                                g_child[iLoop].Zoom -= 1;
                    }

                    if (key[VK_SPACE])
                    {
                        if (g_child[iLoop].hWnd == GetFocus())
                        {
                            if (g_child[iLoop].iType == T_3D)
                            {
                                if(CAM_AIRPLANE!=cameraMode)camera[currentCamera].Reset();
                            }
                            else
                            {
                                g_child[iLoop].VerticalShift = 0.0;
                                g_child[iLoop].HorizontalShift = 0.0;
                                g_child[iLoop].Zoom = 5.0;
                            }
                        }
                    }

                    if (key[VK_ESCAPE] || key['Q'])
                        SendMessage(g_hMainWindow,WM_CLOSE,0,0);
}

