/* *********************************************************************
 * WinProgAid Toolkit for LabVIEW. Support DLL.
 * Copyright (C) 2009-2026 Konstantin Shifershteyn. All rights reserved.
 * Distributed under the terms of the MIT License.
 * ********************************************************************* */

#include "stdafx.h"
#include "General.h"

//
//TODO: If this DLL is dynamically linked against the MFC DLLs,
//		any functions exported from this DLL which call into
//		MFC must have the AFX_MANAGE_STATE macro added at the
//		very beginning of the function.
//
//		For example:
//
//		extern "C" BOOL PASCAL EXPORT ExportedFunction()
//		{
//			AFX_MANAGE_STATE(AfxGetStaticModuleState());
//			// normal function body here
//		}
//
//		It is very important that this macro appear in each
//		function, prior to any calls into MFC.  This means that
//		it must appear as the first statement within the 
//		function, even before any object variable declarations
//		as their constructors may generate calls into the MFC
//		DLL.
//
//		Please see MFC Technical Notes 33 and 58 for additional
//		details.
//


// ##################################################################################################


// ========================================================
// Create Handler Instance ("Create Handler.vi")
// ========================================================
extern "C" __declspec(dllexport)
MgErr wpa_CreateHandler(	HandlerInstance	**InstPP,
							uInt64			*Refnum,
							LVUserEventRef	*LVUserEvent,
							int32			MaxTimers,
							char			IconFile[],
							int32			IconIndex,
							char			ToolTip[]		)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());	// !!! see notes on the top of file !!!

	int32				err = 0;
	HandlerInstance		*inst;
	CWPA_MainDialog		*tid;


	*Refnum = 0;

	// Create Handler Instance
	inst = InstMgr_CreateInstance();
	if (inst == NULL) {
		err = mFullErr;
		goto out;
	}
	tid = inst->win;

	// Preset data
	tid->m_LVUserEvent			= *LVUserEvent;
	tid->m_hIcon				= NULL;
	tid->m_ToolTip				= ToolTip;
	tid->m_EnableIcon			= true;
	tid->m_EnableEvents_Icon	= true;
	tid->m_EnableEvents_Timer	= true;
	tid->m_EnableEvents_System	= true;
	tid->m_TimerArrSize			= MaxTimers;

	// Load icon
	if (strlen(IconFile) > 0) {
		err = WPA_LoadIcon(&(tid->m_hIcon), IconFile, IconIndex);
		if (!err) {
			tid->m_IconFile		= IconFile;
			tid->m_IconIndex	= IconIndex;
		}
	}

	// Create window
//	if (! (tid->Create(IDD_DIALOG_TRAY, NULL) )) {
	if (! (tid->Create(IDD_DIALOG_TRAY, &WPA_MainWin) )) {
		err = wNullWindow;
		InstMgr_DestroyInstance(inst);
		inst = NULL;
	}
//tid->ShowWindow(SW_SHOW);
out:
	*Refnum = (int64)inst;
	*InstPP	= inst;
	return err;
}

// ========================================================
// Destroy Handler Instance ("Destroy Handler.vi")
// ========================================================
extern "C" __declspec(dllexport)
MgErr wpa_DestroyHandler(uInt64 *Refnum)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());		// !!! see notes on the top of file !!!

	return InstMgr_DestroyInstance((HandlerInstance*)(*Refnum));
}


// =========================================================
// Destroy Handler Instance (Unreserve Callback function for
// wpa_CreateHandler function in "Create Handler.vi")
// =========================================================
extern "C" __declspec(dllexport)
MgErr wpa_ReleaseInstance(HandlerInstance **InstPP)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());		// !!! see notes on the top of file !!!

	if (InstMgr_TestHandler(*InstPP)) {
//		AfxMessageBox("Unreserve: Invalid instance (already destroyed?)");
		return noErr;
	}

	// destroy instance data
//	AfxMessageBox("Unreserve: Valid instance, will be destroyed now");
	return InstMgr_DestroyInstance(*InstPP);
}


