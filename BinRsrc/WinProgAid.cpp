/* *********************************************************************
 * WinProgAid Toolkit for LabVIEW. Support DLL.
 * Copyright (C) 2009-2026 Konstantin Shifershteyn. All rights reserved.
 * Distributed under the terms of the MIT License.
 * ********************************************************************* */

#include "stdafx.h"
#include "General.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#endif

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

// Global-scope data
// ------------------
CString		gbl_ProgName;
CString		gbl_ProgVersion;
CString		gbl_ProgBuildDate;

HandlerInstance *	HdlrList = NULL;
CRITICAL_SECTION	HdlrExec;

// This is global scope master window. It is used as a parent window for every instance dialog
CWnd	WPA_MainWin;


///////////////////////////////////////////////////////////////
// CWinProgAidApp
BEGIN_MESSAGE_MAP(CWinProgAidApp, CWinApp)
END_MESSAGE_MAP()

///////////////////////////////////////////////////////////////
// CWinProgAidApp construction
CWinProgAidApp::CWinProgAidApp()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}

///////////////////////////////////////////////////////////////
// The one and only CWinProgAidApp object
CWinProgAidApp theApp;


///////////////////////////////////////////////////////////////
// CWinProgAidApp initialization
BOOL CWinProgAidApp::InitInstance()
{
	CWinApp::InitInstance();

	// Initialize Global-scope data
	// -----------------------------
	gbl_ProgName		= __PRODUCT_NAME__;
	gbl_ProgVersion		= GetProductVersion();
	gbl_ProgBuildDate	= _T(__DATE__) _T(", ") _T(__TIME__);

	HdlrList = NULL;

#pragma warning(suppress : 28125)	//next line only
	::InitializeCriticalSection(&HdlrExec);

	return TRUE;
}


///////////////////////////////////////////////////////////////
// CWinProgAidApp finilization

int CWinProgAidApp::ExitInstance()
{
//int n=0;
//	::EnterCriticalSection(&HdlrExec);
	while (HdlrList) {
		InstMgr_DestroyInstance(HdlrList);
//n+=1;
	}
//	::LeaveCriticalSection(&HdlrExec);

//CString msg;
//msg.Format("Unload DLL: Removed Handlers: %d", n);
//AfxMessageBox((LPCTSTR)msg);
	::DeleteCriticalSection(&HdlrExec);
	return CWinApp::ExitInstance();
}
