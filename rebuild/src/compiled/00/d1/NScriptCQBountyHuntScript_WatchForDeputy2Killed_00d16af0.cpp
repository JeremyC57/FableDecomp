// NScript::CQ_BountyHuntScript::WatchForDeputy2Killed(CScriptThing deputy) -- watch thread: frame by frame until the second bandit deputy is killed; then (unless terminating) set Deputy2Killed
// Leaf: ?WatchForDeputy2Killed@CQ_BountyHuntScript@NScript@@QAEXVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D16AF0, 184 bytes, thiscall, `ret 0Ch` (the CScriptThing by value, destroyed by the callee).
// Callees: CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0 ("" 0x0122D70E); the deputy's implementation slot 18
//   MsgIsKilledBy (+0x48) behind the inline null-safe wrapper; Game (+0x40) slot 7 NewScriptFrame; CScriptBase::IsActiveThreadTerminating
//   0x00CB7940; ~CScriptThing inline on the early return (vtable 0x01238C8C, counted release, operator delete 0x00BFE9BC, ~CBaseClass
//   0x0099A2E0) and out of line 0x004AA840 on the normal exit. Layout (Ego_r.pdb): Deputy2Killed +0x51.
// Name: Ego_r.pdb + FableWin.pdb ?WatchForDeputy2Killed@CQ_BountyHuntScript@NScript@@QAEXVCScriptThing@@@Z, declared by
//   engine/CQ_BountyHuntScript.h (FABLE_RETAIL_ENTITY_INIT_WATCHERS_PASS33). The landed CBH_GangDeputy2::Init 0x00D169E0 registers it
//   under a stand-in spelling (NAME_FIXES.tsv).
// New manifest row (missing-code inventory, kit MC3_NAMEFIX_1); shape of the landed WatchForDecapitation 0x00D16FD0.
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_ENTITY_INIT_WATCHERS_PASS33
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CQ_BountyHuntScript.h"
#include "engine/CGameScriptInterface.h"

inline CScriptThing::~CScriptThing() {}
inline bool CScriptThing::MsgIsKilledBy(const CCharString& killer) const { if (!PImp.Data) return false; return PImp->MsgIsKilledBy(killer); }

void NScript::CQ_BountyHuntScript::WatchForDeputy2Killed(CScriptThing deputy)
{
    while (!(deputy.MsgIsKilledBy(""))) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    Deputy2Killed = true;
}