// ================================================
// Set tray icon from a file
// ================================================
extern "C" __declspec(dllexport)
MgErr wpa_Icon(uInt64 *Refnum, char IconFile[], int32 IconIndex)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());		// !!! see notes on the top of file !!!

	MgErr			err	= noErr;
	HandlerInstance	*inst;
	CWPA_MainDialog *tid;
	HICON			hIcon;


	// Obtain and validate instance pointers
	inst = (HandlerInstance*)(*Refnum);
	if (err = InstMgr_TestHandler(inst))
		return err;
	tid = inst->win;

	// Load icon
	if (err = WPA_LoadIcon(&hIcon, IconFile, IconIndex))
		return err;

	// Destroy old icon
	if (tid->m_hIcon) {
		DestroyIcon(tid->m_hIcon);
		tid->m_hIcon = NULL;
	}
	// update
	tid->m_hIcon		= hIcon;
	tid->m_IconFile		= IconFile;
	tid->m_IconIndex	= IconIndex;

	tid->UpdateTrayNotificationIcon();

	return err;
}


// ================================================
// Set tool tip for the tray icon
// ================================================
extern "C" __declspec(dllexport)
MgErr wpa_ToolTip(uInt64 *Refnum, char ToolTip[])
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());		// !!! see notes on the top of file !!!

	MgErr			err = noErr;
	HandlerInstance	*inst;
	CWPA_MainDialog *tid;

	// Obtain and validate instance pointers
	inst = (HandlerInstance*)(*Refnum);
	if (err = InstMgr_TestHandler(inst))
		return err;
	tid = inst->win;

	// update
	tid->m_ToolTip = ToolTip;
	tid->UpdateTrayNotificationIcon();

	return err;
}

// ================================================
// Display information balloon at tray icon
// ================================================
extern "C" __declspec(dllexport)
MgErr wpa_Balloon(uInt64 *Refnum, char BalloonID[], char Title[], char Msg[], uInt32 Flags, uInt16 Timeout)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());		// !!! see notes on the top of file !!!

	MgErr			err = noErr;
	HandlerInstance	*inst;
	CWPA_MainDialog *tid;

	// Obtain and validate instance pointers
	inst = (HandlerInstance*)(*Refnum);
	if (err = InstMgr_TestHandler(inst))
		goto out;
	tid = inst->win;

	// display balloon
	BOOL ok = tid->TrayIconInfoMessage(Title, Msg, Flags, Timeout);
	if (!ok) {
		err = wNullWindow;
//		tid->m_BalloonID0		= "";
//		tid->m_BalloonID		= "";
//		tid->m_BalloonActive	= false;
//		tid->m_BalloonShown		= false;
		goto out;
	}

	if (strlen(Msg)>0) {
		tid->m_BalloonID0		= BalloonID;
		if (!(tid->m_BalloonActive))
			tid->m_BalloonID	= tid->m_BalloonID0;
		tid->m_BalloonActive	= true;
		//tid->m_BalloonShown		= false;
	}
	else {	// "Hide Balloon" operation was done
		tid->m_BalloonID0		= "";
		//tid->m_BalloonID		= "";
		tid->m_BalloonActive	= false;
		tid->m_BalloonShown		= false;
	}
out:
	return err;
}

// ================================================
// Enable/Disable displaying Icon
// ================================================
extern "C" __declspec(dllexport)
MgErr wpa_ShowIcon(uInt64 *Refnum, int16 enable, int16 *PrevEna)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());		// !!! see notes on the top of file !!!

	MgErr			err = noErr;
	HandlerInstance	*inst;
	CWPA_MainDialog *tid;

	// Obtain and validate instance pointers
	inst = (HandlerInstance*)(*Refnum);
	if (err = InstMgr_TestHandler(inst))
		return err;
	tid = inst->win;

	// apply
	*PrevEna = tid->m_EnableIcon;
	tid->m_EnableIcon = enable;
	
	tid->SetTrayNotificationIcon(tid->m_EnableIcon);

	return err;
}

// ================================================
// Enable/Disable sending LabVIEW User Events
// ================================================
extern "C" __declspec(dllexport)
MgErr wpa_EnableEvents(	uInt64		*Refnum,
						LVBoolean	*EnaEventIcon,
						LVBoolean	*EnaEventSystem,
						LVBoolean	*EnaEventTimer
						)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());		// !!! see notes on the top of file !!!

	MgErr			err = noErr;
	HandlerInstance	*inst;
	CWPA_MainDialog *tid;
	LVBoolean		ena;

	// Obtain and validate instance pointers
	inst = (HandlerInstance*)(*Refnum);
	if (err = InstMgr_TestHandler(inst))
		return err;
	tid = inst->win;

	// do work
	ena	= *EnaEventIcon;	*EnaEventIcon	= tid->m_EnableEvents_Icon;		tid->m_EnableEvents_Icon = ena;
	ena	= *EnaEventSystem;	*EnaEventSystem	= tid->m_EnableEvents_System;	tid->m_EnableEvents_System = ena;
	ena	= *EnaEventTimer;	*EnaEventTimer	= tid->m_EnableEvents_Timer;	tid->m_EnableEvents_Timer = ena;
	return err;
}

