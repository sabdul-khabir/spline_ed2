#include <windows.h>
#include <commctrl.h>
#pragma warning( disable : 4244 ) //conversion from 'double' to 'float', possible loss of data
#pragma warning( disable : 4305 ) //truncation from 'const double' to 'float'
#pragma warning( disable : 4800 ) //'unsigned int' : forcing value to bool 'true' or 'false' (performance warning)
#pragma warning( disable : 4018 ) //#pragma warning( once : 4800 ) //
#include "spline_ed.h"
#include "resource.h"
#include "herrors.h"
#include "spldialogs.h"
#include "splgeneral.h"
//[SAK] TODO: Right now, the dialog information is saved only once 
//the 'Apply or 'Ok' is pressed. It would be user friendly
// to detect when the button is pressed or the text changes and save 
//the information at that point

//This code is from the MSDN 
LPSTR far FloatToString(LPSTR buff,double r,int prec) { 
 char *buffer;
 LPSTR startbuffptr;
 static int dec,sign;  // must use static, don't assume SS==DS
 int i;

 startbuffptr = buff;

 buffer = fcvt((double)r,prec,&dec,&sign);
 // buffer = ecvt((double)r,prec,&dec,&sign);

// copy the negative sign if less than zero
 if (sign)
    *buff++ = '-';

// copy the non-fractional part before the decimal place
 for(i=0; i<dec; i++)
    *buff++ = *buffer++;

 *buff++ = '.';  // copy the decimal point into the string

 *buff = '\0';   // don't assume NULL termination

// copy the fractional part after the decimal place
 lstrcat(buff,buffer);

 return startbuffptr;

} 
BOOL CALLBACK ProcDlgOptions(HWND hwnd,UINT uMsg,WPARAM wParam,LPARAM lParam); 	// second message parameter

int DoOptionsDialog()
{
	return 	DialogBox(g_hInst,MAKEINTRESOURCE(IDD_OPTIONS),g_hMainWindow,(DLGPROC)ProcDlgOptions);
}

void dbSetOptions(HWND hDlg);
void dbGetOptions(HWND hDlg);
void dbClearOptions(HWND hDlg);

//TODO: doesn' a windows header file define this
//#define IDC_OK TRUE
//#define IDC_CANCEL FALSE

