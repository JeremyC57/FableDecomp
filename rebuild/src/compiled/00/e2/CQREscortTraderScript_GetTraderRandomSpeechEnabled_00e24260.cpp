// NScript::CQR_EscortTraderScript::GetTraderRandomSpeechEnabled() -- the trader may chatter only when it is not yet in the last region of its route and the quest is in the escorting stages (2 or 3) with the trader not at its destination
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E24260, length 97 bytes.
// Callees: the inlined CCharString equality around Compare(const char*, const char*) @ 0x00411570 (`__fastcall`,
// the landed CScriptBase::OnRegionLoaded model).
// Layout: Ego_r.pdb NScript::CQR_EscortTraderScript - 0x14 with retail 12-byte vectors: TraderAtDestination +0x4b, TradeRoute
// +0xc4, RouteDynamic[3] +0xc8, RouteStatic[3] +0xec, PreviousLoadedRegion +0x110, CurrentLoadedRegion +0x114,
// QuestStage +0x11c.
// Shape: `RouteStatic[route].back()` is STLport `*(end() - 1)` (`mov eax,[esi+eax*4] ; sub eax,4 ; mov eax,[eax]`);
// the equality has `this` = CurrentLoadedRegion on the left (`cmp ecx,eax`); the stage test is `== 2 || == 3`. The
// member operator== re-reads PStringData at every use (no cached block locals): VC7.1 then keeps the back() address
// as its own CSE temporary (the unfolded `sub eax,4 ; mov eax,[eax]`), as found by the shared retry advisor.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   CScriptBase: the retail NScript model from the shared headers (FABLE_RETAIL_NSCRIPT: CScriptBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x012C1648, 5 slots, 0x40).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00e24260 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetTraderRandomSpeechEnabled@CQR_EscortTraderScript@NScript@@QAE_NXZ
// Flags: /O2 /Oy /W3
// Inferred: FableWin register_scripts.obj marks this member inline.
// Take its address to emit a selectable copy from the shared header.
#define FABLE_RETAIL_ESCORT_GET_TRADER_RANDOM_SPEECH_ENABLED_PASS33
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
typedef bool (Owner::*Member)();
template<Member Method> struct Reference {
    static Member Get() { return Method; }
};
template struct Reference<&Owner::GetTraderRandomSpeechEnabled>;
}
