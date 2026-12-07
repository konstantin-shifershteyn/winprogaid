/* *********************************************************************
 * WinProgAid Toolkit for LabVIEW. Support DLL.
 * Copyright (C) 2009-2026 Konstantin Shifershteyn. All rights reserved.
 * Distributed under the terms of the MIT License.
 * ********************************************************************* */

#pragma once


#include <sys/timeb.h>
#include "LabVIEW Support.h"
#include "WinProgAid.h"
#include "TrayIconDialog.h"

#pragma warning( disable : 4996 )	//#define	_CRT_SECURE_NO_DEPRECATE	1


// ===============================================
// Global data
// ===============================================
#define	__PRODUCT_NAME__	_T("WinProgAid LabVIEW support library")
#define	__COPYRIGHT__		_T("Copyright (C) 2009-2026, Konstantin Shifershteyn")

// ===============================================
extern	CString		gbl_ProgName;
extern	CString		gbl_ProgVersion;
extern	CString		gbl_ProgBuildDate;


// This is global scope master window. It is used as a parent window for every instance dialog
extern	CWnd	WPA_MainWin;

// Windows Message code used for Tray Icon notifications
#define		WM_TID_TRAY_MESSAGE		(WM_USER + 0x100)


// ==============================================
// Instance Manager data structures and functions
// ==============================================
#define		HANDLER_INSTANCE_SIGNATURE	((uInt32)'WPAI')

typedef	struct __HdlrInst {
	uInt32				signature;	
	CWPA_MainDialog 	*win;		// pointer to handler window
	struct __HdlrInst	*link;		// used to arrange a list of instances
} HandlerInstance;

// Critical Section object used by Instance Manager
extern	CRITICAL_SECTION	HdlrExec;

// the master pointer to list of handler instances (HandlerInstance)
extern	HandlerInstance *	HdlrList;

extern	void				InstMgr_List_AddHandler(HandlerInstance *inst);
extern	void				InstMgr_List_RemoveHandler(HandlerInstance *inst);
extern	HandlerInstance	*	InstMgr_CreateInstance(void);
extern	MgErr				InstMgr_TestHandler(HandlerInstance *inst);
extern	MgErr				InstMgr_DestroyInstance(HandlerInstance *inst);



// ==================================
// LabVIEW User Event data definition
// ==================================
typedef struct {
	uInt32	Reason;			// event reason (see codes below)
	struct {
		int32	x;
		int32	y;
	} MouseCoords;			// mouse coordinates for some events (screen related)
	LStrHandle	Message;	// a message as LabVIEW String
}  LVUserEventData;

// LabVIEW User Event Reason codes
#define	LVUER_NoReason			0
#define	LVUER_LButtonDown		1
#define	LVUER_RButtonDown		2
#define	LVUER_BalloonShow		3
#define	LVUER_BalloonClick		4
#define	LVUER_BalloonTimeout	5
#define	LVUER_BalloonHide		6
#define	LVUER_MenuSelection		7
#define	LVUER_MenuCancel		8
#define	LVUER_PowerEvent		9
#define	LVUER_Timer				10
#define	LVUER_WindowsMessage	11		// 30-01-2016


// ===============================================
// Support routines
// ===============================================
extern	void	notime64(__timeb64 *ft);
extern	CString GetProductVersion(CString *path = NULL);

extern	void	WPA_ConvertWinColorToLvColor(
							uInt32	*pBufRGB,
							int32 nPoints
							);
extern	MgErr	WPA_LoadIcon(
							 HICON	*hIcon,
							 char	IconFile[],
							 int32	IconIndex,
							 bool	bLargeIcon=false
							 );
extern	MgErr	WPA_GetIconData(
							HICON	hIcon,
							uInt32	*pBufRGB,
							uInt8	*pBufMask,
							int32	*pnPoints,
							int32	nDimension
						);
extern	MgErr	WPA_CaptureImage(
							HWND	hWnd,
							uInt32	*pBufRGB,
							int32	*pnPoints,
							int32	*pWidth,
							int32	*pHeight
						);

//#define	WPA_GetTickCounter	MilliSecs
#define	WPA_GetTickCounter	GetTickCount