BOOL CALLBACK ProcDlgOptions(HWND hwndDlg,	// handle to dialog box
	UINT uMsg,	// message
    WPARAM wParam,	// first message parameter
    LPARAM lParam 	// second message parameter
   )
{
WORD wNotifyCode;
int idButton;
BOOL bRes;
char cbBuffer[64];
int loop;

 switch (uMsg) {
 		case WM_INITDIALOG:
		dbClearOptions(hwndDlg);
      	dbSetOptions(hwndDlg);
			return TRUE;
      case WM_COMMAND:
		   wNotifyCode = HIWORD(wParam);
		 if(wNotifyCode == BN_CLICKED)
         {
			 //Catch clicks on radio buttons and stuff
			 idButton = (int) LOWORD(wParam);
		}
		          //Check if comboxbox selection has changed
         if(CBN_SELCHANGE == wNotifyCode)
         {
            idButton = SendDlgItemMessage(hwndDlg,IDC_C_LIGHTS,CB_GETCURSEL ,0,0);
		 if(CB_ERR != idButton)
		 {
			 LIGHT* lt = &light[idButton];

			 FloatToString(cbBuffer,lt->Position.x,2);
			    SetDlgItemText(hwndDlg,IDC_E_LIGHTX,cbBuffer);

			 FloatToString(cbBuffer,lt->Position.y,2);
			   SetDlgItemText(hwndDlg,IDC_E_LIGHTY,cbBuffer);

			 FloatToString(cbBuffer,lt->Position.z,2);
			    SetDlgItemText(hwndDlg,IDC_E_LIGHTZ,cbBuffer);

				CheckDlgButton(hwndDlg,IDC_CHK_LIGHT,(lt->bActive)?BST_CHECKED:BST_UNCHECKED);
		 }
		 }
		 //if(CBN_SELENDOK == wNotifyCode)
		 //{
		//	 idButton = (HWND) lParam;       // handle of combo box 
		 //}
            switch (LOWORD(wParam))
            {
                case IDOK:
                	  dbGetOptions(hwndDlg);
                    EndDialog(hwndDlg, wParam);

					for(loop = 0; loop < numLights; loop++)
						light[loop].Update();

                    return TRUE;
                case IDCANCEL:
                		EndDialog(hwndDlg, wParam);
                	return TRUE;
				case IDC_B_OPTIONAPPLY:
					dbGetOptions(hwndDlg);
				break;
				case IDC_B_GRIDCOLOR:
						crColor = RGB(g_fGridColor[0]*255,g_fGridColor[1]*255,g_fGridColor[2]*255);//Set initial color
						bRes = DoCommonGetColor("Choose Grid Color",&crColor);
						if(bRes)
						{
						
						g_fGridColor[0] = (float)GetRValue(crColor)/255.0f;
						g_fGridColor[1] = (float)GetGValue(crColor)/255.0f;
						g_fGridColor[2] = (float)GetBValue(crColor)/255.0f;
						}
				break;
				case IDC_B_LIGHTCOLOR:
					//get index of selected
					idButton = SendDlgItemMessage(hwndDlg,IDC_C_LIGHTS,CB_GETCURSEL ,0,0);
					if(idButton!=CB_ERR)
					{
						LIGHT* lt;
						lt = &light[idButton];
					crColor = RGB(lt->Diffuse[0]*255,lt->Diffuse[1]*255,lt->Diffuse[2]*255);//Set initial color
					bRes = DoCommonGetColor("Choose Light Color",&crColor);
					if(bRes)
					{
						lt->Diffuse[0] = (float)GetRValue(crColor)/255.0f;
						lt->Diffuse[1] = (float)GetGValue(crColor)/255.0f;
						lt->Diffuse[2] = (float)GetBValue(crColor)/255.0f;
					}
					}
				break;
				case IDC_B_OPTIONHELP:
					DoHelpDialog(HELP_OPTIONS);
				break;
            }
    }
    return FALSE;
}
//Initialize the Option Dialog Box
void dbSetOptions(HWND hDlg)
{
char cbBuffer[96];
int ret;
		//Enable buttons
	EnableWindow(GetDlgItem(hDlg,IDC_B_LIGHTCOLOR),TRUE);
	EnableWindow(GetDlgItem(hDlg,IDC_B_OPTIONAPPLY),TRUE);
	EnableWindow(GetDlgItem(hDlg,IDC_B_GRIDCOLOR),TRUE);

         ret = SendDlgItemMessage(hDlg,IDC_C_LIGHTS,CB_SETCURSEL,(WPARAM)0,0);
		 if(CB_ERR != ret)
		 {
			 LIGHT* lt = &light[ret];
			 FloatToString(cbBuffer,lt->Position.x,2);
			    SetDlgItemText(hDlg,IDC_E_LIGHTX,cbBuffer);

			 FloatToString(cbBuffer,lt->Position.y,2);
			   SetDlgItemText(hDlg,IDC_E_LIGHTY,cbBuffer);

			 FloatToString(cbBuffer,lt->Position.z,2);
			    SetDlgItemText(hDlg,IDC_E_LIGHTZ,cbBuffer);

				CheckDlgButton(hDlg,IDC_CHK_LIGHT,(lt->bActive)?BST_CHECKED:BST_UNCHECKED);
		 }
	/**MISCELLANEOUS**/
	SetDlgItemText(hDlg,IDC_E_MISCEDIT,"¥©‰Æ$");//?
	/**SKY SCENERY**/
	//none as the default
	switch(g_eSkyType)
	{
	case TSKY_BOX:
		ret = IDC_R_BOX;
		break;
	case TSKY_DOME:
		ret = IDC_R_DOME;
		break;
	default:
		ret = IDC_R_NONE;
			break;
	}

	if(0==CheckRadioButton(hDlg,IDC_R_NONE,IDC_R_DOME,ret))
	{
		TRACE("ERROR IN CHECKRADIOBUTTON(), %lu",GetLastError());
	}
	else
		TRACE("ret = %lu",ret);
	/**GRID OPTIONS**/
	//grid size
	FloatToString(cbBuffer,g_fGridSize,3);
	SetDlgItemText(hDlg,IDC_E_GRIDSIZE,cbBuffer);
	//grid step size
	FloatToString(cbBuffer,g_fGridStep,3);
	SetDlgItemText(hDlg,IDC_E_STEPSIZE,cbBuffer);
	/**Airplace Placement Options**/
	//Speed on throttle
	FloatToString(cbBuffer,g_fAirSpeed,3);
	SetDlgItemText(hDlg,IDC_E_AIRSPEED,cbBuffer);
	//Distance
	FloatToString(cbBuffer,g_fPDistance,3);
	SetDlgItemText(hDlg,IDC_E_DISTANCEBASE,cbBuffer);
	//Time
	FloatToString(cbBuffer,g_fPTime,3);
	SetDlgItemText(hDlg,IDC_E_TIMEBASE,cbBuffer);
	//CHoose Distance or Time Base
	(TAIRMODE_DISTANCE==g_eAirMode)?(ret=IDC_R_NEWDISTANCEBASE):(ret=IDC_R_NEWTIMEBASE);
	CheckRadioButton(hDlg,IDC_R_NEWTIMEBASE,IDC_R_NEWDISTANCEBASE,ret);

}
//Get the information from the Option Dialog Box
void dbGetOptions(HWND hDlg)
{
	char sbuf[64];
	BOOL bRes;
	int  curSel;

	/**LIGHTS**/
//get currently select combo box index
	curSel = SendDlgItemMessage(hDlg,IDC_C_LIGHTS,CB_GETCURSEL,(WPARAM)0,0);
	if(curSel != CB_ERR){//check if something is selected
	LIGHT* lt = &light[curSel];
//is light active
	lt->bActive = (bool)IsDlgButtonChecked(hDlg,IDC_CHK_LIGHT);
	//Get light Coordinates
	GetDlgItemText(hDlg,IDC_E_LIGHTX,sbuf,64);
	lt->Position.x = atof(sbuf);
	GetDlgItemText(hDlg,IDC_E_LIGHTY,sbuf,64);
	lt->Position.y = atof(sbuf);
	GetDlgItemText(hDlg,IDC_E_LIGHTZ,sbuf,64);
	lt->Position.z = atof(sbuf);
	}
	/**MISCELLANEOUS**/
	//curSel = GetDlgItemInt(hDlg,IDC_E_MISCEDIT,&bRes,FALSE);
	//if(FALSE == bRes);//the curSel is not valid
	/**SKY**/
	bRes = IsDlgButtonChecked(hDlg,IDC_R_NONE); 
	if(FALSE == bRes)
	{
		bRes = IsDlgButtonChecked(hDlg,IDC_R_BOX);
		if(FALSE == bRes)
		g_eSkyType =TSKY_DOME;//DOME WAS CHOSEN
		else
		g_eSkyType = TSKY_BOX;//BOX WAS CHOSEN
	}
	else
		g_eSkyType = TSKY_NONE;//NONE was Chosen
	/**GRID OPTIONS**/
	GetDlgItemText(hDlg,IDC_E_GRIDSIZE,sbuf,64);
	g_fGridSize = atof(sbuf);
	GetDlgItemText(hDlg,IDC_E_STEPSIZE,sbuf,64);
	g_fGridStep = atof(sbuf);
	//AIRPLACE MODE OPTIONS
	//Speed on throttle
	GetDlgItemText(hDlg,IDC_E_AIRSPEED,sbuf,64);
	g_fAirSpeed = atof(sbuf);
	//Distance
	GetDlgItemText(hDlg,IDC_E_DISTANCEBASE,sbuf,64);
	g_fPDistance = atof(sbuf);
	//Time
	GetDlgItemText(hDlg,IDC_E_TIMEBASE,sbuf,64);
	g_fPTime = atof(sbuf);
	//CHoose Distance or Time Base
	bRes = IsDlgButtonChecked(hDlg,IDC_R_NEWDISTANCEBASE); 
	if(FALSE == bRes)
		g_eAirMode = TAIRMODE_TIME;//TIME MODE CHOSEN
	else
		g_eAirMode = TAIRMODE_DISTANCE;//DISTANCE MODE CHOSEN
	//

}
void dbClearOptions(HWND hDlg)
{
int iLoop;
char cbBuffer[96];

	//Fill Combo box (Eight lights in OpenGL)
         for(iLoop = 0;iLoop < numLights;iLoop++)
         {
         	sprintf(cbBuffer,"%i",iLoop);  
         	SendDlgItemMessage(hDlg,IDC_C_LIGHTS,CB_ADDSTRING,0,(LPARAM) (LPCTSTR)cbBuffer);
			//TRACE("%i",iLoop);
         }
         SendDlgItemMessage(hDlg,IDC_C_LIGHTS,CB_SETCURSEL,(WPARAM)0,0);
	/**LIGHTS**/
		//clear light coordinate X
   SetDlgItemText(hDlg,IDC_E_LIGHTX,"");
   		//clear light coordinate Y
   SetDlgItemText(hDlg,IDC_E_LIGHTY,"");
   		//clear light coordinate Z
   SetDlgItemText(hDlg,IDC_E_LIGHTZ,"");
		//clear light active check //BST_CHECKED
	SendDlgItemMessage(hDlg,IDC_CHK_LIGHT,BM_SETCHECK,(WPARAM)BST_UNCHECKED,0);
	//or
	CheckDlgButton(hDlg,IDC_CHK_LIGHT,BST_UNCHECKED);
	//clear light combo list
	//SendDlgItemMessage(hDlg,IDC_C_LIGHTS,CB_RESETCONTENT,(WPARAM)0,0);
	/**MISCELLANEOUS**/
	//unused
	SetDlgItemText(hDlg,IDC_E_MISCEDIT,"");
	/**SKY SCENERY**/
	//none as the default
	//CheckRadioButton(hDlg,IDC_R_NONE,IDC_R_DOME,IDC_R_NONE);
CheckRadioButton(hDlg,IDC_R_NONE,IDC_R_DOME,IDC_R_NONE);
	/**GRID OPTIONS**/
	//grid size
	SetDlgItemText(hDlg,IDC_E_GRIDSIZE,"");
	//grid step size
	SetDlgItemText(hDlg,IDC_E_STEPSIZE,"");
	/**Airplace Placement Options**/
	//Speed on throttle
	SetDlgItemText(hDlg,IDC_E_AIRSPEED,"");
	//Distance
	SetDlgItemText(hDlg,IDC_E_DISTANCEBASE,"");
	//Time
	SetDlgItemText(hDlg,IDC_E_TIMEBASE,"");
	//CHoose Distance or Time Base
	CheckRadioButton(hDlg,IDC_R_NEWTIMEBASE,IDC_R_NEWDISTANCEBASE,IDC_R_NEWDISTANCEBASE);
	//Disable buttons
	EnableWindow(GetDlgItem(hDlg,IDC_B_LIGHTCOLOR),FALSE);
	EnableWindow(GetDlgItem(hDlg,IDC_B_OPTIONAPPLY),FALSE);
	EnableWindow(GetDlgItem(hDlg,IDC_B_GRIDCOLOR),FALSE);
}

