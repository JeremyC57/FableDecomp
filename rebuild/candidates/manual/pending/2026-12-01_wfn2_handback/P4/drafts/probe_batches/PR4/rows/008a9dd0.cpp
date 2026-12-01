// Leaf: ?AddNewRumourToCategory@CGameScriptInterface@@UBEXABVCCharString@@0@Z
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
// Name fix (WN2D, 2026-12-01, wfn2 pool 4): the callee 0x008AE5E0 is FableWin.pdb ?AddGossip@CTCAIScratchpad@@SIXVCCharString@@0@Z
//   (public static __fastcall, two by-value strings, `ret 8`), declared by engine/CTCAIScratchpad.h under
//   FABLE_RETAIL_CTCAISCRATCHPAD_ADDGOSSIP; the free CGameScriptInterface_AddRumourToCategoryEx stand-in and the row-local
//   CCharString model are gone (fable_string.h, copy constructor 0x0099EC30 out of line).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCAISCRATCHPAD_ADDGOSSIP
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAIScratchpad.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"

void CGameScriptInterface::AddNewRumourToCategory(const class CCharString& rumourCategory, const class CCharString& rumourText) const
{
    CTCAIScratchpad::AddGossip(rumourCategory, rumourText);
}
// Flatten route (flatten_pilot v4, NF324): CGameScriptInterface_AddNewRumourToCategory -> CGameScriptInterface::AddNewRumourToCategory, the RTTI-placed PDB member; class model: engine/CGameScriptInterface.h under FABLE_RETAIL_NSCRIPT.
