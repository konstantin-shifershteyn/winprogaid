/* *********************************************************************
 * WinProgAid Toolkit for LabVIEW. Support DLL.
 * Copyright (C) 2009-2026 Konstantin Shifershteyn. All rights reserved.
 * Distributed under the terms of the MIT License.
 * ********************************************************************* */

#include "stdafx.h"
#include "General.h"


extern "C" __declspec(dllexport)
void GetTimestampNow(LVTime128 *timestamp)
{
//	GetFloat64Time(time);
	struct __timeb64	ft;

	_ftime64(&ft);
	LVTime128FromTimeB64(timestamp, &ft);
}


// ?????????????????????????????????????????????????????????????????????????

/*
// ================================================
// Launch asynchronous menu
// ================================================
extern "C" __declspec(dllexport)
MgErr WinProgAid_LaunchMenu(	uInt64		*Refnum,
								LVCoords	*MenuCoords, 
								uInt32		MenuFlags,
								LVA1STR_Hdl	*ItmName,
								int32		ItmPrntIdx[],
								uInt32		ItmFlag[]
							)
{
	MgErr			err = noErr;
	HandlerInstance	*inst;
	CWPA_MainDialog *tid;
//	***************************
	int32	i, size;
	HMENU	MainMenu	= NULL;
	HMENU	*SubMenu	= NULL;
	HMENU	mnu			= NULL;
	char	*name		= NULL;

	AFX_MANAGE_STATE(AfxGetStaticModuleState());

	// Obtain and validate instance pointers
	inst = (HandlerInstance*)(*Refnum);
	if (err = InstMgr_TestHandler(inst))
		return err;
	tid = (CWPA_MainDialog *)inst->object;

	// -----------
	if (tid->m_hMenu) {
		::DestroyMenu(tid->m_hMenu);
		tid->m_hMenu = NULL;
	}

	// Create Menu
	// ==============================
	size = (**ItmName)->size;
	if (size <= 0)
		return mgArgErr;

	// allocate memory for 'name' buffer
	if ((name = new char[1024]) == NULL) {
		err = mFullErr;
		goto out;
	}

	// Allocate array of submenu handlers and fill it with NULL
	if ((SubMenu = new HMENU[size]) == NULL) {
		err = mFullErr;
		goto out;
	}
	else {
		for (i=0; i<size; i++)
			SubMenu[i] = NULL;
	}

	// Create main menu
	if ((MainMenu = ::CreatePopupMenu()) == NULL) {
		err = menuNullMenu;
		goto out;
	}

	// Create items and submenus
	for (i=0; i<size; i++) {
		// determine a parent menu
		if (ItmPrntIdx[i] < 0) {
			mnu = MainMenu;
		}
		else {
			mnu = SubMenu[ItmPrntIdx[i]];
			if (mnu == NULL)
				mnu = MainMenu;
		}

		// if item is a separator, add separator
		if ((ItmFlag[i] & MF_SEPARATOR) != 0) {
			::InsertMenu(mnu, (UINT)-1, MF_BYPOSITION | MF_SEPARATOR, NULL, NULL);
			continue;
		}

		// Create C string for item name
		int32	len  = LStrLen( *((**ItmName)->data)[i] );
		char *	buf	 = (char*)LStrBuf( *((**ItmName)->data)[i] );
		strncpy(name, buf, __min(len, 1000));
		*(name+len) = 0;

		// if the item is submenu, crete new menu for it
		if ((ItmFlag[i] & MF_POPUP) != 0){
			SubMenu[i] = ::CreateMenu();
			if (SubMenu[i] == NULL) {
				err = menuNullMenu;
				goto out;
			}
			// add submenu
			::InsertMenu(mnu, (UINT)-1, MF_BYPOSITION | ItmFlag[i], (UINT_PTR)SubMenu[i], name);
		}
		else {
			// add item
			::InsertMenu(mnu, (UINT)-1, MF_BYPOSITION | ItmFlag[i], 0x4000 + i, name);
		}
	}


	// Track menu
	tid->m_hMenu = MainMenu;
	::SetForegroundWindow(tid->m_hWnd);
	::SetFocus(tid->m_hWnd);
	Sleep(50);

	// Reset some flags to launch asynchronous menu
//	MENUINFO	mi;
//	mi.cbSize	= sizeof(mi);
//	::GetMenuInfo(tid->m_hMenu, &mi);
//
//	mi.cbSize	= sizeof(mi);
//	mi.fMask	= MIM_APPLYTOSUBMENUS | MIM_STYLE;
//	mi.dwStyle	= mi.dwStyle | MNS_MODELESS;
//	::SetMenuInfo(tid->m_hMenu, &mi);

	MenuFlags &= !(TPM_NONOTIFY | TPM_RETURNCMD);
	int id = ::TrackPopupMenuEx(tid->m_hMenu, MenuFlags, MenuCoords->x, MenuCoords->y, tid->m_hWnd, NULL);
	::PostMessage(tid->m_hWnd, WM_NULL, 0, 0);
	if (id == 0) {
		err = rAddFailed;
		DestroyMenu(tid->m_hMenu);
		tid->m_hMenu = NULL;
	}

out:
	if (name)
		delete name;

	if (SubMenu) 
		delete SubMenu;

	return err;
}

*/