//EDIT PATH
BOOL CALLBACK ProcDlgEditPath(HWND hwnd,UINT uMsg,WPARAM wParam,LPARAM lParam);
int DoEditPathDialog()
{
	return 	DialogBox(g_hInst,MAKEINTRESOURCE(IDD_EDITPATH),g_hMainWindow,(DLGPROC)ProcDlgEditPath);
}

void dbGetEditPath(HWND hDlg);
void dbClearEditPath(HWND hDlg);
void dbSetEditPath(HWND hDlg);

BOOL CALLBACK ProcDlgEditPath(HWND hwndDlg,	// handle to dialog box
	UINT uMsg,	// message
    WPARAM wParam,	// first message parameter
    LPARAM lParam 	// second message parameter
   )
{
WORD wNotifyCode;
int idButton;
int idComboBox;
BOOL bRes;

 switch (uMsg) {
 		case WM_INITDIALOG:
			dbClearEditPath(hwndDlg);
      	dbSetEditPath(hwndDlg);
			return TRUE;
		case WM_NOTIFY:
			NM_UPDOWN* pnmud;
pnmud = (NM_UPDOWN FAR *) lParam; 
if(pnmud->hdr.code == UDN_DELTAPOS)
{
	if(IDC_SPIN_POINTS==pnmud->hdr.idFrom)
	{
			idButton = pnmud->iPos + pnmud->iDelta;
			idComboBox = SendDlgItemMessage(hwndDlg,IDC_COMBO_CHOOSEPATH,CB_GETCURSEL ,0,0);
			if(CB_ERR != idComboBox)
			{
				SPLINE* pSpline = SplineList.GetNthObj(idComboBox);
				if(pSpline)
				{
					VECTOR vp,vo;
					char cbBuffer[64];
					if(idButton >= pSpline->Control.size())break;//finally check
						vp = pSpline->Control[idButton];
//**POINTS**

   		//clear 
						sprintf(cbBuffer,"%5.5f",vp.x);
						SetDlgItemText(hwndDlg,IDC_E_POINTX,cbBuffer);
   		//clear 
   						sprintf(cbBuffer,"%5.5f",vp.y);
						SetDlgItemText(hwndDlg,IDC_E_POINTY,cbBuffer);
   		//clear 
						sprintf(cbBuffer,"%5.5f",vp.z);
						SetDlgItemText(hwndDlg,IDC_E_POINTZ,cbBuffer);

				}
			}
	}
}
			break;
      case WM_COMMAND:
		   wNotifyCode = HIWORD(wParam);

		 if(wNotifyCode == BN_CLICKED)
			{
			 //Catch clicks on radio buttons and stuff
			 idButton = (int) LOWORD(wParam);
			}
		          //Check if comboxbox selection has changed
         if(CBN_SELCHANGE == wNotifyCode)
         {
			 idComboBox = (int) LOWORD(wParam);  // identifier of combo box 
		
			if(IDC_COMBO_CHOOSEPATH == idComboBox)
			{
				     //idButton = SendDlgItemMessage(hwndDlg,IDC_COMBO_CHOOSEPATH,CB_GETCURSEL ,0,0);
					dbSetEditPath(hwndDlg);
			}

    
		 }//combo selection change notification
            switch (LOWORD(wParam))
            {
                case IDOK:
                	  dbGetEditPath(hwndDlg);
                    EndDialog(hwndDlg, wParam);
                    return TRUE;
                case IDCANCEL:
                		EndDialog(hwndDlg, wParam);
                	return TRUE;
				case IDHELP:
						DoHelpDialog(HELP_EDITPATH);
					return TRUE;
				case IDC_B_SAVEOUTPUT:
					idButton = SendDlgItemMessage(hwndDlg,IDC_COMBO_CHOOSEPATH,CB_GETCURSEL ,0,0);
					if(idButton!=CB_ERR)
					{
						SPLINE* pSpline = SplineList.GetNthObj(idButton);
						if(pSpline){
							FILE* fp;
							int i;

								fp = fopen("aout.txt","wt");
								if(NULL == fp)return TRUE;

								bspline(pSpline);

								for(i = 0;i < pSpline->Output.size();i++)
								{
									fprintf(fp,"%5.5f %5.5f %5.5f\n",pSpline->Output[i].x,pSpline->Output[i].y,pSpline->Output[i].z);
								}
								fclose(fp);
								MessageBox(g_hMainWindow,"File Saved","File was saved as aout.txt",MB_OK|MB_ICONINFORMATION);
						}
					}
				break;
				case IDC_B_DELETEPATH:
					idButton = SendDlgItemMessage(hwndDlg,IDC_COMBO_CHOOSEPATH,CB_GETCURSEL ,0,0);
					if(idButton!=CB_ERR)
					{
						SplineList.RemoveObj(idButton);
						dbClearEditPath(hwndDlg);
      					dbSetEditPath(hwndDlg);
					}
				break;
				case IDC_B_PATHCOLOR:
					//get index of selected
					idButton = SendDlgItemMessage(hwndDlg,IDC_COMBO_CHOOSEPATH,CB_GETCURSEL ,0,0);
					if(idButton!=CB_ERR)
					{
						SPLINE* pSpline;
						pSpline = SplineList.GetNthObj(idButton);
						if(pSpline){
							crColor = RGB(pSpline->Red*255,pSpline->Green*255,pSpline->Blue*255);//Set initial color
							bRes = DoCommonGetColor("Choose Path Color",&crColor);
							if(bRes)
							{
								pSpline->Red = (float)GetRValue(crColor)/255.0f;
								pSpline->Green = (float)GetGValue(crColor)/255.0f;
								pSpline->Blue = (float)GetBValue(crColor)/255.0f;
							}
						}
					}					
				break;
				case IDC_B_DELETEPOINT:

					idButton = SendDlgItemMessage(hwndDlg,IDC_COMBO_CHOOSEPATH,CB_GETCURSEL ,0,0);
					if(idButton!=CB_ERR){
						SPLINE* pSpline;

						pSpline = SplineList.GetNthObj(idButton);
						if(pSpline){
							idComboBox = SendDlgItemMessage(hwndDlg,IDC_SPIN_POINTS,UDM_GETPOS,(WPARAM)0 ,0);
							if(0 == HIWORD(idComboBox))
							{
								idComboBox = LOWORD(idComboBox);
								qvector<VECTOR> vt;
								vt.clear();
							
								int i;
								for(i = 0;i < pSpline->Control.size();i++)
								{
									if(i != idComboBox){
										vt.push_back(pSpline->Control[i]);
			
									}
								}
								pSpline->Control.clear();
						
								for(i = 0;i < vt.size();i++)
								{
									pSpline->Control.push_back(vt[i]);
								
								}
		   						dbSetEditPath(hwndDlg);
							}//hiword
						}//pointer ok
					}//index ok
				break;
				case IDC_B_EDITPATHAPPLY://update dialog info NOW
					dbGetEditPath(hwndDlg);
				break;
            }//end command switch
    }//end message switch
    return FALSE;
}

