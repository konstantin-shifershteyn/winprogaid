/* *********************************************************************
 * WinProgAid Toolkit for LabVIEW. Support DLL.
 * Copyright (C) 2009-2026 Konstantin Shifershteyn. All rights reserved.
 * Distributed under the terms of the MIT License.
 * ********************************************************************* */

#include "stdafx.h"
#include "General.h"


// ================================================
// Get top-level windows (HWND) of a process
// ================================================

typedef struct {
	uInt64	*bufHWND;
	uInt32	*bufPID;
	int32	size;
	int32	idx;
	DWORD	PID;
} _t_WPAEnumWinCallbackPars;

extern "C" BOOL CALLBACK _wpa_EnumWindows_Callback(HWND hWnd, _t_WPAEnumWinCallbackPars *pars);

// ----------------------------------------------
extern "C" __declspec(dllexport)
MgErr wpa_EnumTopLevelWindows(uInt32 PID, LVA1_U64_Hdl HWND_ARR, LVA1_U32_Hdl PID_ARR)
{
	_t_WPAEnumWinCallbackPars	pars;		
	int32		BufSize = 4096;
	MgErr		err = noErr;

	// allocate output HWND array
	if (err = NumericArrayResize(uQ, 1, (UHandle*)&HWND_ARR, BufSize))
		goto out;
	(*HWND_ARR)->size	= BufSize;

	// allocate output PID array
	if (err = NumericArrayResize(uL, 1, (UHandle*)&PID_ARR, BufSize))
		goto out;
	(*PID_ARR)->size	= BufSize;

	// prepare params for callback function
	pars.PID		= PID;
	pars.bufHWND	= &((*HWND_ARR)->data[0]);
	pars.bufPID		= &((*PID_ARR)->data[0]);
	pars.size		= BufSize;
	pars.idx		= 0;

	// enumerate
	EnumWindows((WNDENUMPROC) _wpa_EnumWindows_Callback, (LPARAM) (&pars)) ;

 	BufSize		= pars.idx;

	// set actual size of output HWND array
	if (err = NumericArrayResize(uQ, 1, (UHandle*)&HWND_ARR, BufSize))
		goto out;
	(*HWND_ARR)->size	= BufSize;
	// set actual size of output PID array
	if (err = NumericArrayResize(uL, 1, (UHandle*)&PID_ARR, BufSize))
		goto out;
	(*PID_ARR)->size	= BufSize;

out:
	return err;
}
// ----------------------------------------------
extern "C" 
BOOL CALLBACK _wpa_EnumWindows_Callback(HWND hWnd, _t_WPAEnumWinCallbackPars *pars)
{
	int32	doit = TRUE;
	DWORD	PID ;

	if (pars->idx >= pars->size)
		return FALSE;

	GetWindowThreadProcessId(hWnd, &PID) ;

	if (pars->PID != (DWORD)-1) {
//		GetWindowThreadProcessId(hWnd, &PID) ;
		doit = (PID == pars->PID);
	}

	if (doit) {
//		*(pars->buf + pars->idx) = (uInt64)hWnd;
//		++ (pars->idx);
		pars->bufHWND[pars->idx] = (uInt64)hWnd;
		pars->bufPID[pars->idx] = PID;
		++(pars->idx);
	}

	return	TRUE;
}
// ##################################################
