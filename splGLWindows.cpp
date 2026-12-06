#include <windows.h>
#include <gl\gl.h>
#include <gl\glu.h>
#include "spline_ed.h"
#include "splglwindows.h"
#include "resource.h"
#include "splchild.h"
#include "herrors.h"

void splResetChildStruct(void)
{
	int i;

	for(i = 0;i < g_iMaxChild;i++)
	{
			g_child[i].bActive = FALSE;
			g_child[i].hWnd    = 0;
			g_child[i].iType   = 0;
	}

	g_iNumChild = 0;
}
void splFreeChild(CHILD* pChild)
{
		if(pChild)
		{
			pChild->bActive = FALSE;
			pChild->hWnd = 0;
			pChild->iType = 0;
		}
}
//elements in the child structure point to specific
//windows,
//Because we return pointers to the structure now, the
//elements cannot be shifted around the array anymore.
CHILD* splGetInactiveChild(void)
{
int i;
	for(i = 0;i < g_iMaxChild;i++)
		if(FALSE==g_child[i].bActive)
			return &g_child[i];

	return NULL;
}
//
CHILD* splMatchChildHandle(HWND hMatch)
{
	int i;
	for(i = 0;i < g_iMaxChild;i++)//all elements must be checked now
	{
		if((g_child[i].hWnd == hMatch) && (TRUE==g_child[i].bActive))
			return &g_child[i];
	}

	return NULL;
}
//
const char* splWinNames[]={"3D","Front","Top","Left"};
LRESULT CALLBACK ChildWndProc(HWND hWnd, UINT uMessage, WPARAM wParam, LPARAM lParam);

//
CHILD* splCreateNewChild(int iType)
{
	HWND hChild;
	CHILD* p_child;

					if(iType <1 || iType >4)return NULL;

					p_child = splGetInactiveChild();
					if(NULL == p_child){TRACE("No more child windows");return NULL;}


hChild = CreateMDIWindow(
    g_szChildClassName,	// pointer to registered child class name
    splWinNames[iType-1],	// pointer to window name
    WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW,	// window style
    CW_USEDEFAULT,	// horizontal position of window
    CW_USEDEFAULT,	// vertical position of window
    CW_USEDEFAULT,	// width of window
    CW_USEDEFAULT,	// height of window
    g_hMDIClient,	// handle to parent window (MDI client)
    g_hInst,	// handle to application instance
    (LPARAM)p_child 	// application-defined value
   );

                    if(!hChild)
                    {
                        MessageBox(hChild, "OGL Child creation failed.", "Error",
                        MB_ICONEXCLAMATION | MB_OK);
						TRACE("FAILED TO CREATE A CHILD WINDOW");
						return NULL;
                    }

					p_child->bActive = TRUE;//(SET IN WM_CREATE)
                    p_child->iType = iType;             // Set child windows type
                    p_child->hWnd = hChild;         // Set child windows handle (SET IN WM_CREATE)
                    p_child->hDC = GetDC(hChild);   // Set child windows device context
					p_child->Zoom = 7.0f;

					if(NULL == p_child->hDC)
					{
						TRACE("COULD NOT GET CHILD DC");
						return NULL;
					}


                    PIXELFORMATDESCRIPTOR pfd;
                    ZeroMemory(&pfd, sizeof(pfd));
                    pfd.nSize = sizeof(pfd);
                    pfd.nVersion = 1;
                    pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
                    pfd.iPixelType = PFD_TYPE_RGBA;
                    pfd.cColorBits = 24;
                    pfd.cDepthBits = 16;
                    pfd.iLayerType = PFD_MAIN_PLANE;
                    int iFormat = ChoosePixelFormat(p_child->hDC, &pfd);
                    BOOL res = SetPixelFormat(p_child->hDC, iFormat, &pfd);               // Set pixel format for this child
					if(FALSE == res)
						TRACE("Failed to SetPixelFormat() in child window,%lu",GetLastError());

                    res = wglMakeCurrent(p_child->hDC, g_hRC);     // Make this child the current DC and RC
					if(FALSE == res)
						TRACE("wglMakeCurrent FAILED,%lu",GetLastError());

			g_iNumChild++;
					ShowWindow(p_child->hWnd,SW_SHOW);
	return p_child;

}
//
LRESULT CALLBACK ChildWndProc(HWND hWnd, UINT uMessage, WPARAM wParam, LPARAM lParam);
//
BOOL splRegisterGLChildren(HINSTANCE hInst)
{
	 WNDCLASSEX wc;
    // Create an OpenGL compatible window class
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC | CS_DBLCLKS;
    wc.lpfnWndProc = ChildWndProc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = hInst;
    wc.hIcon = LoadIcon(hInst, MAKEINTRESOURCE(IDI_ICON_INFO));
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_3DSHADOW+1);	// Background color (Only seen if OGL fails)
    wc.lpszMenuName = NULL;
    wc.lpszClassName = g_szChildClassName;
    wc.hIconSm = (HICON)LoadImage(hInst, MAKEINTRESOURCE(IDI_ICON_INFO), IMAGE_ICON,
                                  GetSystemMetrics(SM_CXSMICON), GetSystemMetrics(SM_CYSMICON), LR_DEFAULTCOLOR);

    if(!RegisterClassEx(&wc))
    {
        MessageBox(NULL,"Failed to register the child window.","Error",MB_OK|MB_ICONEXCLAMATION);
        return FALSE;
    }

	return TRUE;
}