void dbGetEditPath(HWND hDlg)
{
	char sbuf[64];
	BOOL bRes;
	int  curSel;
	//float coord;
	SPLINE* pSpline;


 curSel = SendDlgItemMessage(hDlg,IDC_COMBO_CHOOSEPATH,CB_GETCURSEL ,0,0);
	if(CB_ERR == curSel)return;

	pSpline = SplineList.GetNthObj(curSel);
	if(NULL == pSpline)return;

	/**MISCELLANEOUS**/
   		//clear 
	GetDlgItemText(hDlg,IDC_E_SPEED,sbuf,64);
	pSpline->Speed = atof(sbuf);
   		//clear 
	GetDlgItemText(hDlg,IDC_E_STARTTIME,sbuf,64);
	pSpline->StartTime = atof(sbuf);
   		//clear 
	GetDlgItemText(hDlg,IDC_E_ENDTIME,sbuf,64);
	pSpline->EndTime = atof(sbuf);
	//
	pSpline->Degree = GetDlgItemInt(hDlg,IDC_E_DEGREE,&bRes,FALSE);
   		//Retrieve number of output points to generate
	pSpline->NumPoints = GetDlgItemInt(hDlg,IDC_E_NUMOUTPUT,&bRes,FALSE);

   //
	pSpline->Active = (bool)IsDlgButtonChecked(hDlg,IDC_CHK_VISIBLE); 
//
	pSpline->Repeat = (bool)IsDlgButtonChecked(hDlg,IDC_CHK_REPEAT); 
//get currently select combo box index

	/**POINTS**/
	//UDM_GETPOS
	curSel = SendDlgItemMessage(hDlg,IDC_SPIN_POINTS,UDM_GETPOS,(WPARAM)0 ,0);
	if(0 == HIWORD(curSel))
	{
		//clear 
	//curSel = GetDlgItemInt(hDlg,IDC_E_CURPOINT,&bRes,FALSE);
		curSel = LOWORD(curSel);
   		//clear 
	GetDlgItemText(hDlg,IDC_E_POINTX,sbuf,64);
	pSpline->Control[curSel].x = atof(sbuf);
   		//clear 
	GetDlgItemText(hDlg,IDC_E_POINTY,sbuf,64);
	pSpline->Control[curSel].y  = atof(sbuf);
   		//clear 
	GetDlgItemText(hDlg,IDC_E_POINTZ,sbuf,64);
	pSpline->Control[curSel].z  = atof(sbuf);
	}
/**TYPE**/
	bRes = IsDlgButtonChecked(hDlg,IDC_R_SPLINE);
	if(FALSE == bRes)
	{
		bRes = IsDlgButtonChecked(hDlg,IDC_R_BEIZER);
		if(FALSE == bRes)
		{
			bRes = IsDlgButtonChecked(hDlg,IDC_R_LINE);
			if(TRUE == bRes)
				pSpline->iDrawType = TPATH_LINE;//LINE CHOSEN
			else
				pSpline->iDrawType = TPATH_POINT;//POINTS
		}
		else
			pSpline->iDrawType = TPATH_BEIZER;//BEIZER CHOSEN
	}
	else
		pSpline->iDrawType = TPATH_SPLINE;//SPLINE CHOSEN

}

void dbSetEditPath(HWND hDlg)
{
SPLINE* pSpline;
int curSel;
char cbBuffer[64];

	//Enable buttons
	EnableWindow(GetDlgItem(hDlg,IDC_B_SAVEOUTPUT),TRUE);
	EnableWindow(GetDlgItem(hDlg,IDC_B_DELETEPATH),TRUE);
	EnableWindow(GetDlgItem(hDlg,IDC_B_PATHCOLOR),TRUE);
	EnableWindow(GetDlgItem(hDlg,IDC_B_DELETEPOINT),TRUE);
	EnableWindow(GetDlgItem(hDlg,IDC_B_EDITPATHAPPLY),TRUE);

 curSel = SendDlgItemMessage(hDlg,IDC_COMBO_CHOOSEPATH,CB_GETCURSEL ,0,0);
	if(CB_ERR == curSel)return;

	pSpline = SplineList.GetNthObj(curSel);
	if(NULL == pSpline)return ;

	/**MISCELLANEOUS**/
		//clear 
	sprintf(cbBuffer,"%i",pSpline->Control.size());
   SetDlgItemText(hDlg,IDC_E_NUMPOINTS,cbBuffer);
   		//clear 
   sprintf(cbBuffer,"%5.5f",pSpline->Speed);
   SetDlgItemText(hDlg,IDC_E_SPEED,cbBuffer);
   		//clear 
   sprintf(cbBuffer,"%5.5f",pSpline->StartTime);
   SetDlgItemText(hDlg,IDC_E_STARTTIME,cbBuffer);
   		//clear 
   sprintf(cbBuffer,"%5.5f",pSpline->EndTime);
   SetDlgItemText(hDlg,IDC_E_ENDTIME,cbBuffer);
   		//clear 
   sprintf(cbBuffer,"%i",pSpline->Output.size());
   SetDlgItemText(hDlg,IDC_E_NUMOUTPUT,cbBuffer);
   //clear
   sprintf(cbBuffer,"%i",pSpline->Degree);
   SetDlgItemText(hDlg,IDC_E_DEGREE,cbBuffer);
   //
   CheckDlgButton(hDlg,IDC_CHK_VISIBLE,(pSpline->Active)?BST_CHECKED:BST_UNCHECKED);
//
	CheckDlgButton(hDlg,IDC_CHK_REPEAT,(pSpline->Repeat)?BST_CHECKED:BST_UNCHECKED);
/***********************/
//spinner/up-down control //set buddy windows
//SendDlgItemMessage(hDlg,IDC_SPIN_POINTS,UDM_SETBUDDY,(WPARAM)GetDlgItem(hDlg,IDC_E_CURPOINT),0);


//set up-down range(LPARAM) MAKELONG((short) nUpper, (short) nLower)
SendDlgItemMessage(hDlg,IDC_SPIN_POINTS,UDM_SETRANGE,(WPARAM)0,(LPARAM) MAKELONG((short)pSpline->Control.size()-1, (short) 0));
//UDM_SETPOS	MAKELONG((short) nPos, 0)
SendDlgItemMessage(hDlg,IDC_SPIN_POINTS,UDM_SETPOS,(WPARAM)0,(LPARAM) MAKELONG((short) 0, 0));

	//clear path combo list
	//SendDlgItemMessage(hDlg,IDC_COMBO_CHOOSEPATH,CB_RESETCONTENT,(WPARAM)0,0);
curSel = SendDlgItemMessage(hDlg,IDC_SPIN_POINTS,UDM_GETPOS,(WPARAM)0,(LPARAM) MAKELONG((short) 0, 0));
if(HIWORD(curSel)==0)
{
	curSel = LOWORD(curSel);
	VECTOR vp,vo;
	vp = pSpline->Control[curSel];

	/**POINTS**/
		//clear 
//	sprintf(cbBuffer,"%i",curSel);
   //SetDlgItemText(hDlg,IDC_E_CURPOINT,cbBuffer);
   		//clear 
	sprintf(cbBuffer,"%5.5f",vp.x);
   SetDlgItemText(hDlg,IDC_E_POINTX,cbBuffer);
   		//clear 
   	sprintf(cbBuffer,"%5.5f",vp.y);
   SetDlgItemText(hDlg,IDC_E_POINTY,cbBuffer);
   		//clear 
	sprintf(cbBuffer,"%5.5f",vp.z);
   SetDlgItemText(hDlg,IDC_E_POINTZ,cbBuffer);

}
/**TYPE**/
switch(pSpline->iDrawType){
case TPATH_BEIZER:
	curSel = IDC_R_BEIZER;
	break;
case TPATH_LINE:
	curSel = IDC_R_LINE;
	break;
case TPATH_POINT:
	curSel = IDC_R_POINT;
	break;
default:
		curSel = IDC_R_SPLINE;
		break;
}
	CheckRadioButton(hDlg,IDC_R_SPLINE,IDC_R_POINT,curSel);

}

