// Leaf: ?AddGossipVillage@CGameScriptInterface@@UBEXABVCCharString@@0@Z
// Name fix (WN2D, 2026-12-01, wfn2 pool 4): the callee 0x008AE810 is FableWin.pdb ?AddGossipVillages@CTCAIScratchpad@@SIXVCCharString@@0@Z
//   (public static __fastcall, two by-value strings), declared by engine/CTCAIScratchpad.h under
//   FABLE_RETAIL_CTCAISCRATCHPAD_ADDGOSSIPVILLAGES; the free CGameScriptInterface_AddGossipVillageEx stand-in and the row-local
//   CCharString model are gone (fable_string.h, copy constructor 0x0099EC30 out of line).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCAISCRATCHPAD_ADDGOSSIPVILLAGES
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAIScratchpad.h"

// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"

void CGameScriptInterface::AddGossipVillage(const CCharString& gossipVillage, const CCharString& gossipText) const
{
    CTCAIScratchpad::AddGossipVillages(gossipVillage, gossipText);
}