LRESULT CALLBACK ChildWndProc(HWND hWnd, UINT uMessage, WPARAM wParam, LPARAM lParam)
{
LPMDICREATESTRUCT lpmdics;
LPCREATESTRUCT lpcs ;
	CHILD* p_child = splMatchChildHandle(hWnd);
	//If pointer is NULL, no harm is done below

    switch(uMessage)
    {
	case WM_CREATE:
			//The beautiful art of indirection, pointer that is
			lpcs = (LPCREATESTRUCT) lParam;
			lpmdics= (LPMDICREATESTRUCT)lpcs->lpCreateParams;
		p_child =(CHILD*)lpmdics->lParam;
		if(p_child){
			p_child->hWnd = hWnd;
			p_child->bActive = TRUE;
		}
		else
			TRACE("ERROR: WM_CREATE LPARAM is NULL");

		return 0;
        case WM_SIZE:
        {
            if(wParam != SIZE_MINIMIZED)
            {
                GetClientRect(hWnd, &g_rectChild);
           		if(p_child)
					p_child->SetProjection(g_rectChild.right, g_rectChild.bottom);
            }
        }
        break;

		case WM_KEYDOWN:
			key[wParam & 0xFF] = true;	//virtual-key codes are below 256
        break;

		case WM_KEYUP:
			key[wParam & 0xFF] = false;
        break;

        case WM_LBUTTONDOWN:
			if(p_child)
				p_child->LeftMouseDown(lParam);
       break;

        case WM_LBUTTONUP:
			if(p_child)
				p_child->LeftMouseUp();
        break;

        case WM_RBUTTONDOWN:
			if(p_child)
				p_child->RightMouseDown(lParam);
        break;

        case WM_RBUTTONUP:
			if(p_child)
				p_child->RightMouseUp();

        break;

        case WM_PAINT:
        {
            PAINTSTRUCT ps;
            BeginPaint(hWnd, &ps);
				if(p_child)
					p_child->DrawScene();

            EndPaint(hWnd, &ps);
        }
        break;

        case WM_MOUSEMOVE:
        {
			if(p_child)
				p_child->MouseMove(lParam);
        }
        break;

        case WM_CLOSE:
        {
            g_iNumChild--;                                          // Decrement the number of child windows

                wglMakeCurrent( NULL, NULL );
				if(p_child){
					ReleaseDC(p_child->hWnd, p_child->hDC);
					splFreeChild(p_child);
					p_child =NULL;
				}
        }
        break;

        case WM_MDIACTIVATE:
        {
            HMENU hMenu, hFileMenu;
            UINT uEnableFlag;

            hMenu = GetMenu(g_hMainWindow);
            if(hWnd == (HWND)lParam)                               //being activated
            {
                uEnableFlag = MF_ENABLED;
            }
            else
            {
                uEnableFlag = MF_GRAYED;                           //being de-activated
            }
            //EnableMenuItem(hMenu, 1, MF_BYPOSITION | uEnableFlag);
            //EnableMenuItem(hMenu, 2, MF_BYPOSITION | uEnableFlag);

            hFileMenu = GetSubMenu(hMenu, 0);
            //EnableMenuItem(hFileMenu, ID_SAVEPATH, MF_BYCOMMAND | uEnableFlag);
            //EnableMenuItem(hFileMenu, ID_FILE_SAVEAS, MF_BYCOMMAND | uEnableFlag);

            if (SplineList.GetNumObjs() > 1)
            {
                uEnableFlag = MF_ENABLED;
            }
            else
            {
                uEnableFlag = MF_GRAYED;
            }
            hFileMenu = GetSubMenu(hMenu, 1);
            //EnableMenuItem(hFileMenu, ID_DELETEPATH, MF_BYCOMMAND | uEnableFlag);
            DrawMenuBar(g_hMainWindow);//[SAK] I think this is the only necessary line now

        }
        break;
    }
    return DefMDIChildProc(hWnd, uMessage, wParam, lParam);
}
