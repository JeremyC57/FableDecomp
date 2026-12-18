// NScript::CQ_GuildTrainingWoodsWillScript::DoMission() -- give the hero the "first objective", wait for GuildWoods to load, spawn WatchForLeaving, run one frame, then hand over to EndMission unless the mission already failed
// Leaf: ?DoMission@CQ_GuildTrainingWoodsWillScript@NScript@@QAEXXZ
// Name: Ego_r.pdb + FableWin.pdb ?DoMission@CQ_GuildTrainingWoodsWillScript@NScript@@QAEXXZ (already declared by the shared header for the landed Main 0x00D67890).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D68AE0, 365 bytes (368 with padding), thiscall, `ret`. Referenced from CWillWhisper::Main 0x00D68810.
// Callees: CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0 ("first objective" 0x012D19FC, "GuildWoods" 0x012CD7DC,
//   "WatchForLeaving" 0x012D19EC, "" 0x0122D70E), CScriptBase::IsActiveThreadTerminating 0x00CB7940, AddSpawnedFunction 0x00CB7E50,
//   operator new 0x00BFEA1A, CSpawnedFuncBase(name, 0) 0x00CDD450 (CSpawnedFunc<..> vtable 0x012D1E1C, member +0x34 = WatchForLeaving 0x00D68C50,
//   object +0x38), EndMission 0x00D68CD0; through Game (+0x40) GiveHeroNewQuestObjective (slot 268), IsLevelLoaded (slot 11), NewScriptFrame (slot 7).
// Layout: MissionFailed +0x49 (Ego_r.pdb +0x5d).
// Model: the landed Main 0x00D67890 (same quest, same spawn spelling); the header opt-in FABLE_RETAIL_GUILD_WOODS_WILL_DOMISSION_PASS34 (new, this kit)
//   declares WatchForLeaving / EndMission. Levers: none.
#include "fable_compiler.h"
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_GUILD_WOODS_WILL_MAIN_PASS32
#define FABLE_RETAIL_GUILD_WOODS_WILL_DOMISSION_PASS34
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_BASE_OBJECT
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_GuildTrainingWoodsWillScript.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CSpawnedFunc.h"
#include "engine/TRetVoid.h"

void NScript::CQ_GuildTrainingWoodsWillScript::DoMission()
{
    TRetVoid _Fail_Val;
    Game.GiveHeroNewQuestObjective("first objective", 1);
    while (!Game.IsLevelLoaded("GuildWoods")) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating())
        return _Fail_Val.Return();
    AddSpawnedFunction(new CSpawnedFunc<CQ_GuildTrainingWoodsWillScript>("WatchForLeaving", 0, this, &CQ_GuildTrainingWoodsWillScript::WatchForLeaving), CCharString(""));
    Game.NewScriptFrame();
    if (IsActiveThreadTerminating())
        return _Fail_Val.Return();
    if (!MissionFailed)
        EndMission();
}
