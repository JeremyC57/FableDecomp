// NScript::CQR_EscortTraderScript::ForceDisableFollow(const CScriptThing& trader) -- stop the trader following the hero: clear the follow expression, restart the expression-detect timer, drop the trader's minimap marker, stop it following, hide its emote icon and make it region-follow the hero no more
// NF64 (round 7, q10641): Leaf line added (the catalog lists several names at this address, so a bare grade picked the wrong one).
// Naming wave 18: the global stand-in g_pGameScriptInterface (0x0143E8F8) is pDSTGame, a CGameScriptInterfaceBase* (ESTABLISHED_SPELLINGS; the
//   virtual slots are the base interface's) -- name-only (the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E24090, length 112 bytes.
// Callees: SetTimer (slot 89, +0x164) through the game script interface global @ 0x0143E8F8, and through the quest's
// interface (+0x40): slot 352 MiniMapRemoveMarker (+0x580), slot 230 EntityStopFollowing (+0x398), slot 530
// EntitySetAsDisplayingEmoteIcon (+0x848), slot 70 GetHero (+0x118), slot 480 SetEntityAsRegionFollowing (+0x780)
// (names from ghidra_out/cgsi_slots_aligned.tsv). The quest-globals record @ 0x0143E90C holds the period at +0x9a4.
// Layout: Ego_r.pdb NScript::CQR_EscortTraderScript - 0x14: ExpressionDetectedFollow +0x70, TraderExpressionDetectTimer +0x7c.
// Shape: straight-line; the last call's first argument is `GSI->GetHero()`, evaluated after the pushes of the
// other two, both calls sharing one vtable load (ebx).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   CTimer: the retail model from engine/CTimer.h (Ego_r.pdb CTimer {long TimerIndex}, 0x4; the setter is the retail
//   operator=(long), Ego_r 0x00CCE720). Bodies the row expands inline follow the include.
//   CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
//   agentNF60: the local CScriptDef model named these members descriptively; engine/CScriptDef.h (Ego_r / FableWin names at the
//   retail offsets) names them: EscortTraderExpressionDetectPeriod -> EscortTraderExpressionDetectTimer (+0x9a4).
//   CScriptBase: the retail NScript model from the shared headers (FABLE_RETAIL_NSCRIPT: CScriptBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x012C1648, 5 slots, 0x40).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00e24090 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?ForceDisableFollow@CQR_EscortTraderScript@NScript@@QAEXABVCScriptThing@@@Z
// Flags: /O2 /Oy /W3
// Inferred: FableWin register_scripts.obj marks this member inline.
// Take its address to emit a selectable copy from the shared header.
#define FABLE_RETAIL_ESCORT_FORCE_DISABLE_FOLLOW_PASS33
#define FABLE_RETAIL_HANGING_TIMER_INLINES_PASS30
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CBASEOBJECT_ORIGINAL_ACCESS
#define FABLE_RETAIL_CSCRIPTRESOURCE_ORIGINAL_ACCESS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER_ORIGINAL_COMPLETE_MEMBERS_PASS22
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#define FABLE_RETAIL_CTIMER_ORIGINAL_ACCESS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_OUTOFLINE_GETSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/C3DVector.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CTimer.h"
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/EScriptAIPriority.h"
#undef FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/CScriptDef.h"
#include "engine/fable_script_def_global.h"
extern CGameScriptInterfaceBase* pDSTGame;
#include "engine/NScript_CQR_EscortTraderScript.h"

namespace {
typedef NScript::CQR_EscortTraderScript Owner;
typedef void (Owner::*Member)(const CScriptThing&);
template<Member Method> struct Reference {
    static Member Get() { return Method; }
};
template struct Reference<&Owner::ForceDisableFollow>;
}
