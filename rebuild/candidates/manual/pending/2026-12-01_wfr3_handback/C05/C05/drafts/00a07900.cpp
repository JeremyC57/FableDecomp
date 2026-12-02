// CRenderStateManager::Init(IDirect3DDevice9* device) -- bind the device, forget every registered state, rebuild the state table, apply the defaults and resend them all to the hardware
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A07900, length 115 bytes (+13 int3 padding).
// engine/CRenderStateManager.h: +0x04 PD3DDevice, +0x2408 AllStatesList, +0x2808 StateStackSize, +0x280C
// StateUpdateListSize, +0x2810 AllStatesListSize, +0x2814 CurrentBookmarkMask, +0x3A24 BookmarkDummyState
// (its StateType byte +0x3A35). 0x013CB508 is the render-state-manager singleton pointer.
// Callees: SetupRenderStates @ 0x00A04630, SetDefaultRenderStates @ 0x00A059E0, ForceResendRenderStatesToHardware
// @ 0x00A044E0 (all members, called out of line). Shape: one zero register (edx) for the sizes, the per-state
// StateType reset (`mov [edi+11h],dl`) and the AllStatesListSize clear; the loop bound is re-read every pass.
// NF378: ForceResendRenderStatesToHardware (0x00A044E0) bound by its PDB spelling
// ?ForceResendRenderStatesToHardware@CRenderStateManager@@QAEXXZ (was the stand-in CRenderStateManager_Methods member), declared by the
// Leaf: ?Init@CRenderStateManager@@QAEXPAUIDirect3DDevice9@@@Z
// wfr3 C05: the stand-in CRenderStateManager_Methods (and its same-TU SetDefaultRenderStates stand-in body) give way to the retail
// branch of engine/CRenderStateManager.h in its PDB member order (FABLE_RETAIL_CRENDERSTATEMANAGER +
// FABLE_RETAIL_PASS22_RENDERSTATE_ORIGINAL_METHOD_ORDER, as 0x00A63240), which declares Init, the private SetupRenderStates
// (?SetupRenderStates@CRenderStateManager@@AAEXXZ) and SetDefaultRenderStates; the self is the PDB Init.
#define FABLE_RETAIL_CRENDERSTATEMANAGER
#define FABLE_RETAIL_PASS22_RENDERSTATE_ORIGINAL_METHOD_ORDER
#include "engine/CRenderStateManager.h"

extern CRenderStateManager* g_pRenderStateManager;   // 0x013CB508

void CRenderStateManager::Init(IDirect3DDevice9* device)
{
    StateStackSize = 0;
    StateUpdateListSize = 0;
    g_pRenderStateManager = this;
    PD3DDevice = device;
    for (long i = 0; i < AllStatesListSize; ++i)
        AllStatesList[i]->StateType = 0;
    AllStatesListSize = 0;
    SetupRenderStates();
    BookmarkDummyState.StateType = 4;
    CurrentBookmarkMask = 1;
    SetDefaultRenderStates();
    ForceResendRenderStatesToHardware();
}
