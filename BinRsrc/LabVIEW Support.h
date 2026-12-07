/* *********************************************************************
 * WinProgAid Toolkit for LabVIEW. Support DLL.
 * Copyright (C) 2009-2026 Konstantin Shifershteyn. All rights reserved.
 * Distributed under the terms of the MIT License.
 * ********************************************************************* */

#pragma once

///////////////////////////////////////////////////////////////////
// These names are defined in MS "Shlwapi.h" implicitelly included in <stdafx.h>.
// They conflict with the function names declared in the LV <extcode.h>, so the names are undefined before including <extcode.h>
#undef		StrCat
#undef		StrCpy
#undef		StrCpyN
#undef		StrCmp
#undef		StrCmpN

#include	<extcode.h>
///////////////////////////////////////////////////////////////////


// ==================================================
// Data types used for communication with LabVIEW VIs
// ==================================================

// LabVIEW: menu coordinates
typedef struct {
	int32	x;
	int32	y;
} LVCoords;

// LabVIEW: Timestamp (128 bit)
typedef struct {
	uInt64	fract;
	int64	secs;
} LVTime128;

// -----------------------------------------------------

// LabVIEW: 1D Array of uInt32
typedef struct {
	int32		size;
	uInt32		data[1];
} LVA1_U32, **LVA1_U32_Hdl;

// LabVIEW: 1D Array of uInt64
typedef struct {
	int32		size;
	#if defined(_M_X64)
	int32		padding;
	#endif
	uInt64		data[1];
} LVA1_U64, **LVA1_U64_Hdl;

// LabVIEW: 1D Array of Strings
typedef struct {
	int32		size;
	#if defined(_M_X64)
	int32		padding;
	#endif
	LStrHandle	data[1];
} LVA1STR, **LVA1STR_Hdl;


// LabVIEW: WinProgAid Handler ID
typedef struct {
	uInt64			Refnum;
	LVUserEventRef	LVEvent;
} LVWPAHdlrId;

// LabVIEW: 1D Array of WinProgAid Handler IDs
typedef struct {
	int32			size;
	#if defined(_M_X64)
	int32			padding;
	#endif
	LVWPAHdlrId		data[1];
} LVA1_WPAHdlrId, **LVA1_WPAHdlrId_Hdl ;



// LabVIEW: Timer Statistics cluster
typedef struct {
	uInt32		type;
	LVBoolean	running;
	uInt32		timeout;
	uInt32		sinceStart;
	uInt32		sinceEvent;
	uInt32		eventCounter;
	LVTime128	tsStart;
	LVTime128	tsEvent;
	LVTime128	tsStop;
} LV_TimerStats;


// ================================================================
// FUNCTIONS
// ================================================================

// functions to manipulate LabVIEW Strings
extern	Bool32	LVStr_Equal(LStrHandle s1H, LStrHandle s2H);
extern	MgErr	LVStr_SetSize(LStrHandle strH, int32 newLen);
extern	MgErr	LVStr_SetSizeOrCreate(LStrHandle *strHP, int32 newLen);
extern	MgErr	LVStr_Create(LStrHandle *strHP, int32 len = 0);
extern	MgErr	LVStr_CopyOrCreate(LStrHandle *dstHP, LStrHandle srcH);
extern	MgErr	LVStr_CreateFromMem(LStrHandle *strHP, char *srcPnt, int32 srcLen = -1 );
extern	MgErr	LVStr_CopyFromCString(LStrHandle dstH, char *src);
extern	MgErr	LVStr_Cat(LStrHandle dstH, LStrHandle srcH);
extern	MgErr	LVStr_Dispose(LStrHandle *strHP);

// functions to manipulate LabVIEW Timestamps
extern	void	LVTime128FromTimeB64(LVTime128 *lvt, __timeb64 *ft);