void dbClearEditPath(HWND hDlg)
{
	/**MISCELLANEOUS**/
		//clear 
   SetDlgItemText(hDlg,IDC_E_NUMPOINTS,"");
   		//clear 
   SetDlgItemText(hDlg,IDC_E_SPEED,"");
   		//clear 
   SetDlgItemText(hDlg,IDC_E_STARTTIME,"");
   		//clear 
   SetDlgItemText(hDlg,IDC_E_ENDTIME,"");
   		//clear 
   SetDlgItemText(hDlg,IDC_E_NUMOUTPUT,"");
   //clear
   SetDlgItemText(hDlg,IDC_E_DEGREE,"");
   //
	CheckDlgButton(hDlg,IDC_CHK_VISIBLE,BST_UNCHECKED);
//
	CheckDlgButton(hDlg,IDC_CHK_REPEAT,BST_UNCHECKED);
	//clear path combo list
	SendDlgItemMessage(hDlg,IDC_COMBO_CHOOSEPATH,CB_RESETCONTENT,(WPARAM)0,0);
int iLoop;
char cbBuffer[96];

	//Fill Combo box 
         for(iLoop = 0;iLoop < SplineList.GetNumObjs();iLoop++)
         {
         	sprintf(cbBuffer,"%i",iLoop);  
         	SendDlgItemMessage(hDlg,IDC_COMBO_CHOOSEPATH,CB_ADDSTRING,0,(LPARAM) (LPCTSTR)cbBuffer);
         }
         SendDlgItemMessage(hDlg,IDC_COMBO_CHOOSEPATH,CB_SETCURSEL,(WPARAM)0,0);
	/**POINTS**/
		//clear 
   SetDlgItemText(hDlg,IDC_E_CURPOINT,"");
   		//clear 
   SetDlgItemText(hDlg,IDC_E_POINTX,"");
   		//clear 
   SetDlgItemText(hDlg,IDC_E_POINTY,"");
   		//clear 
   SetDlgItemText(hDlg,IDC_E_POINTZ,"");
//spinner/up-down control 
   //set base 10
SendDlgItemMessage(hDlg,IDC_SPIN_POINTS,UDM_SETBASE,(WPARAM)10,0);
//set buddy windows
SendDlgItemMessage(hDlg,IDC_SPIN_POINTS,UDM_SETBUDDY,(WPARAM)GetDlgItem(hDlg,IDC_E_CURPOINT),0);
//set up-down range(LPARAM) MAKELONG((short) nUpper, (short) nLower)
SendDlgItemMessage(hDlg,IDC_SPIN_POINTS,UDM_SETRANGE,(WPARAM)0,(LPARAM) MAKELONG((short)0, (short) 0));
//UDM_SETPOS	MAKELONG((short) nPos, 0)
SendDlgItemMessage(hDlg,IDC_SPIN_POINTS,UDM_SETPOS,(WPARAM)0,(LPARAM) MAKELONG((short) 0, 0));
/**TYPE**/
	CheckRadioButton(hDlg,IDC_R_SPLINE,IDC_R_POINT,IDC_R_SPLINE);

	//Disable buttons
	EnableWindow(GetDlgItem(hDlg,IDC_B_SAVEOUTPUT),FALSE);
	EnableWindow(GetDlgItem(hDlg,IDC_B_DELETEPATH),FALSE);
	EnableWindow(GetDlgItem(hDlg,IDC_B_PATHCOLOR),FALSE);
	EnableWindow(GetDlgItem(hDlg,IDC_B_DELETEPOINT),FALSE);
	EnableWindow(GetDlgItem(hDlg,IDC_B_EDITPATHAPPLY),FALSE);
}
//NEW PATH
BOOL CALLBACK ProcDlgNewPath(HWND hwnd,UINT uMsg,WPARAM wParam,LPARAM lParam);

int DoNewPathDialog()
{
	return 	DialogBox(g_hInst,MAKEINTRESOURCE(IDD_NEWPATH),g_hMainWindow,(DLGPROC)ProcDlgNewPath);
}

void dbGetNewPath(HWND hDlg);
void dbSetNewPath(HWND hDlg);
void dbClearNewPath(HWND);


static int newIType;
static VECTOR newStartVec;
static int newNumRand;

BOOL CALLBACK ProcDlgNewPath(HWND hwndDlg,	// handle to dialog box
	UINT uMsg,	// message
    WPARAM wParam,	// first message parameter
    LPARAM lParam 	// second message parameter
   )
{
WORD wNotifyCode;
int idButton;
SPLINE* pSpline;

 switch (uMsg) {
 		case WM_INITDIALOG:
			dbClearNewPath(hwndDlg);
      	dbSetNewPath(hwndDlg);
			return TRUE;
      case WM_COMMAND:
		   wNotifyCode = HIWORD(wParam);
		 if(wNotifyCode == BN_CLICKED)
         {
			 //Catch clicks on radio buttons and stuff
			 idButton = (int) LOWORD(wParam);
		}

            switch (LOWORD(wParam))
            {
                case IDOK:
                	  dbGetNewPath(hwndDlg);
					  AddSpline(newIType,newNumRand,false);//	break;
					  pSpline = SplineList.GetNthObj(SplineList.GetNumObjs()-1);
					  pSpline->Control.push_back(newStartVec);//
                    EndDialog(hwndDlg, wParam);
                    return TRUE;
                case IDCANCEL:
                		EndDialog(hwndDlg, wParam);
                	return TRUE;
				case IDC_NEWPATHHELP:
					DoHelpDialog(HELP_NEWPATH);
				return TRUE;
				case IDC_B_GENERATERAND:
					dbGetNewPath(hwndDlg);
					AddSpline(newIType,newNumRand,true);//	break;
					EndDialog(hwndDlg, wParam);
				return TRUE;
				default:
					break;
            }
    }
    return FALSE;
}

void dbGetNewPath(HWND hDlg)
{
	char sbuf[64];
	BOOL bRes;

	/**GENERATE RANDOM**/
   		//Retrieve number of output points to generate
	newNumRand = GetDlgItemInt(hDlg,IDC_E_NUMRANDOM,&bRes,FALSE);

   		//clear 
	GetDlgItemText(hDlg,IDC_E_STARTPNTX,sbuf,64);
	newStartVec.x = atof(sbuf);
   		//clear 
	GetDlgItemText(hDlg,IDC_E_STARTPNTY,sbuf,64);
	newStartVec.y = atof(sbuf);
   		//clear 
	GetDlgItemText(hDlg,IDC_E_STARTPOINTZ,sbuf,64);
	newStartVec.z = atof(sbuf);
/**TYPE**/

	bRes = IsDlgButtonChecked(hDlg,IDC_R_NEWSPLINE);
	if(FALSE == bRes)
	{
		bRes = IsDlgButtonChecked(hDlg,IDC_R_NEWBEIZER);
		if(FALSE == bRes)
		{
			bRes = IsDlgButtonChecked(hDlg,IDC_R_NEWLINE);
			if(TRUE == bRes)
				newIType = TPATH_LINE;//NEWLINE CHOSEN
			else
				newIType = TPATH_POINT;//NEWPOINTS
		}
		else
			newIType = TPATH_BEIZER;//NEWBEIZER CHOSEN
	}
	else
		newIType = TPATH_SPLINE;//NEWSPLINE CHOSEN

}
void dbSetNewPath(HWND hDlg)
{
	//dbClearNewPath(hDlg);
	EnableWindow(GetDlgItem(hDlg,IDC_B_GENERATERAND),TRUE);
}
void dbClearNewPath(HWND hDlg)
{
	/**MISCELLANEOUS**/
		//clear 
   SetDlgItemText(hDlg,IDC_E_NUMRANDOM,"8");

   		//clear 
   SetDlgItemText(hDlg,IDC_E_STARTPNTX,"0.0");
   		//clear 
   SetDlgItemText(hDlg,IDC_E_STARTPNTY,"0.0");
   		//clear 
   SetDlgItemText(hDlg,IDC_E_STARTPOINTZ,"0.0");

	//Set default radio pressed
	CheckRadioButton(hDlg,IDC_R_NEWSPLINE,IDC_R_NEWPOINT,IDC_R_NEWSPLINE);
	//Disable buttons
	EnableWindow(GetDlgItem(hDlg,IDC_B_GENERATERAND),FALSE);

}
//EDIT SCENERY
BOOL CALLBACK ProcDlgEditProps(HWND hwnd,UINT uMsg,WPARAM wParam,LPARAM lParam);

