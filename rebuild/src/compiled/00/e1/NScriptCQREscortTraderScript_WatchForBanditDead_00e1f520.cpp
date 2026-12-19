// NScript::CQR_EscortTraderScript::WatchForBanditDead(CScriptThing bandit) -- watch thread: frame by frame until the attacking bandit is killed; then (unless terminating) count it in BanditKillCount
// Leaf: ?WatchForBanditDead@CQR_EscortTraderScript@NScript@@QAEXVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E1F520, 183 bytes, thiscall, `ret 0Ch` (the CScriptThing by value, destroyed by the callee).
// Callees: CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0 ("" 0x0122D70E); the bandit's implementation slot 18
//   MsgIsKilledBy (+0x48) behind the inline null-safe wrapper; Game (+0x40) slot 7 NewScriptFrame; CScriptBase::IsActiveThreadTerminating
//   0x00CB7940; ~CScriptThing inline on the early return and out of line 0x004AA840 on the normal exit. Layout (Ego_r.pdb):
//   BanditKillCount +0x58 (`inc dword ptr [esi+58h]`).
// Name: Ego_r.pdb + FableWin.pdb ?WatchForBanditDead@CQR_EscortTraderScript@NScript@@QAEXVCScriptThing@@@Z. The landed
//   CAttackingBandit::Init 0x00E1F3E0 registers it under a stand-in spelling (NAME_FIXES.tsv). Header: engine/NScript_CQR_EscortTraderScript.h, which declares
//   it unconditionally.
// New manifest row (missing-code inventory, kit MC3_NAMEFIX_1); byte twin of WatchForDeputy2Killed 0x00D16AF0 but for the counter.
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

inline CScriptThing::~CScriptThing() {}
inline bool CScriptThing::MsgIsKilledBy(const CCharString& killer) const { if (!PImp.Data) return false; return PImp->MsgIsKilledBy(killer); }

void NScript::CQR_EscortTraderScript::WatchForBanditDead(CScriptThing bandit)
{
    while (!(bandit.MsgIsKilledBy(""))) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    BanditKillCount++;
}
