/* *********************************************************************
 * WinProgAid Toolkit for LabVIEW. Support DLL.
 * Copyright (C) 2009-2026 Konstantin Shifershteyn. All rights reserved.
 * Distributed under the terms of the MIT License.
 * ********************************************************************* */

#include "stdafx.h"
#include "General.h"


// =============================================
// Handler Instance Manager: Create New Instance
// =============================================
HandlerInstance	* InstMgr_CreateInstance(void)
{
	HandlerInstance	*inst;

	::EnterCriticalSection(&HdlrExec);

	// create handler instance
	inst = (HandlerInstance	*)DSNewPClr(sizeof(HandlerInstance));
	if (inst) {
		// create handler window
		inst->win = new CWPA_MainDialog;
		if (inst->win == NULL) {
			DSDisposePtr(inst);
			inst = NULL;
			goto out;
		}
		inst->signature = HANDLER_INSTANCE_SIGNATURE;

		// Put handler to list
		InstMgr_List_AddHandler(inst);
	}
out:
	::LeaveCriticalSection(&HdlrExec);
	return inst;
}

// =============================================
// Handler Instance Manager: Destroy Instance
// =============================================
MgErr	InstMgr_DestroyInstance(HandlerInstance *inst)
{
	MgErr err = noErr;

	::EnterCriticalSection(&HdlrExec);

	if (err = InstMgr_TestHandler(inst))
		goto out;

	// remove handler from the list
	InstMgr_List_RemoveHandler(inst);

	// destroy
	if (inst->win) {
		inst->win->DestroyWindow();
		delete inst->win;
		inst->win	= NULL;
	}
	inst->signature = 0;
	inst->link		= NULL;
	err = DSDisposePtr(inst);
out:
	::LeaveCriticalSection(&HdlrExec);
	return err;
}

// =============================================
// Handler Instance Manager: Verify Pointer
// =============================================
MgErr	InstMgr_TestHandler(HandlerInstance *inst)
{
	if (! DSCheckPtr(inst)) {
		if (inst->signature == HANDLER_INSTANCE_SIGNATURE) {
			if (inst->win != NULL) {
				return noErr;
			}
		}
	}
	return mgArgErr;	//rNotFound;
}

// =================================================
// Handler Instance Manager: Add Instace to the List
// =================================================
void InstMgr_List_AddHandler(HandlerInstance *inst)
{
//	inst->link		= HdlrList;
//	HdlrList		= inst;

	inst->link = NULL;
	if (!HdlrList) {
		HdlrList = inst;
		return;
	}

	HandlerInstance *cur = HdlrList;
	while(cur->link)
		cur = cur->link;
	cur->link = inst;
	return;
}

// ======================================================
// Handler Instance Manager: Remove Instace from the List
// ======================================================
void InstMgr_List_RemoveHandler(HandlerInstance *inst)
{
	if (!HdlrList)
		return;
	if (HdlrList == inst) {
		HdlrList = HdlrList->link;
		return;
	}

	HandlerInstance *cur = HdlrList;
	while(cur->link) {
		if (cur->link == inst) {
			cur->link = (cur->link)->link;
			break;
		}
		cur = cur->link;
	}
	return;
}