int DoEditPropsDialog()
{
	return 	DialogBox(g_hInst,MAKEINTRESOURCE(IDD_EDITSCENERY),g_hMainWindow,(DLGPROC)ProcDlgEditProps);
}

void dbGetEditProps(HWND hDlg);
void dbClearEditProps(HWND hDlg);
void dbSetEditProps(HWND);

BOOL CALLBACK ProcDlgEditProps(HWND hwndDlg,	// handle to dialog box
	UINT uMsg,	// message
    WPARAM wParam,	// first message parameter
    LPARAM lParam 	// second message parameter
   )
{
WORD wNotifyCode;
int idButton;

 switch (uMsg) {
 		case WM_INITDIALOG:
			dbClearEditProps(hwndDlg);
      	dbSetEditProps(hwndDlg);
			return TRUE;
      case WM_COMMAND:
		   wNotifyCode = HIWORD(wParam);
		 if(wNotifyCode == BN_CLICKED)
         {
			 //Catch clicks on radio buttons and stuff
			 idButton = (int) LOWORD(wParam);
		}
		          //Check if comboxbox selection has changed
         if(CBN_SELCHANGE == wNotifyCode)
         {
            idButton = SendDlgItemMessage(hwndDlg,IDC_C_PROPS,CB_GETCURSEL ,0,0);
			if(CB_ERR!= idButton)
			{
			dbSetEditProps(hwndDlg);
			}
		 }
            switch (LOWORD(wParam))
            {
                case IDOK:
                	  dbGetEditProps(hwndDlg);
                    EndDialog(hwndDlg, wParam);
                    return TRUE;
                case IDCANCEL:
                		EndDialog(hwndDlg, wParam);
                	return TRUE;
				case IDC_B_PROPCOLOR:
					//get index of selected
					idButton = SendDlgItemMessage(hwndDlg,IDC_C_PROPS,CB_GETCURSEL ,0,0);
					if(idButton!=CB_ERR)
					{
						t3DModel* pt;
						pt = PropList.GetNthObj(idButton);
						tMaterialInfo* pMat;
					//if no mat then make one
					//	else change mat zero

					if(0 == pt->pMaterials.size())break;

						pMat = &pt->pMaterials[0];
					
					crColor = RGB(pMat->color[0],pMat->color[1],pMat->color[2]);//Set initial color
					BOOL bRes = DoCommonGetColor("Choose Prop Color",&crColor);
					if(bRes)
					{
						pMat->color[0] = GetRValue(crColor);
						pMat->color[1] = GetGValue(crColor);
						pMat->color[2] = GetBValue(crColor);
						dbSetEditProps(hwndDlg);
					}
					}
				break;
				case IDC_B_DELETEPROP:
					idButton = SendDlgItemMessage(hwndDlg,IDC_C_PROPS,CB_GETCURSEL ,0,0);
					if(idButton!=CB_ERR)
					{
						t3DModel* pt;
						pt = PropList.GetNthObj(idButton);
						if(pt)
						{
							PropList.RemoveObj(pt->Id);
							dbClearEditProps(hwndDlg);
							SendDlgItemMessage(hwndDlg,IDC_C_PROPS,CB_SETCURSEL,(WPARAM)0,0);
      						dbSetEditProps(hwndDlg);

						}
					}
				break;
				case IDC_B_SCENERYAPPLY://update dialog info NOW
					dbGetEditProps(hwndDlg);
				break;
            }
    }
    return FALSE;
}

