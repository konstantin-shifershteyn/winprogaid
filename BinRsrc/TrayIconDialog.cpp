/* *********************************************************************
 * WinProgAid Toolkit for LabVIEW. Support DLL.
 * Copyright (C) 2009-2026 Konstantin Shifershteyn. All rights reserved.
 * Distributed under the terms of the MIT License.
 * ********************************************************************* */

#include "stdafx.h"
#include "General.h"


// CWPA_MainDialog dialog

IMPLEMENT_DYNAMIC(CWPA_MainDialog, CDialog)

// *** CONSTRUCTOR
CWPA_MainDialog::CWPA_MainDialog(CWnd* pParent /*=NULL*/)
	: CDialog(CWPA_MainDialog::IDD, pParent)
{
	m_EnableIcon			= true;
	m_EnableEvents_Icon		= true;
	m_EnableEvents_Timer	= true;
	m_EnableEvents_System	= true;

	m_LVUserEvent	= NULL;
	m_hMenu			= NULL;		//????
	m_hIcon			= NULL;
	m_IconFile		= "";
	m_IconIndex		= 0;
	m_ToolTip		= "";
	m_BalloonID0	= "";
	m_BalloonID		= "";
	m_BalloonActive	= false;
	m_BalloonShown	= false;

	m_Timers		= NULL;
	m_TimerArrSize	= 64;
	m_TrayData		= {0};

	for (int i=0; i < sizeof(m_GlobalMsgIDs)/sizeof(m_GlobalMsgIDs[0]); i++) {
		m_GlobalMsgIDs[i] = 0;
	}

//	m_Number	= 0;
//	m_LVUERef	= 0;
}

// *** DESTRUCTOR
CWPA_MainDialog::~CWPA_MainDialog()
{
}

//#########################################################################################

void CWPA_MainDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
//	DDX_Text(pDX, IDC_EDIT_NUMBER	, m_Number);
//	DDX_Text(pDX, IDC_EDIT_LVUEREF	, m_LVUERef);
}

BEGIN_MESSAGE_MAP(CWPA_MainDialog, CDialog)
	//dfsd
	ON_WM_TIMER()
	ON_WM_DESTROY()
	ON_WM_ENDSESSION()
//	ON_WM_QUERYENDSESSION()
	//---
	ON_MESSAGE(WM_TID_TRAY_MESSAGE,		On_WM_TrayNotify)
	ON_MESSAGE(WM_POWERBROADCAST,		On_WM_PowerBroadcast)
	//---
//	ON_MESSAGE(WM_CANCELMODE,			On_WM_CancelMode)
//	ON_COMMAND_RANGE(0x4000,	0x7000,	OnMenuSelection)
END_MESSAGE_MAP()


//#########################################################################################

BOOL CWPA_MainDialog::OnWndMsg(UINT message, WPARAM wParam, LPARAM lParam, LRESULT *pResult)
{
//Beep(1000,100);
	for (int i=0; i < sizeof(m_GlobalMsgIDs)/sizeof(m_GlobalMsgIDs[0]); i++) {
		if ((m_GlobalMsgIDs[i] > 0) && (message == m_GlobalMsgIDs[i]))
		{
			//Beep(1000,100);
			CString	msg;
			msg.Format("%04X=%X:%X Global Message", message, wParam, lParam);
			LV_Post_WinProgAid_Event(LVUER_WindowsMessage, msg);
			break;
		}
	}
	return CDialog::OnWndMsg(message, wParam, lParam, pResult);
}