// ================================================
// Get Status
// ================================================
extern "C" __declspec(dllexport)
MgErr wpa_GetStatus(	uInt64		*Refnum,
						LVBoolean	*RefValid,
						LVBoolean	*IconValid,
						LVBoolean	*IconEnable,
						LVBoolean	*EnaEventIcon,
						LVBoolean	*EnaEventSystem,
						LVBoolean	*EnaEventTimer
					)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());		// !!! see notes on the top of file !!!

	MgErr			err = noErr;
	HandlerInstance	*inst;
	CWPA_MainDialog *tid;

	// Obtain and validate instance pointers
	inst = (HandlerInstance*)(*Refnum);
	if (err = InstMgr_TestHandler(inst)) {
		*RefValid		= LVFALSE;
		*IconValid		= LVFALSE;
		*IconEnable		= LVFALSE;
		*EnaEventIcon	= LVFALSE;
		*EnaEventSystem	= LVFALSE;
		*EnaEventTimer	= LVFALSE;
		goto out;
	}
	tid = inst->win;

	*RefValid		= LVTRUE;
	*IconValid		= (tid->m_hIcon != NULL);
	*IconEnable		= tid->m_EnableIcon;
	*EnaEventIcon	= tid->m_EnableEvents_Icon;
	*EnaEventSystem	= tid->m_EnableEvents_System;
	*EnaEventTimer	= tid->m_EnableEvents_Timer;
out:
	return err;
}

// ================================================
// Return Information on Icon status
// ================================================
extern "C" __declspec(dllexport)
MgErr wpa_GetIconStatus(	uInt64		*Refnum,
							LVBoolean	*IconValid,
							LVBoolean	*IconEnable,
							LStrHandle	IconFile,
							int32		*IconIndex,
							LStrHandle	ToolTip	)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());		// !!! see notes on the top of file !!!

	MgErr	err = noErr;
	HandlerInstance	*inst;
	CWPA_MainDialog *tid;

	// Obtain and validate instance pointers
	inst = (HandlerInstance*)(*Refnum);
	if (err = InstMgr_TestHandler(inst))
		return err;
	tid = inst->win;

	*IconValid	= (tid->m_hIcon != NULL);
	*IconEnable	= tid->m_EnableIcon;
	*IconIndex	= tid->m_IconIndex;

	if (err = LVStr_CopyFromCString(IconFile, (char*)(LPCTSTR)tid->m_IconFile))
		return err;
	return LVStr_CopyFromCString(ToolTip, (char*)(LPCTSTR)tid->m_ToolTip);
}

// ================================================
// Return Information on Balloon status
// ================================================
extern "C" __declspec(dllexport)
MgErr wpa_GetBalloonStatus(	uInt64		*Refnum,
							LVBoolean	*BalloonActive,
							LVBoolean	*BalloonShown,
							LStrHandle	BalloonID
							)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());		// !!! see notes on the top of file !!!

	MgErr	err = noErr;
	HandlerInstance	*inst;
	CWPA_MainDialog *tid;

	// Obtain and validate instance pointers
	inst = (HandlerInstance*)(*Refnum);
	if (err = InstMgr_TestHandler(inst))
		return err;
	tid = inst->win;

	*BalloonActive	= tid->m_BalloonActive;
	*BalloonShown	= tid->m_BalloonShown;

	return LVStr_CopyFromCString(BalloonID, (char*)(LPCTSTR)tid->m_BalloonID);
}


// ================================================
// Returns info on all Instance Handlers
// ================================================
extern "C" __declspec(dllexport)
MgErr wpa_GetAllHandlers(LVA1_WPAHdlrId_Hdl InstHdlrArray)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());		// !!! see notes on the top of file !!!

	HandlerInstance *inst;
	int32			idx, num = 0;
	MgErr			err = noErr;

	::EnterCriticalSection(&HdlrExec);

	// determine number of available handlers
	inst = HdlrList;
	while (inst) {
		num++;
		inst = inst->link;
	}
	// resize output array