void dbGetEditProps(HWND hDlg)
{
	char sbuf[64];
	int  curSel;

	/**MISCELLANEOUS**/

//get currently select combo box index
	curSel = SendDlgItemMessage(hDlg,IDC_C_PROPS,CB_GETCURSEL,(WPARAM)0,0);
	if(curSel == CB_ERR)return;//check if something is selected

	t3DModel* pModel = PropList.GetNthObj(curSel);
	if(NULL == pModel)return;
	/**POINTS**/
   		//clear 
	GetDlgItemText(hDlg,IDC_E_TRANSX,sbuf,64);
	pModel->translate.x = atof(sbuf);
   		//clear 
	GetDlgItemText(hDlg,IDC_E_TRANSY,sbuf,64);
	pModel->translate.y = atof(sbuf);
   		//clear 
	GetDlgItemText(hDlg,IDC_E_TRANSZ,sbuf,64);
	pModel->translate.z = atof(sbuf);
   		//clear 
	GetDlgItemText(hDlg,IDC_E_ROTX,sbuf,64);
	pModel->rotate.x = atof(sbuf);
   		//clear 
	GetDlgItemText(hDlg,IDC_E_ROTY,sbuf,64);
	pModel->rotate.y = atof(sbuf);
   		//clear 
	GetDlgItemText(hDlg,IDC_E_ROTZ,sbuf,64);
	pModel->rotate.z = atof(sbuf);
   		//clear 
	GetDlgItemText(hDlg,IDC_E_SCALEX,sbuf,64);
	pModel->scale.x = atof(sbuf);
   		//clear 
	GetDlgItemText(hDlg,IDC_E_SCALEY,sbuf,64);
		pModel->scale.y = atof(sbuf);
  		//clear 
	GetDlgItemText(hDlg,IDC_E_SCALEZ,sbuf,64);
		pModel->scale.z = atof(sbuf);
/**TYPE**/
	pModel->bWireFrame = (bool)IsDlgButtonChecked(hDlg,IDC_CHK_WIREFRAME);
	pModel->bLit = (bool)IsDlgButtonChecked(hDlg,IDC_CHK_PROPLIGHT);

}
void dbSetEditProps(HWND hDlg)
{
	char sbuf[64];
	//BOOL bRes;
	int  curSel;
	//float coord;

	//dbClearEditProps(hDlg);
	EnableWindow(GetDlgItem(hDlg,IDC_B_SCENERYAPPLY),TRUE);
	EnableWindow(GetDlgItem(hDlg,IDC_B_DELETEPROP),TRUE);
	EnableWindow(GetDlgItem(hDlg,IDC_B_PROPCOLOR),TRUE);
	/**MISCELLANEOUS**/

//get currently select combo box index
	curSel = SendDlgItemMessage(hDlg,IDC_C_PROPS,CB_GETCURSEL,(WPARAM)0,0);
	if(curSel == CB_ERR)return;//check if something is selected

	t3DModel* pModel = PropList.GetNthObj(curSel);
	if(NULL == pModel)return;

	/**MISCELLANEOUS**/
		//clear 
   SetDlgItemText(hDlg,IDC_STATIC_PROP_NAME,pModel->strName);
   		//clear 
   sprintf(sbuf,"%i",pModel->pObject.size());
   SetDlgItemText(hDlg,IDC_STATIC_NUMOBJS,sbuf);
   		//clear 
   sprintf(sbuf,"%i",pModel->pMaterials.size());
   SetDlgItemText(hDlg,IDC_STATIC_NUMMATS,sbuf);
   //
   CheckDlgButton(hDlg,IDC_CHK_WIREFRAME,(pModel->bWireFrame)?BST_CHECKED:BST_UNCHECKED);
//
	CheckDlgButton(hDlg,IDC_CHK_PROPLIGHT,(pModel->bLit)?BST_CHECKED:BST_UNCHECKED);
	//clear path combo list
	//SendDlgItemMessage(hDlg,IDC_C_PROPS,CB_RESETCONTENT,(WPARAM)0,0);
	/**ORIENTATION**/
		//clear 
	sprintf(sbuf,"%5.2f",pModel->translate.x);
   SetDlgItemText(hDlg,IDC_E_TRANSX,sbuf);
   		//clear 
   sprintf(sbuf,"%5.2f",pModel->translate.y);
   SetDlgItemText(hDlg,IDC_E_TRANSY,sbuf);
   		//clear 
   sprintf(sbuf,"%5.2f",pModel->translate.z);
   SetDlgItemText(hDlg,IDC_E_TRANSZ,sbuf);
   		//clear 
   sprintf(sbuf,"%5.2f",pModel->rotate.x);
   SetDlgItemText(hDlg,IDC_E_ROTX,sbuf);
   		//clear 
   sprintf(sbuf,"%5.2f",pModel->rotate.y);
   SetDlgItemText(hDlg,IDC_E_ROTY,sbuf);
   		//clear 
   sprintf(sbuf,"%5.2f",pModel->rotate.z);
   SetDlgItemText(hDlg,IDC_E_ROTZ,sbuf);
   		//clear 
   sprintf(sbuf,"%5.2f",pModel->scale.x);
   SetDlgItemText(hDlg,IDC_E_SCALEX,sbuf);
   		//clear 
   sprintf(sbuf,"%5.2f",pModel->scale.y);
   SetDlgItemText(hDlg,IDC_E_SCALEY,sbuf);
   		//clear 
   sprintf(sbuf,"%5.2f",pModel->scale.z);
   SetDlgItemText(hDlg,IDC_E_SCALEZ,sbuf);
}
void dbClearEditProps(HWND hDlg)
{
int iLoop;
char cbBuffer[96];

	//Fill Combo box (Eight lights in OpenGL)
         for(iLoop = 0;iLoop < PropList.GetNumObjs();iLoop++)
         {
         	sprintf(cbBuffer,"%i",iLoop);  
         	SendDlgItemMessage(hDlg,IDC_C_PROPS,CB_ADDSTRING,0,(LPARAM) (LPCTSTR)cbBuffer);
         }
         SendDlgItemMessage(hDlg,IDC_C_PROPS,CB_SETCURSEL,(WPARAM)0,0);
	/**MISCELLANEOUS**/
		//clear 
   SetDlgItemText(hDlg,IDC_STATIC_PROP_NAME,"");
   		//clear 
   SetDlgItemText(hDlg,IDC_STATIC_NUMOBJS,"");
   		//clear 
   SetDlgItemText(hDlg,IDC_STATIC_NUMMATS,"");
   //
	CheckDlgButton(hDlg,IDC_CHK_WIREFRAME,BST_UNCHECKED);
//
	CheckDlgButton(hDlg,IDC_CHK_PROPLIGHT,BST_UNCHECKED);
	//clear path combo list
	//SendDlgItemMessage(hDlg,IDC_C_PROPS,CB_RESETCONTENT,(WPARAM)0,0);
	/**ORIENTATION**/
		//clear 
   SetDlgItemText(hDlg,IDC_E_TRANSX,"");
   		//clear 
   SetDlgItemText(hDlg,IDC_E_TRANSY,"");
   		//clear 
   SetDlgItemText(hDlg,IDC_E_TRANSZ,"");
   		//clear 
   SetDlgItemText(hDlg,IDC_E_ROTX,"");
   		//clear 
   SetDlgItemText(hDlg,IDC_E_ROTY,"");
   		//clear 
   SetDlgItemText(hDlg,IDC_E_ROTZ,"");
   		//clear 
   SetDlgItemText(hDlg,IDC_E_SCALEX,"");
   		//clear 
   SetDlgItemText(hDlg,IDC_E_SCALEY,"");
   		//clear 
   SetDlgItemText(hDlg,IDC_E_SCALEZ,"");

	//Disable buttons
	EnableWindow(GetDlgItem(hDlg,IDC_B_SCENERYAPPLY),FALSE);
	EnableWindow(GetDlgItem(hDlg,IDC_B_DELETEPROP),FALSE);
	EnableWindow(GetDlgItem(hDlg,IDC_B_PROPCOLOR),FALSE);

}
//ABOUT
/*
//For about dialog

*/
static HICON hImage;
BOOL CALLBACK ProcDlgAbout(HWND hwnd,UINT uMsg,WPARAM wParam,LPARAM lParam);


int DoAboutDialog()
{
	return 	DialogBox(g_hInst,MAKEINTRESOURCE(IDD_ABOUT),g_hMainWindow,(DLGPROC)ProcDlgAbout);
}
BOOL CALLBACK ProcDlgAbout(HWND hwndDlg,	// handle to dialog box
	UINT uMsg,	// message
    WPARAM wParam,	// first message parameter
    LPARAM lParam 	// second message parameter
   )
{
int fImgType;

 switch (uMsg) {
 		case WM_INITDIALOG:
      fImgType=IMAGE_ICON;
      (HICON)hImage = LoadIcon(g_hInst,MAKEINTRESOURCE(IDI_ICON_INFO));
	  if(NULL == hImage)TRACE("COULD NOT LOAD IDC_ICON_INFO");
      SendDlgItemMessage(hwndDlg,IDC_STATIC_ABOUTIMG,STM_SETIMAGE,(WPARAM)fImgType,(LPARAM)hImage);
			return TRUE;
      case WM_COMMAND:


            switch (LOWORD(wParam))
            {
                case IDOK:

                    EndDialog(hwndDlg, wParam);
                    return TRUE;
            }
		break;
		case WM_DESTROY:
		DeleteObject(hImage);	//Necessary?
		return FALSE;
    }
    return FALSE;
}
//HELP
static char* sHelpText1="New Path\nWork in Progress";
static char* sHelpText2="Edit Path\nWork in Progress";
static char* sHelpText3="Options\nWork in Progress";
static char* sHelpText4="General Program Help\nWork in Progress";
static char* sHelpText5="Error Dude\nWork in Progress";
//static HBITMAP hHelpBM;
static int iWhichHelp;
BOOL CALLBACK ProcDlgHelp(HWND hwnd,UINT uMsg,WPARAM wParam,LPARAM lParam);

int DoHelpDialog(int whichhelptext)
{
	iWhichHelp = whichhelptext;
	return 	DialogBox(g_hInst,MAKEINTRESOURCE(IDD_HELP),g_hMainWindow,(DLGPROC)ProcDlgHelp);
}
BOOL CALLBACK ProcDlgHelp(HWND hwndDlg,	// handle to dialog box
	UINT uMsg,	// message
    WPARAM wParam,	// first message parameter
    LPARAM lParam 	// second message parameter
   )
{
//int fImgType;
//IDC_STATIC_HELPTXT
char* pHelpStr;
 switch (uMsg) {
 		case WM_INITDIALOG:
    //  fImgType=IMAGE_BITMAP;
     // (HBITMAP)hHelpBM = LoadBitmap(gInstance,MAKEINTRESOURCE(IDB_BITMAP1));
     // SendDlgItemMessage(hwndDlg,IDC_STATIC,STM_SETIMAGE,fImgType,hImage);
// Load
				if(iWhichHelp == 0)
				pHelpStr = sHelpText1;
				else if(iWhichHelp == 1)
				pHelpStr = sHelpText2;
				else if(iWhichHelp == 2)
				pHelpStr = sHelpText3;
				else if(iWhichHelp == 3)
				pHelpStr = sHelpText4;
				else
					pHelpStr = sHelpText4;
SetDlgItemText(hwndDlg,IDC_STATIC_HELPTXT,pHelpStr);
			return TRUE;
      case WM_COMMAND:


            switch (LOWORD(wParam))
            {
                case IDCANCEL:
	
                    EndDialog(hwndDlg, wParam);
                    return TRUE;
            }
		break;
	case WM_DESTROY:
//				DeleteObject(hHelpBM);	//Necessary?
		return 0;
    }
    return FALSE;
}

