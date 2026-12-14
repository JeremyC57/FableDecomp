// NScript::CQR_EscortTraderScript::ForceEnableWait(const CScriptThing&) -- make the trader wait: not following, quest stage 3, stop following, hide its emote icon and stop it region-following the hero
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E23EB0, length 79 bytes.
// Callees: CGameScriptInterface slots 70 GetHero (+0x118), 230 EntityStopFollowing (+0x398), 480
// SetEntityAsRegionFollowing(const CScriptThing&, const CScriptThing&, bool) (+0x780) and 530
// EntitySetAsDisplayingEmoteIcon(const CScriptThing&, bool) (+0x848), through the interface at +0x40.
// Layout (Ego_r.pdb NScript::CQR_EscortTraderScript): TraderFollowing PDB +0x64 -> retail +0x50 (base -0x14);
// QuestStage PDB +0x148 -> retail +0x11c (base -0x14 and six PDB 16-byte vectors -> 12).
// Shape: the last call is the nested `GSI->SetEntityAsRegionFollowing(GSI->GetHero(), trader, false)`: its
// vtable is fetched into ebx before the inner GetHero call and reused for both slots.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   CScriptBase: the retail NScript model from the shared headers (FABLE_RETAIL_NSCRIPT: CScriptBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x012C1648, 5 slots, 0x40).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00e23eb0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?ForceEnableWait@CQR_EscortTraderScript@NScript@@QAEXABVCScriptThing@@@Z
// Flags: /O2 /Oy /W3
// Inferred: FableWin register_scripts.obj marks this member inline.
// Take its address to emit a selectable copy from the shared header.
#define FABLE_RETAIL_ESCORT_FORCE_ENABLE_WAIT_PASS33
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
typedef void (Owner::*Member)(const CScriptThing&);
template<Member Method> struct Reference {
    static Member Get() { return Method; }
};
template struct Reference<&Owner::ForceEnableWait>;
}
