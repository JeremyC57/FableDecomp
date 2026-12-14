// NScript::CQR_EscortTraderScript::CTraderToEscort::GetRandomSpeech() -- while the escorted trader follows (quest stage 2) or waits (stage 3), pick one of the 10 follow / 5 wait speech lines at random, never either of the last two picks of that kind, yielding a script frame per rejected pick (or other stage); the empty string when the script is done
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E23F30, length 347 bytes (`ret 4`, CCharString by hidden pointer).
// Callees: CCharString default ctor @ 0x0099E4B0, copy ctor @ 0x0099EC30, operator= @ 0x0099EFB0, dtor @ 0x0099EAE0,
//   rand @ 0x00BFEB16, the entity script's IsDone @ 0x00F35B30 (manifest label "CCreatureAction_TrollWhackGroundBase::
//   Initialise" is propagated), the game script interface (+4) slot 7 (+0x1c, one script frame).
// Layout: Ego_r.pdb NScript::CQR_EscortTraderScript::CTraderToEscort (44 bytes): ParentClass +0x14 (CQR_EscortTraderScript*), PMasterData +0x18,
//   lastRandomSpeechFollowIdx1/2 +0x1c/+0x20, lastRandomSpeechWaitIdx1/2 +0x24/+0x28 (as the PDB).
//   CQR_EscortTraderScript (retail, read here): RandomSpeechFollow[10] +0x88, RandomSpeechWait[5] +0xb0, QuestStage +0x11c
//   (Ego_r.pdb +0x9c / +0xc4 / +0x148: the record's earlier members are 0x14 smaller in retail and each of the six
//   std::vector<CCharString> route members is 12 bytes, not 16).
// Shape: the landed CAC_Owner::GetRandomSpeech (0x00E2E440) with two stages: an empty string, a copy of it returned on every
//   IsDone exit, and the chosen line assigned to a third local and copied out (no NRVO).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00e23f30 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetRandomSpeech@CTraderToEscort@CQR_EscortTraderScript@NScript@@AAE?AVCCharString@@XZ
// Flags: /O2 /Oy /W3
// Inferred: FableWin register_scripts.obj marks this member inline.
// Take its address to emit a selectable copy from the shared header.
#define FABLE_RETAIL_ESCORT_GET_RANDOM_SPEECH_PASS33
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
#define FABLE_RETAIL_ESCORT_TRADER_INIT_PASS29
#define FABLE_RETAIL_CQR_ESCORTTRADERSCRIPT_TRADERTOESCORT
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
#include <stdlib.h>
#include "engine/NScript_CQR_EscortTraderScript.h"

namespace {
typedef NScript::CQR_EscortTraderScript::CTraderToEscort Owner;
typedef CCharString (Owner::*Member)();
template<Member Method> struct Reference {
    static Member Get() { return Method; }
};
template struct Reference<&Owner::GetRandomSpeech>;
}