//	err = DSSetHandleSize((UHandle)InstHdlrArray, sizeof(int32) + num * sizeof(LVWPAHdlrId));
	err = DSSetHandleSize((UHandle)InstHdlrArray, sizeof(**InstHdlrArray) + (num-1) * sizeof(LVWPAHdlrId));
	if (err)
		goto out;
	(*InstHdlrArray)->size = num;

	// fill the output array
	inst = HdlrList;
	idx	= 0;
	while (inst && (idx < num)) {
		(*InstHdlrArray)->data[idx].Refnum	= (uInt64)inst;
		(*InstHdlrArray)->data[idx].LVEvent	= inst->win->m_LVUserEvent;
		idx++;
		inst = inst->link;
	}
out:
	::LeaveCriticalSection(&HdlrExec);
	Sleep(50);
	return err;
}

// ================================================
// Return DLL Information string
// ================================================
extern "C" __declspec(dllexport)
MgErr wpa_DllInfo(LStrHandle dstLSH)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());		// !!! see notes on the top of file !!!

	MgErr	err = noErr;
	const char *fmt	=	_T("%s\n")
						_T("Version %s (%s)\n")
						_T("%s\n")
						;
	err = LStrPrintf(dstLSH, (CStr)fmt,
					(LPCTSTR)gbl_ProgName,
					(LPCTSTR)gbl_ProgVersion,	(LPCTSTR)gbl_ProgBuildDate,
					__COPYRIGHT__ );
	return err;
}

// ?????????????????????????????????????????????

// ================================================
// Start Timer
// ================================================
extern "C" __declspec(dllexport)
MgErr wpa_StartTimer(	uInt64		*Refnum,
						LStrHandle	name,
						LVBoolean	*periodic,
						uInt32		timeout)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());		// !!! see notes on the top of file !!!

	MgErr	err = noErr;
	HandlerInstance	*inst;
	CWPA_MainDialog *tid;
	uInt32	type;

	// Obtain and validate instance pointers
	inst = (HandlerInstance*)(*Refnum);
	if (err = InstMgr_TestHandler(inst))
		return err;
	tid = inst->win;

	if (*periodic)	type = WPA_TIMER_PERIODIC;
	else			type = WPA_TIMER_ONCE;
	return tid->Timer_Start(type, name, timeout);
}

// ================================================
// Stop Timer
// ================================================
extern "C" __declspec(dllexport)
MgErr wpa_StopTimer(	uInt64		*Refnum,
						LStrHandle	name )
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());		// !!! see notes on the top of file !!!

	MgErr	err = noErr;
	HandlerInstance	*inst;
	CWPA_MainDialog *tid;

	// Obtain and validate instance pointers
	inst = (HandlerInstance*)(*Refnum);
	if (err = InstMgr_TestHandler(inst))
		return err;
	tid = inst->win;

	return tid->Timer_Stop(name);
}

// ================================================
// Destroy Timer
// ================================================
extern "C" __declspec(dllexport)
MgErr wpa_DestroyTimer(	uInt64		*Refnum,
						LStrHandle	name )
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());		// !!! see notes on the top of file !!!

	MgErr	err = noErr;
	HandlerInstance	*inst;
	CWPA_MainDialog *tid;

	// Obtain and validate instance pointers
	inst = (HandlerInstance*)(*Refnum);
	if (err = InstMgr_TestHandler(inst))
		return err;
	tid = inst->win;

	return tid->Timer_Destroy(name);
}

// ================================================
// Test Timer
// ================================================
extern "C" __declspec(dllexport)
MgErr wpa_TestTimer(	uInt64		*Refnum,
						LStrHandle	name,
						LVBoolean	*valid,
						LVBoolean	*running
					)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());		// !!! see notes on the top of file !!!

	MgErr	err = noErr;
	HandlerInstance	*inst;
	CWPA_MainDialog *tid;
	TD_Timer		*timer;

	*valid = *running = LVFALSE;

	// Obtain and validate instance pointers
	inst = (HandlerInstance*)(*Refnum);
	if (err = InstMgr_TestHandler(inst))
		return err;
	tid = inst->win;

	// do work
	timer = tid->Timer_FindName(name);
	if (timer) {
		*valid		= LVTRUE;
		*running	= (timer->nTimer == 0) ? LVFALSE : LVTRUE;
	}
	return err;
}

