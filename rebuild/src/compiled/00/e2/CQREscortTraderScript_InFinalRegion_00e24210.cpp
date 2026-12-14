// NScript::CQR_EscortTraderScript::InFinalRegion() -- is the currently loaded region the last region of the trade route's static route list
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E24210, length 68 bytes.
// Callees: Compare @ 0x00411570 (`__fastcall(a, b)`, landed) under the inlined CCharString operator== (same
// block, null blocks, lengths at +4, then Compare == 0 as `neg ; sbb ; inc`).
// Layout (Ego_r.pdb NScript::CQR_EscortTraderScript - 0x14, then - 0x18 after the six PDB 16-byte vectors): TradeRoute
// +0xc4, RouteDynamic[3] +0xc8, RouteStatic[3] +0xec (12-byte vectors {first, last, end}),
// CurrentLoadedRegion +0x114.
// Shape: `return CurrentLoadedRegion == RouteStatic[TradeRoute].back();` with back() = `*(m_pLast - 1)`. The inline
// CCharString operator== re-reads `m_pStringData` at every use (no cached block locals), left operand first in the
// identity test: VC7.1 then CSEs the right operand's ADDRESS (`last - 1`) into a temporary emitted as its own
// `sub eax,4 ; mov eax,[eax]`; with cached block locals the single load folds into `[eax-4]` (solved by the shared
// retry advisor).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   CScriptBase: the retail NScript model from the shared headers (FABLE_RETAIL_NSCRIPT: CScriptBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x012C1648, 5 slots, 0x40).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00e24210 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?InFinalRegion@CQR_EscortTraderScript@NScript@@QAE_NXZ
// Flags: /O2 /Oy /W3
// Inferred: FableWin register_scripts.obj marks this member inline.
// Take its address to emit a selectable copy from the shared header.
#define FABLE_RETAIL_ESCORT_IN_FINAL_REGION_PASS33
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
template struct Reference<&Owner::InFinalRegion>;
}
