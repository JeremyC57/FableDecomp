// NScript::CQ_BountyHuntScript::WatchForDecapitation(CScriptThing target) -- wait (one script frame at a time) until the hero hits the
//   (by-value) target with a decapitating blow, then record BountyHuntDecapitation in the master script data
// Leaf: ?WatchForDecapitation@CQ_BountyHuntScript@NScript@@QAEXVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D16FD0, 190 bytes, `ret 0Ch` (the by-value CScriptThing).
// Identity: Ego_r.pdb + FableWin.pdb ?WatchForDecapitation@CQ_BountyHuntScript@NScript@@QAEXVCScriptThing@@@Z (tier 1b: bound by
//   landed callers).
// Callees: CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0 ("SCRIPT_NAME_HERO" 0x0125D1C8);
//   CScriptBase::IsActiveThreadTerminating 0x00CB7940; ~CScriptThing 0x004AA840 (out of line at the late exit), ~CBaseClass 0x0099A2E0,
//   operator delete 0x00BFE9BC (the inline ~CScriptThing at the in-loop terminate return); CGameScriptInterface NewScriptFrame
//   (slot 7) through Game +0x40; the thing's implementation slot 23 MsgIsHitByWithDecapitate (+0x5c) behind the inlined null-safe
//   wrapper (out of line 0x004AAB70).
// Shape: the landed by-value-thing watchers (CV_TalentlessBardScript::WatchForAttack 0x00ED9790): plain-inline ~CScriptThing and
//   the wrapper defined after the header; VC7.1 expands the dtor at the in-loop return and calls 0x004AA840 at the late exit.
// Layout: MasterScriptData +0x44 (engine/CQ_SunnyvaleMasterData.h BountyHuntDecapitation +0xd9).
// Model: engine/CQ_BountyHuntScript.h, add-only opt-in FABLE_RETAIL_CQ_BOUNTYHUNTSCRIPT_WATCHFORDECAPITATION (declaration).
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_BOUNTYHUNTSCRIPT_WATCHFORDECAPITATION
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CQ_BountyHuntScript.h"
#include "engine/CGameScriptInterface.h"

// Retail expands these at this row's sites: defined inline after the headers (as the landed 0x00ED9790).
inline CScriptThing::~CScriptThing() {}
// One-definition shape: the body of the self row 0x004AAB70 (retail's out-of-line copy), so this TU's pick-any COMDAT equals it.
inline bool CScriptThing::MsgIsHitByWithDecapitate(const CCharString& attacker) const { const CScriptThing* imp = PImp.Data; if (!imp) return false; return imp->MsgIsHitByWithDecapitate(attacker); }

void NScript::CQ_BountyHuntScript::WatchForDecapitation(CScriptThing target)
{
    while (!(target.MsgIsHitByWithDecapitate("SCRIPT_NAME_HERO"))) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    MasterScriptData->BountyHuntDecapitation = true;
}