// ================================================
// Get Timer Statistics
// ================================================
extern "C" __declspec(dllexport)
MgErr wpa_GetTimerStats(	uInt64			*Refnum,
							LStrHandle		name,
							LV_TimerStats	*sts	)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());		// !!! see notes on the top of file !!!

	MgErr			err = noErr;
	HandlerInstance	*inst;
	CWPA_MainDialog *tid;
	TD_Timer		*timer;

	// Obtain and validate instance pointers
	inst = (HandlerInstance*)(*Refnum);
	if (err = InstMgr_TestHandler(inst))
		return err;
	tid = inst->win;

	// do work
	timer = tid->Timer_FindName(name);
	if (timer == NULL) {
		err = rNotFound;
		goto out;
	}
	sts->type			= timer->type;
	sts->running		= (timer->nTimer == 0) ? LVFALSE : LVTRUE;
	sts->timeout		= timer->time;
	sts->eventCounter	= timer->counter;
	if (sts->running) {
#pragma warning(suppress : 28159)	//next line only
		uInt32	ticks	= WPA_GetTickCounter();
		sts->sinceStart	= ticks - timer->ms_start;
		sts->sinceEvent	= (timer->ms_event == 0) ? 0 : ticks - timer->ms_event;
	}
	else {
		sts->sinceStart	= timer->ms_stop - timer->ms_start;
		sts->sinceEvent	= (timer->ms_event == 0) ? 0 : timer->ms_stop - timer->ms_event;
	}
	LVTime128FromTimeB64(&(sts->tsStart), &(timer->ts_start));
	LVTime128FromTimeB64(&(sts->tsEvent), &(timer->ts_event));
	LVTime128FromTimeB64(&(sts->tsStop) , &(timer->ts_stop) );
out:
	return err;
}

// ================================================
// Get all Timer names
// ================================================
extern "C" __declspec(dllexport)
MgErr	wpa_GetAllTimers(	uInt64		*Refnum,
							LVA1STR_Hdl TimerIdArray
						)
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());		// !!! see notes on the top of file !!!

	MgErr			err = noErr;
	HandlerInstance	*inst;
	CWPA_MainDialog *tid;

	// Obtain and validate instance pointers
	inst = (HandlerInstance*)(*Refnum);
	if (err = InstMgr_TestHandler(inst))
		return err;
	tid = inst->win;

	// do work
	return tid->Timer_GetNames(TimerIdArray);
}



// ================================================
// Set handler for Global Windows Message
// ================================================
extern "C" __declspec(dllexport)
MgErr	wpa_GlobalMsgHandler_Set( uInt64 *Refnum, uInt32	MsgID )
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());		// !!! see notes on the top of file !!!

	MgErr			err = noErr;
	HandlerInstance	*inst;
	CWPA_MainDialog *tid;

	// Obtain and validate instance pointers
	inst = (HandlerInstance*)(*Refnum);
	if (err = InstMgr_TestHandler(inst))
		return err;
	tid = inst->win;

	// do work
	int i=0, idx=-1;
	for (i=0; i < sizeof(tid->m_GlobalMsgIDs)/sizeof(tid->m_GlobalMsgIDs[0]); i++) {
		if ( tid->m_GlobalMsgIDs[i] == MsgID)
			return noErr;	// fDupPath;
		if ((tid->m_GlobalMsgIDs[i] == 0) && (idx < 0))
			idx = i;
	}
	if (idx < 0)
		return rAddFailed;
	tid->m_GlobalMsgIDs[idx] = MsgID;

	return err;
}

// ================================================
// Reset handler for Global Windows Message
// ================================================
extern "C" __declspec(dllexport)
MgErr	wpa_GlobalMsgHandler_Reset( uInt64 *Refnum, uInt32 MsgID )
{
	AFX_MANAGE_STATE(AfxGetStaticModuleState());		// !!! see notes on the top of file !!!

	MgErr			err = noErr;
	HandlerInstance	*inst;
	CWPA_MainDialog *tid;

	// Obtain and validate instance pointers
	inst = (HandlerInstance*)(*Refnum);
	if (err = InstMgr_TestHandler(inst))
		return err;
	tid = inst->win;

	// do work
	for (int i=0; i < sizeof(tid->m_GlobalMsgIDs)/sizeof(tid->m_GlobalMsgIDs[0]); i++) {
		if ((MsgID==0) || (tid->m_GlobalMsgIDs[i] == MsgID))
			tid->m_GlobalMsgIDs[i] = 0;
	}
	return err;
}
