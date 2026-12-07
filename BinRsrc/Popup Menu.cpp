/* *********************************************************************
 * WinProgAid Toolkit for LabVIEW. Support DLL.
 * Copyright (C) 2009-2026 Konstantin Shifershteyn. All rights reserved.
 * Distributed under the terms of the MIT License.
 * ********************************************************************* */

#include "stdafx.h"
#include "General.h"

extern "C" __declspec(dllexport)
MgErr	wpa_TrackPopupMenu(		int32		*SelIndex,
								uInt64		hWnd,
								LVCoords	*MenuCoords, 
								uInt32		MenuFlags,
								LVA1STR_Hdl	*ItmName,
								int32		ItmPrntIdx[],
								uInt32		ItmFlag[]
							)
{
	int32	i, size;
	MgErr	err = noErr;
	HMENU	MainMenu	= NULL;
	HMENU	*SubMenu	= NULL;
	HMENU	mnu			= NULL;
	char	*name		= NULL;

	*SelIndex = -1;				// -1 means "Cancel"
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
//		strncpy(name, buf, __min(len, 1000));
		len = __min(len, 1000);
		strncpy(name, buf, len);
		name[len] = 0;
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
	::SetForegroundWindow((HWND)hWnd);
	::SetFocus((HWND)hWnd);
	Sleep(50);
	int id = ::TrackPopupMenuEx(MainMenu, MenuFlags | TPM_NONOTIFY | TPM_RETURNCMD,
									MenuCoords->x, MenuCoords->y, (HWND)hWnd, NULL);
	::PostMessage((HWND)hWnd, WM_NULL, 0, 0);
	if (id > 0)
		*SelIndex = id - 0x4000;

out:
	if (name)
		delete[] name;

	if (SubMenu) {
//		for (i=0; i<size; i++) {
//			if (SubMenu[i])
//				::DestroyMenu(SubMenu[i]);
//		}
		delete[] SubMenu;		//!!!!!!!!!!!!!!!!!
	}
	// Destroy menu
	if (MainMenu)
		::DestroyMenu(MainMenu);

	return err;
}
