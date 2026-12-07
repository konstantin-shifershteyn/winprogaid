/* *********************************************************************
 * WinProgAid Toolkit for LabVIEW. Support DLL.
 * Copyright (C) 2009-2026 Konstantin Shifershteyn. All rights reserved.
 * Distributed under the terms of the MIT License.
 * ********************************************************************* */

#pragma once


#ifndef __AFXWIN_H__
	#error "include 'stdafx.h' before including this file for PCH"
#endif

#include "resource.h"		// main symbols


// CWinProgAidApp
// See WinProgAid.cpp for the implementation of this class
//

class CWinProgAidApp : public CWinApp
{
public:
	CWinProgAidApp();

// Overrides
public:
	virtual BOOL	InitInstance();
	virtual int		ExitInstance();

	DECLARE_MESSAGE_MAP()
};
