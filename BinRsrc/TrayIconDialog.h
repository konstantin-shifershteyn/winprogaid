/* *********************************************************************
 * WinProgAid Toolkit for LabVIEW. Support DLL.
 * Copyright (C) 2009-2026 Konstantin Shifershteyn. All rights reserved.
 * Distributed under the terms of the MIT License.
 * ********************************************************************* */

#pragma once


/////////////////////////////////////////////////////////////////////////
// Timers

#define	WPA_TIMER_NONE		0
#define	WPA_TIMER_ONCE		1
#define	WPA_TIMER_PERIODIC	2

typedef struct {
	uInt32		type;		// 0=none, 1=once, 2=periodic
	LStrHandle	name;		// NULL if not a timer
	uInt32		time;		// delay or period
	UINT		nTimer;		// Windows Timer ID (SetTimer/KillTimer). Zero if timer stopped
	uInt32		ms_start;	// ticks at start
	uInt32		ms_event;	// ticks at event
	uInt32		ms_stop;	// ticks at stop
	uInt32		counter;	// event counter
	__timeb64	ts_start;	// timestamp at start
	__timeb64	ts_event;	// timestamp at event
	__timeb64	ts_stop;	// timestamp at stop
} TD_Timer;

typedef struct {
	int32		size;
	TD_Timer	data[1];
} TD_TimerArray, **TD_TimerArray_Hdl ;


/////////////////////////////////////////////////////////////////////////
// CWPA_MainDialog dialog

class CWPA_MainDialog : public CDialog
{
	DECLARE_DYNAMIC(CWPA_MainDialog)

public:
	CWPA_MainDialog(CWnd* pParent = NULL);   // standard constructor
	virtual ~CWPA_MainDialog();

	// =============================================
	HICON				m_hIcon;
	HMENU				m_hMenu;		//????????????
	NOTIFYICONDATA		m_TrayData;
	CString				m_ToolTip;
	CString				m_IconFile;
	int32				m_IconIndex;
	BOOL				m_EnableIcon;
	BOOL				m_EnableEvents_Icon;
	BOOL				m_EnableEvents_Timer;
	BOOL				m_EnableEvents_System;
	CString				m_BalloonID0;
	CString				m_BalloonID;
	BOOL				m_BalloonActive;
	BOOL				m_BalloonShown;

	LVUserEventRef		m_LVUserEvent;	// it holds LabVIEW User Event Refnum
	TD_TimerArray_Hdl	m_Timers;		// it's LabVIEW array to hold Timers status
	int32				m_TimerArrSize;

//30-01-2016
	UINT				m_GlobalMsgIDs[10];

	// *** Functions
	void	ReleaseAllWindowData		(void);

	void	SetTrayNotificationVersion	(void);
	void	SetTrayNotificationIcon		(BOOL set);
	void	UpdateTrayNotificationIcon	(void);
	void	PresetTrayIconInfo			(NOTIFYICONDATA *pNID = NULL);
	BOOL	TrayIconInfoMessage			(CString title, CString msg, DWORD Flags, UINT Timeout = 10);

	// *** Communication to LabVIEW
	MgErr	LV_Post_WinProgAid_Event	(uInt32 reason, CString msg);
	MgErr	LV_Post_WinProgAid_EventLVS	(uInt32 reason, LStrHandle msg);

	// *** Timers support functions
	MgErr		TimerArray_Create();
	MgErr		TimerArray_Destroy();

	//D_Timer *	Timer_FindID(UINT nTimer);
	TD_Timer *	Timer_FindID(UINT_PTR nTimer);
	TD_Timer *	Timer_FindFree(int32 *idx = NULL);
	TD_Timer *	Timer_FindName(LStrHandle name, int32 *idx = NULL);

	MgErr	Timer_GetNames(LVA1STR_Hdl	TimerIdArray);
	MgErr	Timer_Start(uInt32 type, LStrHandle name, uInt32 timeout);
	MgErr	Timer_Stop(LStrHandle name);
	MgErr	Timer_Destroy(LStrHandle name);

	MgErr	Timer_StartLow(TD_Timer *timer, UINT nTimer, uInt32 type, LStrHandle name, uInt32 timeout);
	MgErr	Timer_StopLow(TD_Timer *timer);
	MgErr	Timer_DestroyLow(TD_Timer *timer);

	// =============================================

// Dialog Data
	enum { IDD = IDD_DIALOG_TRAY };

protected:
	virtual void	DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual	BOOL	OnWndMsg(UINT message, WPARAM wParam, LPARAM lParam, LRESULT *pResult);

// Implementation
	virtual BOOL	OnInitDialog();
	afx_msg void	OnDestroy();
	afx_msg	void	OnEndSession(BOOL);
//	afx_msg	BOOL	OnQueryEndSession(void);
	afx_msg	void	OnCancel();
	//afx_msg	void	OnTimer(UINT nIDEvent);
	afx_msg	void	OnTimer(UINT_PTR nIDEvent);

	//--
	afx_msg LRESULT	On_WM_TrayNotify	(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT	On_WM_PowerBroadcast(WPARAM wParam, LPARAM lParam);

//	afx_msg	void	OnMenuSelection		(UINT MenuId);
//	afx_msg LRESULT	On_WM_CancelMode	(WPARAM wParam, LPARAM lParam);


	DECLARE_MESSAGE_MAP()
public:
//	int m_Number;
//	int m_LVUERef;
};
