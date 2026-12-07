/* *********************************************************************
 * WinProgAid Toolkit for LabVIEW. Support DLL.
 * Copyright (C) 2009-2026 Konstantin Shifershteyn. All rights reserved.
 * Distributed under the terms of the MIT License.
 * ********************************************************************* */

#include "stdafx.h"
#include "General.h"


// ---------------------------------------
MgErr	CWPA_MainDialog::Timer_StartLow(	TD_Timer	*timer,
											UINT		nTimer,
											uInt32		type,
											LStrHandle	name,
											uInt32		timeout)
{
	MgErr	err = noErr;

	if (!timer)	goto out;

//	if (timer->type) {
	if (timer->nTimer) {
		// a running timer found
		KillTimer(timer->nTimer);
	}
	
	// copy name
	if (err = LVStr_CopyOrCreate(&(timer->name), name))
		goto out;
	// set parameters
	timer->type		= type;
	timer->time		= timeout;
	timer->counter	= 0;
	// init statistics
#pragma warning(suppress : 28159)	//next line only
	timer->ms_start	= WPA_GetTickCounter();
	timer->ms_event	= 0;
	timer->ms_stop	= 0;
	_ftime64(&(timer->ts_start));
	notime64(&(timer->ts_event));
	notime64(&(timer->ts_stop));
	// start timer
	timer->nTimer = (UINT)SetTimer(nTimer, timeout, NULL);
	if (timer->nTimer == 0) {
		err = rAddFailed;
	}
out:
	return err;
}
// -------------
MgErr	CWPA_MainDialog::Timer_StopLow(TD_Timer *timer)
{
	if (timer) {
		if (timer->nTimer) {			// kill timer
			KillTimer(timer->nTimer);
			timer->nTimer = 0;
		}
#pragma warning(suppress : 28159)	//next line only
		timer->ms_stop	= WPA_GetTickCounter();
		_ftime64(&(timer->ts_stop));
	}
	return noErr;
}
// -------------
MgErr	CWPA_MainDialog::Timer_DestroyLow(TD_Timer *timer)
{
	if (timer)	{
		Timer_StopLow(timer);			// stop timer
		timer->type = 0;				// mark as free
		LVStr_Dispose(&(timer->name));	// release name (if any)
		//timer->name	= NULL;
	}
	return noErr;
}

//#################################################################################

// ---------------------------------------
MgErr	CWPA_MainDialog::TimerArray_Create()
{
	MgErr	err = noErr;
	int32	size = m_TimerArrSize;
	
	if	(size < 4)		size = 4;
	if	(size > 4096)	size = 4096;

	m_Timers = (TD_TimerArray_Hdl)DSNewHClr(sizeof((*m_Timers)->size) + size * sizeof((*m_Timers)->data));
	if (m_Timers)	(*m_Timers)->size = size;
	else			err = mFullErr;
	return err;
}

// -------------
MgErr	CWPA_MainDialog::TimerArray_Destroy()
{
	MgErr			err = noErr;
	TD_Timer		*timer;
	int32			size;

	if (m_Timers == NULL)
		goto out;
	size = (*m_Timers)->size;

	for (int i=0; i<size; i++) {
		timer = &(*m_Timers)->data[i];
		Timer_DestroyLow(timer);
	}
	err = DSDisposeHandle(m_Timers);
	m_Timers = NULL;
out:
	return err;
}

//#################################################################################

//------------------------------
MgErr	CWPA_MainDialog::Timer_Start(uInt32 type, LStrHandle name, uInt32 timeout)
{
	int32	idx;

	TD_Timer *timer = Timer_FindName(name, &idx);
	if (timer == NULL) {
		timer = Timer_FindFree(&idx);
		if (timer == NULL)
			return rAddFailed;
	}
	return Timer_StartLow(timer, idx + 0x100, type, name, timeout);
}

//------------------------------
MgErr	CWPA_MainDialog::Timer_Stop(LStrHandle name)
{
	TD_Timer *timer = Timer_FindName(name);
	if (timer == NULL)
		return rNotFound;
	return Timer_StopLow(timer);
}

