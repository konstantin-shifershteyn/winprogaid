/* *********************************************************************
 * WinProgAid Toolkit for LabVIEW. Support DLL.
 * Copyright (C) 2009-2026 Konstantin Shifershteyn. All rights reserved.
 * Distributed under the terms of the MIT License.
 * ********************************************************************* */

#include "stdafx.h"
#include "General.h"


// =============================================
// Compare two LV strings for equality
// =============================================
Bool32 LVStr_Equal(LStrHandle s1H, LStrHandle s2H) {
	return !LStrCmp(*s1H, *s2H);
}

// =============================================
// Create a LabVIEW String with a desired length
// =============================================
MgErr	LVStr_Create( LStrHandle *strHP, int32 len )
{
	if ( !(*strHP = (LStrHandle)DSNewHClr( sizeof(int32) + len) ))
		return mFullErr;
	LStrLen( **strHP ) = len;
	return noErr;
}

// =============================================
// Create a LabVIEW String and fill it with data
// =============================================
MgErr	LVStr_CreateFromMem( LStrHandle *strHP, char *srcPnt, int32 srcLen )
{
	if (!srcPnt)		return noErr;	//?

	if (srcLen < 0)		srcLen = (int32)strlen(srcPnt);

	if ( !(*strHP = (LStrHandle)DSNewHandle( sizeof(int32) + srcLen) ))
		return mFullErr;
	LStrLen( **strHP ) = srcLen;

	if (srcPnt && srcLen)
		MoveBlock(srcPnt, LStrBuf(**strHP), srcLen);
	return noErr;
}

// =============================================
// Destroy LabVIEW String
// =============================================
MgErr	LVStr_Dispose(LStrHandle *strHP)
{
	if (strHP) {
		if (!DSCheckHandle(*strHP))
			DSDisposeHandle(*strHP);
		*strHP = NULL;	// mark it as unallocated
	}
	return	noErr;
}

// =============================================
// Resize LabVIEW String
// =============================================
MgErr	LVStr_SetSize(LStrHandle strH, int32 newLen)
{
	MgErr	err = noErr;
	if (LStrLen(*strH) != newLen) {
//		LStrLen(*strH) = 0;	// for LV7
		if ( !(err = NumericArrayResize(uB,1L,(UHandle*)&strH, newLen)) )
			LStrLen(*strH) = newLen;
	}
	return err;
}

// ================================================
// Set size of LStrHandle, create new if it is NULL 
// ================================================
MgErr LVStr_SetSizeOrCreate( LStrHandle *strHP, int32 newLen)
{
	MgErr	err;
	if (*strHP) {
		if (LStrLen(**strHP) == newLen)
			return noErr;
		LStrLen(**strHP) = 0;	// for LV7
	}
	if ( !(err = NumericArrayResize(uB, 1L, (UHandle*)strHP, newLen)) )
		LStrLen(**strHP) = newLen;
	return err;
}

// =============================================
// Copy C String to LabVIEW String
// =============================================
MgErr	LVStr_CopyFromCString( LStrHandle dstH, char *src )
{
	MgErr	err;
	int		len;

	if (!src)	return noErr;
	len = (int)strlen(src);

	if ( !(err = LVStr_SetSize(dstH, len)) )
		MoveBlock( src, LStrBuf(*dstH), len);
	return err;
}

// ================================================================
// Copy a LabVIEW String, create new target LStrHandle if it's NULL
// ================================================================
MgErr	LVStr_CopyOrCreate( LStrHandle *dstHP, LStrHandle srcH )
{
	MgErr	err;

	if ( !(err = LVStr_SetSizeOrCreate(dstHP, LStrLen(*srcH))) )
		MoveBlock( LStrBuf(*srcH), LStrBuf(**dstHP), LStrLen(*srcH));
	return err;
}

// ================================================================
// Concatenate LabVIEW strings
// ================================================================
MgErr LVStr_Cat(LStrHandle dstH, LStrHandle srcH)
{
	int32	dstLen, srcLen;
	MgErr	err;

	dstLen = LStrLen(*dstH);
	srcLen = LStrLen(*srcH);

	if ( !(err = LVStr_SetSize( dstH, dstLen + srcLen)) )
		MoveBlock( LStrBuf(*srcH), LStrBuf(*dstH)+dstLen, srcLen);
	return err;
}

// ====================================================================
// Convert __timeb64 structure (_ftime64 function) to LabVIEW timestamp
// ====================================================================
void	LVTime128FromTimeB64(LVTime128 *lvt, __timeb64 *ft)
{
	if (!ft)	return;
	if (!lvt)	return;
	lvt->secs	= ft->time		+ 0x7C25B080;			// seconds between Win32 (00:00:00 01.01.1970) and LV (00:00:00 01.01.1904) base times
	lvt->fract	= ft->millitm	* 0x4189374BC6A7F4;		// weight of 1 ms in 64bit value (2^64/1000 ?)
}

