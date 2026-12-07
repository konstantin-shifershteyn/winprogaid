/* *********************************************************************
 * WinProgAid Toolkit for LabVIEW. Support DLL.
 * Copyright (C) 2009-2026 Konstantin Shifershteyn. All rights reserved.
 * Distributed under the terms of the MIT License.
 * ********************************************************************* */

#include "stdafx.h"
#include "General.h"


// ================================================
// Capture screen image of a window image
// ================================================

extern "C" __declspec(dllexport)
MgErr wpa_CaptureImage(	HWND	hWnd,			// if NULL, full screen image is captured
						uInt32	*pBufRGB,
						int32	*pnPoints,
						int32	*pWidth,
						int32	*pHeight
						)
{
	MgErr		err	= noErr;

	AFX_MANAGE_STATE(AfxGetStaticModuleState());

	err = WPA_CaptureImage(hWnd, pBufRGB, pnPoints, pWidth, pHeight);

	return err;
}


// ================================================
// Read icon from a file
// ================================================
extern "C" __declspec(dllexport)
MgErr wpa_GetIconImage(	char	IconFile[],
						int32	IconIndex,
						int32	IconType,
						uInt32	*pBufRGB,
						uInt8	*pBufMask,
						int32	*pnPoints,
						int32	*pnDimension
					)
{
	HICON		hIcon = NULL;
	bool		bLargeIcon;
	MgErr		err	= noErr;

	AFX_MANAGE_STATE(AfxGetStaticModuleState());

	if (IconType == 0) {	bLargeIcon	= false;	*pnDimension	= 16;	}
	else {					bLargeIcon	= true;		*pnDimension	= 32;	}

	// Load icon
	if (err = WPA_LoadIcon(&hIcon, IconFile, IconIndex, bLargeIcon))
		return err;

	// Extract data
	err = WPA_GetIconData(hIcon, pBufRGB, pBufMask, pnPoints, *pnDimension);
	WPA_ConvertWinColorToLvColor(pBufRGB, *pnPoints);

	DestroyIcon(hIcon);
	return err;
}

// ==============================================================
// Get icon associated with a file system object in Windows Shell
// ==============================================================
extern "C" __declspec(dllexport)
MgErr wpa_GetShellIconOfFile(
								char	FilePath[],
								int32	IconType,
								uInt32	*pBufRGB,
								uInt8	*pBufMask,
								int32	*pnPoints,
								int32	*pnDimension
							)
{
	bool		bLargeIcon;
	MgErr		err	= noErr;
	SHFILEINFO	sfi;
	UINT		sfi_attr;

	AFX_MANAGE_STATE(AfxGetStaticModuleState());

	sfi.hIcon	= NULL;

	if (IconType == 0)	{	bLargeIcon	= false;	*pnDimension	= 16;	sfi_attr	= SHGFI_SMALLICON;	}
	else				{	bLargeIcon	= true;		*pnDimension	= 32;	sfi_attr	= SHGFI_LARGEICON;	}

	if (GetFileAttributes(FilePath) == INVALID_FILE_ATTRIBUTES) {
		sfi_attr |= SHGFI_USEFILEATTRIBUTES;
	}

	// Load icon
	SHGetFileInfo(FilePath, FILE_ATTRIBUTE_NORMAL, &sfi, sizeof(sfi), SHGFI_ICON | sfi_attr );
	if (sfi.hIcon == NULL) {
		return fNotFound;
	}
	// Extract data
	err = WPA_GetIconData(sfi.hIcon, pBufRGB, pBufMask, pnPoints, *pnDimension);
	WPA_ConvertWinColorToLvColor(pBufRGB, *pnPoints);

	DestroyIcon(sfi.hIcon);
	return err;
}

// ================================================================
extern "C" __declspec(dllexport)
MgErr wpa_GetIconAssociatedWithFile(
								char	IconFile[],
								int32	IconIndex,
								int32	IconType,
								uInt32	*pBufRGB,
								uInt8	*pBufMask,
								int32	*pnPoints,
								int32	*pnDimension
							)
{
	HICON		hIcon = NULL;
	bool		bLargeIcon;
	MgErr		err	= noErr;

	WORD IconIdx;
	WORD IconID = 0;

	AFX_MANAGE_STATE(AfxGetStaticModuleState());

	if (IconType == 0)	{	bLargeIcon	= false;	*pnDimension	= 16;	}
	else				{	bLargeIcon	= true;		*pnDimension	= 32;	}

	// Load icon
	if (IconIndex < 0) {
		hIcon = ExtractAssociatedIcon(NULL, IconFile, &IconID);
//		hIcon = ExtractAssociatedIcon(AfxGetApp()->m_hInstance, IconFile, &IconID);
		if (hIcon == NULL) {
			return	fNotFound;
		}
	}
	else {
		IconIdx = (WORD)IconIndex;
		hIcon = ExtractAssociatedIconEx(NULL, IconFile, &IconIdx, &IconID);
//		hIcon = ExtractAssociatedIconEx(AfxGetApp()->m_hInstance, IconFile, &IconIdx, &IconID);
		if (hIcon == NULL) {
			return	fNotFound;
		}
	}

	// Extract data
	err = WPA_GetIconData(hIcon, pBufRGB, pBufMask, pnPoints, *pnDimension);
	WPA_ConvertWinColorToLvColor(pBufRGB, *pnPoints);

	if (hIcon != NULL)
		DestroyIcon(hIcon);
	return err;
}