//------------------------------
MgErr	CWPA_MainDialog::Timer_Destroy(LStrHandle name)
{
	TD_Timer *timer = Timer_FindName(name);
	if (timer == NULL)
		return rNotFound;
	return Timer_DestroyLow(timer);
}

//#################################################################################

// ---------------------------------------------
// Search for Timer record by ID
// returns pointer to found Timer record or NULL
// ---------------------------------------------
//TD_Timer *	CWPA_MainDialog::Timer_FindID(UINT nTimer)
TD_Timer *	CWPA_MainDialog::Timer_FindID(UINT_PTR nTimer)
{
	MgErr			err		= noErr;
	TD_Timer		*timer	= NULL;
	int32			size;

	if (m_Timers == NULL)
		goto out;
	size  = (*m_Timers)->size;

	for (int i=0; i<size; i++) {
		timer = &(*m_Timers)->data[i];
		if (timer->nTimer == nTimer)
			goto out;
	}
out:
	return timer;
}

// ---------------------------------------------
// Search for Timer record by Name
// returns pointer to found Timer record or NULL
// ---------------------------------------------
TD_Timer *	CWPA_MainDialog::Timer_FindName(LStrHandle name, int32 *idx)
{
	TD_Timer		*timer;
	int32			size;

	if (m_Timers == NULL)
		goto out;
	size  = (*m_Timers)->size;

	for (int i=0; i<size; i++) {
		timer = &(*m_Timers)->data[i];
		if (timer->type == WPA_TIMER_NONE)
			continue;
		if (timer->name) {
			if (LVStr_Equal(name, timer->name)) {
				if (idx) *idx = i;
				return timer;
			}
		}
	}
out:
	if (idx)	*idx = -1;
	return NULL;
}

// ---------------------------------------------
// Search for free Timer record
// returns pointer to found Timer record or NULL
// ---------------------------------------------
TD_Timer *	CWPA_MainDialog::Timer_FindFree(int32 *idx)
{
	TD_Timer		*timer;
	int32			size;

	if (m_Timers == NULL)
		goto out;
	size  = (*m_Timers)->size;

	for (int i=0; i<size; i++) {
		timer = &(*m_Timers)->data[i];
		if (timer->type == WPA_TIMER_NONE) {
			if (idx) *idx = i;
			return timer;
		}
	}
out:
	if (idx)	*idx = -1;
	return NULL;
}

// ---------------------------------------------
// Builds LabVIEW 1D Array of Strings with
// names of all existing timers
// ---------------------------------------------
MgErr	CWPA_MainDialog::Timer_GetNames(LVA1STR_Hdl	TimerIdArray)
{
	MgErr		err = noErr;
	TD_Timer	*timer;
	int32		size, num = 0;

	if (m_Timers == NULL)
		goto out;
	size  = (*m_Timers)->size;

	// set array memory block to maximum possible size
//	if (err = DSSetHSzClr(TimerIdArray, sizeof((*TimerIdArray)->size) + size * sizeof((*TimerIdArray)->data[0])) )
	if (err = DSSetHSzClr(TimerIdArray, sizeof(**TimerIdArray) + (size-1) * sizeof((*TimerIdArray)->data[0])) )
		goto out;
	(*TimerIdArray)->size = 0;	

	// search for existing timers and fill output array
	for (int i=0; i<size; i++) {
		timer = &(*m_Timers)->data[i];
		if (timer->type == WPA_TIMER_NONE)
			continue;
		if (timer->name == NULL)
			continue;

		err = LVStr_CopyOrCreate(&((*TimerIdArray)->data[num]), timer->name);
		if (err)
			break;
		num += 1;
	}
	// resize memory block to actual size
//	if (err = DSSetHandleSize(TimerIdArray, sizeof((*TimerIdArray)->size) + num * sizeof((*TimerIdArray)->data[0])) )
	if (err = DSSetHandleSize(TimerIdArray, sizeof(**TimerIdArray) + (num-1) * sizeof((*TimerIdArray)->data[0])) )
		goto out;
	(*TimerIdArray)->size = num;
out:
	return err;
}

