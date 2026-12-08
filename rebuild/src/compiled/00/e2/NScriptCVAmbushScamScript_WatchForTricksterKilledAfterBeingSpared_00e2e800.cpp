// NScript::CV_AmbushScamScript::WatchForTricksterKilledAfterBeingSpared(CScriptThing trickster) -- wait (one script frame at a time) until
//   the spared trickster is killed by the hero, then set TricksterKilledAfterBeingSpared
// Leaf: ?WatchForTricksterKilledAfterBeingSpared@CV_AmbushScamScript@NScript@@QAEXVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E2E800, 184 bytes, `ret 0Ch` (the by-value CScriptThing).
// Identity: Ego_r.pdb + FableWin.pdb ?WatchForTricksterKilledAfterBeingSpared@CV_AmbushScamScript@NScript@@QAEXVCScriptThing@@@Z
//   (tier 1b: bound by landed callers); engine/CV_AmbushScamScript.h already declares it.
// Callees: CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0 ("SCRIPT_NAME_HERO" 0x0125D1C8);
//   CScriptBase::IsActiveThreadTerminating 0x00CB7940; ~CScriptThing 0x004AA840 (out of line at the late exit), ~CBaseClass 0x0099A2E0,
//   operator delete 0x00BFE9BC (the inline ~CScriptThing at the in-loop terminate return); CGameScriptInterface NewScriptFrame
//   (slot 7) through Game +0x40; the thing's implementation slot 18 MsgIsKilledBy (+0x48) behind the inlined null-safe wrapper.
// Shape: the landed by-value-thing watchers (CV_TalentlessBardScript::WatchForAttack 0x00ED9790): plain-inline ~CScriptThing and
//   MsgIsKilledBy defined after the header; VC7.1 expands the dtor at the in-loop return and calls 0x004AA840 at the late exit.
// Layout (engine/CV_AmbushScamScript.h): TricksterKilledAfterBeingSpared +0x59.
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CV_AmbushScamScript.h"
#include "engine/CGameScriptInterface.h"

// Retail expands these at this row's sites: defined inline after the headers (as the landed 0x00ED9790).
inline CScriptThing::~CScriptThing() {}
inline bool CScriptThing::MsgIsKilledBy(const CCharString& killer) const { if (!PImp.Data) return false; return PImp->MsgIsKilledBy(killer); }

void NScript::CV_AmbushScamScript::WatchForTricksterKilledAfterBeingSpared(CScriptThing trickster)
{
    while (!(trickster.MsgIsKilledBy("SCRIPT_NAME_HERO"))) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    TricksterKilledAfterBeingSpared = true;
}