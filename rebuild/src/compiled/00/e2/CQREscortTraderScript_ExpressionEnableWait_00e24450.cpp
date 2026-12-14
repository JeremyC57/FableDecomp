// NScript::CQR_EscortTraderScript::ExpressionEnableWait(const CScriptThing& trader, CScriptGameResourceObjectScriptedThingBase& handle) -- the hero used the "wait" expression: if the trader's scripting handle is still running a follow on the hero, re-take the trader and stop that follow; then (two script frames later) mark the trader as waiting (quest stage 3), give it its information marker back, stop it following, hide its emote icon and stop it region-following the hero
// Plan phase 5 (2026-11-05), CScriptThing wave: the local CScriptThing stand-in replaced by the shared engine/CScriptThing.h under FABLE_RETAIL_NSCRIPT (RTTI CScriptThing : CBaseClass, vtable 0x01238C8C, PImp +0x04; ~CScriptThing 0x004AA840 and the copy 0x004ABE90 declared out of line). Also: engine/CCountedPointer.h included first (the header's PImp is a by-value CCountedPointer<CScriptThing>, Data +0x04 / Info +0x08; the row never expands its members).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E24450, length 331 bytes (+ int3 padding), `ret 8`; the twin of
// ExpressionEnableFollow 0x00E242D0 up to the final block.
// Callees: CScriptBase::IsActiveThreadTerminating 0x00CB7940, the handle's IsValid 0x00CD23B9 / Release
// 0x00CD2770 (as the landed CFH_BriarRose::Main 0x00D37330) and its virtual StopFollowingThing (slot 8, +0x20) /
// IsFollowActionRunning (slot 9, +0x24) (CScriptGameResourceObjectScriptedThing vtable 0x0128D86C); through the game
// script interface (+0x40): NewScriptFrame (7), StartScriptingEntity (8), GetHero (70), EntityStopFollowing (230),
// SetThingHasInformation (360), SetEntityAsRegionFollowing (480),
// EntitySetAsDisplayingEmoteIcon (530).
// Layout: Ego_r.pdb NScript::CQR_EscortTraderScript - 0x14 (base) and - 0x18 more after its six STLport vectors, as the landed
// ForceEnableWait 0x00E23EB0: TraderFollowing +0x50, ExpressionDetectedFollow +0x70, ExpressionDetectedWait +0x71,
// RegionChangeDetected +0x118, QuestStage +0x11C.
// Shape: the script wait idiom; a nested `GSI->F(GSI->GetHero(), ...)` / `handle.F(GSI->GetHero())` fetches the
// callee's vtable before the inner GetHero call.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
//   CScriptBase: the retail NScript model from the shared headers (FABLE_RETAIL_NSCRIPT: CScriptBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x012C1648, 5 slots, 0x40).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00e24450 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?ExpressionEnableWait@CQR_EscortTraderScript@NScript@@QAEXABVCScriptThing@@AAVCScriptGameResourceObjectScriptedThingBase@@@Z
// Flags: /O2 /Oy /W3
// Inferred: FableWin register_scripts.obj marks this member inline.
// Take its address to emit a selectable copy from the shared header.
#define FABLE_RETAIL_ESCORT_EXPRESSION_ENABLE_WAIT_PASS33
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
#include "engine/NScript_CQR_EscortTraderScript.h"

namespace {
typedef NScript::CQR_EscortTraderScript Owner;
typedef void (Owner::*Member)(const CScriptThing&, CScriptGameResourceObjectScriptedThingBase&);
template<Member Method> struct Reference {
    static Member Get() { return Method; }
};
template struct Reference<&Owner::ExpressionEnableWait>;
}