/*
// ???????????????????????????????????????????????????????????????????
LRESULT CWPA_MainDialog::On_WM_CancelMode(WPARAM wParam, LPARAM lParam)
// ???????????????????????????????????????????????????????????????????
{
//	if (m_hMenu)
		Beep(1000, 20);

	return 1;
}
// ???????????????????????????????????????????????????????????????????
void CWPA_MainDialog::OnMenuSelection(UINT MenuId)
// ???????????????????????????????????????????????????????????????????
{
	CString	msg;
	msg.Format(_T("Menu ID = 0x%x"), MenuId);
//	AfxMessageBox(msg);
	// --------------
	LVUserEventData	uedata;
	uedata.Reason	= LVUER_MenuSelection;
	uedata.MouseCoords.x = 0;
	uedata.MouseCoords.y = 0;
	if ( ! LVStr_CreateFromMem(&(uedata.Message), (char*)(LPCTSTR)msg, -1) ) {
		PostLVUserEvent(*m_LVUserEvent, &uedata);
		LVStr_Dispose(&(uedata.Message));
	}
}
*/

// CWPA_MainDialog message handlers

// ================================================
// "Initialize Dialog" event handler
// ================================================
BOOL CWPA_MainDialog::OnInitDialog(void)
{
	CDialog::OnInitDialog();

	// *** Create timers array
	TimerArray_Create();

	// *** Add notification icon to the system tray
	SetTrayNotificationIcon(true);

//	UpdateData(false); 

	return TRUE;  // return TRUE  unless you set the focus to a control
}

// -----------------------------------------------
void CWPA_MainDialog::ReleaseAllWindowData(void)
// -----------------------------------------------
{
	// *** Destroy Timers array
	if (m_Timers)	{	TimerArray_Destroy();	m_Timers = NULL;	}
	// *** Destroy Menu if any
	if (m_hMenu)	{	DestroyMenu(m_hMenu);	m_hMenu = NULL;		}
	// *** Destroy Icon if any
	if (m_hIcon)	 {	DestroyIcon(m_hIcon);	m_hIcon = NULL;		}
}

// ===================================
// OnDestroy event handler
// ===================================
void CWPA_MainDialog::OnDestroy(void) 
{
//AfxMessageBox("OnDestroy");

	// *** Delete notification icon
	m_EnableIcon = false;
	SetTrayNotificationIcon(false);

	ReleaseAllWindowData();

	CDialog::OnDestroy();
}

// ===================================
// OnEndSession event handler
// ===================================
void CWPA_MainDialog::OnEndSession(BOOL bEnding )
{
	if (bEnding) {
//		LV_Post_WinProgAid_Event(LVUER_NoReason, "OnEndSession");
//		Beep(500,100);

		// *** Delete notification icon
		m_EnableIcon = false;
		SetTrayNotificationIcon(false);
		// *** release allocated resources
		ReleaseAllWindowData();
	}
	CDialog::OnEndSession(bEnding);
}

// ===================================
// OnQueryEndSession event handler
// ===================================
//BOOL CWPA_MainDialog::OnQueryEndSession(void)
//{
//	LV_Post_WinProgAid_Event(LVUER_NoReason, "OnQueryEndSession");
//Beep(1000,100);
//	return TRUE;
//}

// ===================================
// OnCancel event handler
// ===================================
void CWPA_MainDialog::OnCancel(void) 
{
	DestroyWindow();
}

// ================================================
// "OnTimer" event handler
// ================================================
//void CWPA_MainDialog::OnTimer(UINT nIDEvent)
void CWPA_MainDialog::OnTimer(UINT_PTR nIDEvent)
{
	TD_Timer	*timer = Timer_FindID(nIDEvent);
	if (timer) {
		// update timer statistics
		timer->counter += 1;
#pragma warning(suppress : 28159)	//next line only
		timer->ms_event	= WPA_GetTickCounter();
		_ftime64(&(timer->ts_event));
		// stop non-periodic timer
		if (timer->type != WPA_TIMER_PERIODIC) {
			Timer_StopLow(timer);
		}
		// generate LabVIEW event
		if (m_EnableEvents_Timer)
			LV_Post_WinProgAid_EventLVS(LVUER_Timer, timer->name);
	}
	else {
		if (m_EnableEvents_Timer)
			LV_Post_WinProgAid_Event(LVUER_Timer, "<unknown>");
	}
}

// ########################################################
// ############   TRAY NOTIFICATIONS HANDLER   ############
// ########################################################

