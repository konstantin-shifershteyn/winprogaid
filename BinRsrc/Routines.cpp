/* *********************************************************************
 * WinProgAid Toolkit for LabVIEW. Support DLL.
 * Copyright (C) 2009-2026 Konstantin Shifershteyn. All rights reserved.
 * Distributed under the terms of the MIT License.
 * ********************************************************************* */

#include "stdafx.h"
#include "General.h"


// ======================================
// Reset __timeb64 structure
// ======================================
void	notime64(__timeb64 *ft)
{
	ft->time	= 0;
	ft->millitm	= 0;
	ft->dstflag	= 0;
	ft->timezone= 0;
}

// ======================================
// Get Product Version of a file
// ======================================
CString GetProductVersion(CString *path)
{
	void				*buf = NULL;
	VS_FIXEDFILEINFO	*verInfo;
	UINT				verLen;
	DWORD				size, xxx;
	CString				FilePath, version = "?.?.?";

	if (path)	FilePath = *path;
	else {
		FilePath = AfxGetApp()->m_pszHelpFilePath;	//m_pszProfileName;
		FilePath = FilePath.Left(FilePath.ReverseFind('.')) + ".dll";
	}

	if (! (size = GetFileVersionInfoSize(FilePath, &xxx)) )
		goto exit;

	buf = new char [size+4];

	//if (!GetFileVersionInfo(FilePath, xxx, size, buf))
	if (!GetFileVersionInfo(FilePath, 0, size, buf))
		goto exit;

	if (!VerQueryValue(buf, _T("\\"), (LPVOID*)&verInfo, &verLen))
		goto exit;

	version.Format(_T("%d.%d.%d.%d"), 
		(verInfo->dwProductVersionMS >> 16) & 0xFFFF,
		(verInfo->dwProductVersionMS      ) & 0xFFFF,
		(verInfo->dwProductVersionLS >> 16) & 0xFFFF,
		(verInfo->dwProductVersionLS      ) & 0xFFFF
	);
exit:
	if (buf)	delete[] buf;
	return version;
}

// ======================================================
// Convert RGB data from Windows format to LabVIEW format
// ======================================================
void	WPA_ConvertWinColorToLvColor(uInt32	*pBufRGB,	int32 nPoints)
{
	int		i;
	uInt32	col, *p;

	if (!pBufRGB)	return;
	if (!nPoints)	return;

	for (i=0, p=pBufRGB; i < nPoints; i++, p++) {
		col = *p;
		*p = RGB( GetBValue(col), GetGValue(col), GetRValue(col) );
	}
}

// ======================================
// Load icon from a file
// ======================================
MgErr WPA_LoadIcon(HICON *hIcon, char IconFile[], int32 IconIndex, bool bLargeIcon)
{
	*hIcon	= NULL;

	// Test file path
	if (GetFileAttributes(IconFile) == INVALID_FILE_ATTRIBUTES)
		return fNotFound;

	// Load icon
	if (IconIndex < 0) {
		if (bLargeIcon)	*hIcon = (HICON)LoadImage(NULL, IconFile, IMAGE_ICON, 32, 32, LR_LOADFROMFILE);
		else			*hIcon = (HICON)LoadImage(NULL, IconFile, IMAGE_ICON, 16, 16, LR_LOADFROMFILE);
	}
	else {
		*hIcon = NULL;
		if (bLargeIcon) {
			if (ExtractIconEx(IconFile, IconIndex, hIcon, NULL, 1) == 0)	return rNotFound;
		}
		else {
			if (ExtractIconEx(IconFile, IconIndex, NULL, hIcon, 1) == 0)	return rNotFound;
		}
	}
	if (*hIcon == NULL)		return rNotFound;
	if (*hIcon == (HICON)1)	return rFNotFound;
	return noErr;
}