//CHOSE COLOR	COMMON DIALOG
static COLORREF crCustom[16];	//
static char* strColorCaption = "Choose a color";
static CHOOSECOLOR tCC;
UINT APIENTRY DlgProcColorHook(HWND,UINT,WPARAM,LPARAM);

BOOL DoCommonGetColor(char* wincaption,COLORREF* initcolor)
{
	if(NULL == initcolor)return FALSE;
	tCC.lStructSize = sizeof(CHOOSECOLOR);
	tCC.hwndOwner = g_hMainWindow;
	tCC.rgbResult = *initcolor;
	tCC.lpCustColors = crCustom;
	tCC.Flags = CC_ENABLEHOOK|CC_RGBINIT;
	if(NULL == wincaption)wincaption = strColorCaption;
	tCC.lCustData = (long)wincaption;
	tCC.lpfnHook = DlgProcColorHook;

	BOOL res =  ChooseColor(&tCC);
	*initcolor = tCC.rgbResult;

return res;
}

UINT APIENTRY DlgProcColorHook(

    HWND hdlg,	// handle to the dialog box window
    UINT uiMsg,	// message identifier
    WPARAM wParam,	// message parameter
    LPARAM lParam 	// message parameter
   )
{
	CHOOSECOLOR* pCC;

	 switch (uiMsg) {
 		case WM_INITDIALOG:
			pCC = (CHOOSECOLOR*)lParam;
			SetWindowText(hdlg,(const char*)pCC->lCustData);
			return TRUE;
		default:
		break;
    }

    return FALSE;
}
//Multipurpose IO UI
//--local prototype
BOOL OpenSomeFile(char *open_name_buffer,char* strExt,const char* strFilter);
BOOL SaveAsSomeFile(char *save_file_name,const char* strExt);
//TODO: Have multiply extension per line ie Supproted file(*...).pp .pp )
static char* pscGrinderFilter = "Path Files(*.SPO)\0*.spo\0Spline Files(*.SPN)\0*.spn\0All Files (*.*)\0*.*\0\0";
static char* psc3DmodelFilter = "3DS Files(*.3DS)\0*.3ds\0Obj Files(*.OBJ)\0*.obj\0All Files (*.*)\0*.*\0\0";
static char* pscTextureFilter = "Targa Files(*.TGA)\0*.tga\0Bitmap Files(*.BMP)\0*.bmp\0All Files (*.*)\0*.*\0\0";
//TODO:Above - since we are using the DevIL image library, many more formats are supported then the filter specifies
BOOL GetOpenPathFilename(char* strOpenBuf)
{
	return OpenSomeFile(strOpenBuf,NULL,pscGrinderFilter);
}
BOOL GetOpenPropFilename(char* strOpenBuf,char* strExtBuf)
{
	if(NULL == strExtBuf)return NULL;
	return OpenSomeFile(strOpenBuf,strExtBuf,psc3DmodelFilter);
}
BOOL GetOpenImageFilename(char* strOpenBuf,char* strExtBuf)
{
	if(NULL == strExtBuf)return NULL;
	return OpenSomeFile(strOpenBuf,strExtBuf,pscTextureFilter);
}
//Open a map (in .GAF format)
BOOL OpenSomeFile(char *open_name_buffer,char* strExt,const char* strFilter)
{
char fbuffer[_MAX_PATH];
BOOL rval;
OPENFILENAME lpofn;

	if(NULL == open_name_buffer)return FALSE;

//Fill in File structure
	memset(fbuffer,0,_MAX_PATH);
	lpofn.lStructSize = sizeof(OPENFILENAME);
	lpofn.hwndOwner = g_hMainWindow;
	lpofn.hInstance = NULL;
	lpofn.lpstrFilter = strFilter;//pscGrinderFilter;
	lpofn.lpstrCustomFilter = NULL;
	lpofn.nMaxCustFilter = 0;
	lpofn.nFilterIndex = 0;
	lpofn.lpstrFile = fbuffer;
	lpofn.nMaxFile = _MAX_PATH;
	lpofn.lpstrFileTitle = NULL;
	lpofn.nMaxFileTitle = _MAX_FNAME + _MAX_EXT;
	lpofn.lpstrInitialDir = NULL;
	lpofn.lpstrTitle = NULL;    //default "Open"
	lpofn.Flags = 0;
	lpofn.nFileOffset = 0;
	lpofn.nFileExtension = 0;
	lpofn.lpstrDefExt = "";
	lpofn.lCustData = 0l;
	lpofn.lpfnHook = NULL;
	lpofn.lpTemplateName = NULL;

	//GET FILENAME
	rval =  GetOpenFileName(&lpofn); 	// address of structure with initialization data
	if (rval == FALSE)return FALSE;	//User cancel or error

    //save entire path
    strcpy(&open_name_buffer[0],lpofn.lpstrFile);
    open_name_buffer[strlen(lpofn.lpstrFile)]=NULL;
	//save extension 
	if(NULL != strExt)
	{
		strcpy(strExt,&lpofn.lpstrFile[lpofn.nFileExtension]);
	}
    TRACE("In OpenSomeFile(), Attempting to open :%s",open_name_buffer);

  return TRUE;
}
#include <memory.h>
BOOL GetSavePathFileName(char* strSaveBuf)
{
	return SaveAsSomeFile(strSaveBuf,"spo");
}
BOOL GetSaveWorkspaceFileName(char* strSaveBuf)
{
	return SaveAsSomeFile(strSaveBuf,"spc");
}
//get a file name to save undo
BOOL SaveAsSomeFile(char *save_file_name,const char* strExt)
{
OPENFILENAME lpofn ;
char fbuffer[_MAX_PATH];
//char sExt[8];
BOOL rval;



//         strcpy(sExt,"spo");	//Do not prefix a period
 

	memset(fbuffer,0,_MAX_PATH);
//Fill in File structure
	lpofn.lStructSize = sizeof(OPENFILENAME);
	lpofn.hwndOwner = g_hMainWindow;
	lpofn.hInstance = NULL;
	lpofn.lpstrFilter = pscGrinderFilter;
	lpofn.lpstrCustomFilter = NULL;
	lpofn.nMaxCustFilter = 0;
	lpofn.nFilterIndex = 0;
	lpofn.lpstrFile = fbuffer;
	lpofn.nMaxFile = _MAX_PATH;
	lpofn.lpstrFileTitle = NULL;
	lpofn.nMaxFileTitle = _MAX_FNAME + _MAX_EXT;
	lpofn.lpstrInitialDir = NULL;
	lpofn.lpstrTitle = NULL; //default "Save As"
	lpofn.Flags = 0;
	lpofn.nFileOffset = 0;
	lpofn.nFileExtension = 0;
	lpofn.lpstrDefExt = strExt;//sExt;
	lpofn.lCustData = 0l;
	lpofn.lpfnHook = NULL;
	lpofn.lpTemplateName = NULL;

   //Get new filename
	rval =  GetSaveFileName(&lpofn); 	// address of structure with initialization data
   if(rval ==  0)return FALSE;			//user choose to cancel operation

    strcpy(&save_file_name[0],lpofn.lpstrFile);

    TRACE("In SaveAsSomeFile, Attempting to save :%s",save_file_name);

    return TRUE;
}