LRESULT CWPA_MainDialog::On_WM_TrayNotify(WPARAM wParam, LPARAM lParam)
{
    UINT		uID		= (UINT) wParam; 
    UINT		uMsg	= (UINT) lParam; 
	uInt32		EventReason = 0;
	CString		EventMsg	= "";

    if (uID != 1)				return 0;
	if (!m_EnableEvents_Icon)	return 0;
  
    switch ( uMsg ) 
    {
	default:
		return 0;

	case NIN_BALLOONSHOW:
		m_BalloonID		= m_BalloonID0;
		EventReason		= LVUER_BalloonShow;
		EventMsg		= m_BalloonID;
		m_BalloonActive	= true;
		m_BalloonShown	= true;
		break;
	case NIN_BALLOONUSERCLICK:
		EventReason		= LVUER_BalloonClick;
		EventMsg		= m_BalloonID;
		m_BalloonID		= "";
		m_BalloonActive	= false;
		m_BalloonShown	= false;
		break;
	case NIN_BALLOONHIDE:
		EventReason		= LVUER_BalloonHide;
		EventMsg		= m_BalloonID;
		m_BalloonID		= "";
		m_BalloonActive	= false;
		m_BalloonShown	= false;
		break;
	case NIN_BALLOONTIMEOUT:
		EventReason		= LVUER_BalloonTimeout;
		EventMsg		= m_BalloonID;
		m_BalloonID		= "";
		m_BalloonActive	= false;
		m_BalloonShown	= false;
		break;

    case WM_LBUTTONDOWN:
		EventReason = LVUER_LButtonDown;
		break;
    case WM_RBUTTONDOWN:
    case WM_CONTEXTMENU:
		EventReason = LVUER_RButtonDown;
		break;
    }
	// Post User Event to LabVIEW
	LV_Post_WinProgAid_Event(EventReason, EventMsg);

	return 0; 
}

//#####################################################################################

LRESULT CWPA_MainDialog::On_WM_PowerBroadcast(WPARAM wParam, LPARAM lParam)
{
	CString	msg, info;

	if (!m_EnableEvents_System)
		goto out;

    switch ( wParam )
    {
	case PBT_APMPOWERSTATUSCHANGE:	info = "Power Status Changed";				break;
	case PBT_APMOEMEVENT:			info = "OEM Event";							break;
	case PBT_APMBATTERYLOW:			info = "Battery Low";						break;
	case PBT_APMQUERYSUSPEND:		info = "Query Suspend";						break;
	case PBT_APMQUERYSUSPENDFAILED:	info = "Query Suspend Failed";				break;
	case PBT_APMRESUMEAUTOMATIC:	info = "Resume Automatic";					break;
	case PBT_APMRESUMECRITICAL:		info = "Resume After Critical Suspension";	break;
	case PBT_APMRESUMESUSPEND:		info = "Resume After Suspension";			break;
	case PBT_APMSUSPEND:			info = "Suspending";						break;
	}
	msg.Format("%X:%X ", wParam, lParam);
	msg += info;
	LV_Post_WinProgAid_Event(LVUER_PowerEvent, msg);
out:
	return TRUE;
}

//#####################################################################################

void CWPA_MainDialog::SetTrayNotificationVersion(void)
{
	NOTIFYICONDATA	nid;
	nid.cbSize			= sizeof(NOTIFYICONDATA);
	nid.hWnd			= m_hWnd;
	nid.uID				= 1;
	nid.uFlags			= 0;
	nid.uVersion		= NOTIFYICON_VERSION;
	Shell_NotifyIcon(NIM_SETVERSION, &nid);
}


// ########################################################
//       SET/REMOVE/UPDATE TRAY NOTIFICATION ICON
// ########################################################