// ================================================================
// Get Icon data as RGB and mask values (compatible with LV format)
// ================================================================
MgErr	WPA_GetIconData(	HICON	hIcon,
							uInt32	*pBufRGB,
							uInt8	*pBufMask,
							int32	*pnPoints,
							int32	nDimension
						)
{
	MgErr		err	= noErr;
	CBitmap		bmp, *pOldBmp;
	CDC			dc;
	int			bmpWidth = nDimension;
	int			bmpHeight = nDimension;
	int			x, y, idx;
	int			maxSize;

	*pnPoints = maxSize = __min(*pnPoints, bmpWidth * bmpHeight);

	// Create device context
	if (dc.CreateCompatibleDC(NULL) == 0) {
		err = wNullWindow;
		return err;
	}

	// Create bitmap in the DC
	for(int ColorBits = 32;;) {
		bmp.CreateBitmap(bmpWidth, bmpHeight, 1, ColorBits, NULL);
		pOldBmp = dc.SelectObject(&bmp);
		if (pOldBmp != NULL)
			break;
		bmp.DeleteObject();
		switch (ColorBits) {
			case 32 : ColorBits = 24;	break;
			case 24 : ColorBits = 16;	break;
			case 16 : ColorBits = 8;	break;
			case  8 : ColorBits = 4;	break;
			default : err = rAddFailed;	goto out;
		}
	}

	// GET Icon data
	dc.FillSolidRect(0, 0, bmpWidth, bmpHeight, RGB(255,255,255));
	::DrawIconEx(dc.m_hDC, 0, 0, hIcon, bmpWidth, bmpHeight, 0, NULL, DI_NORMAL);
	idx = 0;
	for (y=0; y < bmpHeight; y++) {
		for (x=0; x < bmpWidth; x++) {
			if (idx < maxSize) {
				*(pBufRGB + idx) = dc.GetPixel(x,y);
				idx++;
			}
		}
	}

	// GET Icon mask
	dc.FillSolidRect(0, 0, bmpWidth, bmpHeight, 0x0);
	::DrawIconEx(dc.m_hDC, 0, 0, hIcon, bmpWidth, bmpHeight, 0, NULL, DI_MASK);
	idx = 0;
	for (y=0; y < bmpHeight; y++) {
		for (x=0; x < bmpWidth; x++) {
			if (idx < maxSize) {
				*(pBufMask + idx) = (dc.GetPixel(x,y) == 0x0);
				idx++;
			}
		}
	}
	dc.SelectObject( pOldBmp );
	bmp.DeleteObject();
out:
	dc.DeleteDC();
	return err;
}

// ================================================================
// Capture image of a window area or full screen
// (a window must not be overlapped by other windows)
// ================================================================
MgErr	WPA_CaptureImage(	HWND	hWnd,			// full screen if NULL
							uInt32	*pBufRGB,
							int32	*pnPoints,
							int32	*pWidth,
							int32	*pHeight
						)
{
	MgErr		err	= noErr;
	HDC			hdcWindow = NULL;
	CBitmap		bmp, *pOldBmp;
	CDC			dc;
	int			maxSize   = 0;
	int			bmpWidth  = 0;
	int			bmpHeight = 0;

	// Retrieve the handle to a Device Context of the window. 
//	hdcWindow = GetDC(hWnd);
	hdcWindow = GetWindowDC(hWnd);		// DC of entire window (
	if (hdcWindow == NULL) {
		err = 1;
		goto out;
	}

	// Get image dimensions
	if (hWnd == NULL) {
		bmpWidth  = GetSystemMetrics(SM_CXSCREEN);
		bmpHeight = GetSystemMetrics(SM_CYSCREEN);
	}
	else {
		RECT	rc;
		GetWindowRect(hWnd, &rc);
//		GetClientRect(hWnd, &rc);
		bmpWidth  = rc.right - rc.left;
		bmpHeight = rc.bottom - rc.top;
	}
	maxSize = bmpWidth * bmpHeight;
	if (*pnPoints < maxSize) {
		goto out;
	}

	// Create device context
	if (dc.CreateCompatibleDC(NULL) == 0) {
		err = wNullWindow;
		goto out;
	}

	// Create bitmap in the DC
	for(int ColorBits = 32;;) {
		bmp.CreateBitmap(bmpWidth, bmpHeight, 1, ColorBits, NULL);
		pOldBmp = dc.SelectObject(&bmp);
		if (pOldBmp != NULL)
			break;
		bmp.DeleteObject();
		switch (ColorBits) {
			case 32 : ColorBits = 24;	break;
			case 24 : ColorBits = 16;	break;
			case 16 : ColorBits = 8;	break;
			case  8 : ColorBits = 4;	break;
			default : err = rAddFailed;	goto out;
		}
	}

	// GET image data
//	dc.FillSolidRect(0, 0, bmpWidth, bmpHeight, RGB(255,255,255));
	::BitBlt(dc.m_hDC, 0, 0, bmpWidth, bmpHeight, hdcWindow, 0, 0, SRCCOPY);

	// copy data
	BITMAPINFOHEADER   bi;
    bi.biSize = sizeof(BITMAPINFOHEADER);    
    bi.biWidth = bmpWidth;    
    bi.biHeight = bmpHeight;  
    bi.biPlanes = 1;    
    bi.biBitCount = 32;    
    bi.biCompression = BI_RGB;    
    bi.biSizeImage = 0;  
    bi.biXPelsPerMeter = 0;    
    bi.biYPelsPerMeter = 0;    
    bi.biClrUsed = 0;    
    bi.biClrImportant = 0;
	::GetDIBits(dc.m_hDC, bmp, 0, bmpHeight, pBufRGB, (BITMAPINFO*)&bi, DIB_RGB_COLORS);

	dc.SelectObject( pOldBmp );
	bmp.DeleteObject();

out:
	*pnPoints = maxSize;
	*pWidth   = bmpWidth;
	*pHeight  = bmpHeight;

	dc.DeleteDC();
    if (hdcWindow)	ReleaseDC(hWnd, hdcWindow);
	return err;
}
