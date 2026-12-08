// NScript::CQR_EscortTraderScript::WatchForTraderDead(CScriptThing trader) -- every script frame until the (by-value) trader is killed
//   or no longer alive; when killed, remove the trader's health bar and set TraderKilled
// Leaf: ?WatchForTraderDead@CQR_EscortTraderScript@NScript@@QAEXVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E200B0, 339 bytes, `ret 0Ch` (the by-value CScriptThing).
// Identity: Ego_r.pdb + FableWin.pdb ?WatchForTraderDead@CQR_EscortTraderScript@NScript@@QAEXVCScriptThing@@@Z (tier 1b: bound by
//   landed callers); engine/NScript_CQR_EscortTraderScript.h already declares it.
// Callees: CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0 ("" 0x0122D70E); CScriptBase::IsActiveThreadTerminating
//   0x00CB7940; ~CScriptThing 0x004AA840 (out of line at the not-alive exit), ~CBaseClass 0x0099A2E0, operator delete 0x00BFE9BC (the
//   inline ~CScriptThing at the other exits); CGameScriptInterface NewScriptFrame (slot 7), RemoveQuestInfoElement (slot 338) through
//   Game +0x40; the thing's implementation slots 18 MsgIsKilledBy (+0x48) and 75 IsAlive (+0x12c) behind the inlined null-safe wrappers.
// Shape: the landed sibling WatchForExpressionWait 0x00E1FEF0 (plain-inline ~CScriptThing, ternary IsAlive wrapper).
// Layout (engine/NScript_CQR_EscortTraderScript.h): TraderKilled +0x4e, TraderHealthBarID +0x68.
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
#include "engine/NScript_CQR_EscortTraderScript.h"
#include "engine/CGameScriptInterface.h"

// Retail expands these at this row's sites: defined inline after the headers (as the landed 0x00E1FEF0).
FABLE_FORCEINLINE CScriptThing::~CScriptThing() {}
inline bool CScriptThing::MsgIsKilledBy(const CCharString& killer) const { if (!PImp.Data) return false; return PImp->MsgIsKilledBy(killer); }
inline bool CScriptThing::IsAlive() const { return PImp.Data ? PImp.Data->IsAlive() : false; }

void NScript::CQR_EscortTraderScript::WatchForTraderDead(CScriptThing trader)
{
    while (!IsActiveThreadTerminating()) {
        if (trader.MsgIsKilledBy("")) {
            if (IsActiveThreadTerminating())
                return;
            if (IsActiveThreadTerminating())
                return;
            Game->RemoveQuestInfoElement(TraderHealthBarID);
            TraderKilled = true;
            return;
        }
        if (!trader.IsAlive()) {
#pragma inline_depth(0)
            if (IsActiveThreadTerminating())
                return;
            return;
#pragma inline_depth()
        }
        Game->NewScriptFrame();
    }
}