void CWPA_MainDialog::SetTrayNotificationIcon(BOOL set) 
{
	if (set && m_EnableIcon) {
		if (m_hIcon) {
			PresetTrayIconInfo();		// preset icon and tip string
			Shell_NotifyIcon(NIM_ADD, &m_TrayData);
		}
	}
	else {
//PresetTrayIconInfo();
		m_TrayData.hWnd	= m_hWnd;
		m_TrayData.uID	= 1;
		Shell_NotifyIcon(NIM_DELETE, &m_TrayData);
	}
}

// ########################################################
void CWPA_MainDialog::UpdateTrayNotificationIcon(void)
{
	NOTIFYICONDATA	nid;

	if (m_EnableIcon && m_hIcon) {

		PresetTrayIconInfo(&nid);
		nid.uFlags = NIF_ICON | NIF_TIP;

		if ( !Shell_NotifyIcon(NIM_MODIFY, &nid)) {
			SetTrayNotificationIcon(false);
			Sleep(50);
			SetTrayNotificationIcon(true);
		}
	}
}

// ########################################################
void CWPA_MainDialog::PresetTrayIconInfo(NOTIFYICONDATA *pNID)
{
	if (pNID == NULL)
		pNID = &(this->m_TrayData);

	pNID->cbSize			= sizeof(NOTIFYICONDATA);
	pNID->hWnd				= m_hWnd;
	pNID->uID				= 1;
	pNID->uCallbackMessage	= WM_TID_TRAY_MESSAGE;
	pNID->hIcon				= m_hIcon;

	pNID->uFlags			= NIF_ICON | NIF_MESSAGE | NIF_TIP;

	// Fill szTip buffer
	strncpy(pNID->szTip, (LPCTSTR)m_ToolTip, 64);	// tooltip is restricted to 64 chars (incl.zero)
	* (pNID->szTip + 63) = 0;
}

// #########################################################
BOOL CWPA_MainDialog::TrayIconInfoMessage(CString title, CString msg, DWORD Flags, UINT Timeout)
{
	NOTIFYICONDATA	nid;

	nid.cbSize			= sizeof(NOTIFYICONDATA);
	nid.hWnd			= m_hWnd;
	nid.uID				= 1;
	nid.uFlags			= NIF_INFO;

	nid.uTimeout		= Timeout;		// 10 seconds is minimum
	nid.dwInfoFlags		= Flags;	//NIIF_NONE | NIIF_NOSOUND;

	strncpy(nid.szInfoTitle, (LPCTSTR)title, 64);	nid.szInfoTitle[63] = 0;
	strncpy(nid.szInfo, (LPCTSTR)msg, 256);			nid.szInfo[255]		= 0;

	return Shell_NotifyIcon(NIM_MODIFY, &nid);
}

// ########################################################################################

// ===============================================
// Post LabVIEW User Event
// ===============================================
MgErr	CWPA_MainDialog::LV_Post_WinProgAid_Event(uInt32 reason, CString msg)
{
	MgErr	err = noErr;
	POINT	pt;
	LVUserEventData	uedata;

	uedata.Reason = reason;
	::GetCursorPos(&pt);
	uedata.MouseCoords.x = pt.x;
	uedata.MouseCoords.y = pt.y;
	err = LVStr_CreateFromMem(&(uedata.Message), (char*)(LPCTSTR)msg, -1);
	if (!err) {
		err = PostLVUserEvent(m_LVUserEvent, &uedata);
		LVStr_Dispose(&(uedata.Message));
	}
	return err;
}
// ===============================================
MgErr	CWPA_MainDialog::LV_Post_WinProgAid_EventLVS(uInt32 reason, LStrHandle msg)
{
	MgErr			err = noErr;
	POINT			pt;
	LVUserEventData	uedata;

	uedata.Reason		= reason;
	uedata.Message		= NULL;
	::GetCursorPos(&pt);
	uedata.MouseCoords.x = pt.x;
	uedata.MouseCoords.y = pt.y;
	err = LVStr_CopyOrCreate(&(uedata.Message), msg);
	if (!err) {
		err = PostLVUserEvent(m_LVUserEvent, &uedata);
		LVStr_Dispose(&(uedata.Message));
	}
	return err;
}
