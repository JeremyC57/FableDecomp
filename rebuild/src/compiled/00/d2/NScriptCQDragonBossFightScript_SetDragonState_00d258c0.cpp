// NScript::CQ_DragonBossFightScript::SetDragonState(EDragonState state) -- record the dragon's health state and load the matching minion / summoner targets from the script def
// Leaf: ?SetDragonState@CQ_DragonBossFightScript@NScript@@QAEXW4EDragonState@12@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D258C0, 212 bytes, `__fastcall`, one stack argument (`ret 4`).
//   FableWin symbol ?SetDragonState@CQ_DragonBossFightScript@NScript@@QAEXW4EDragonState@12@@Z. Caller: CDragon::Init
//   @ 0x00D25880 (the "Dragon" entity script, slot 2 of vtable 0x012CB770; its ParentClass +0x14), with state 0.
// Label correction: the catalog "CScriptBase_InitCheckThread" is descriptive; the caller's manifest label
//   "CBS_Teacher::Init" is propagated (it is CDragon::Init).
// Callees: CScriptBase::IsActiveThreadTerminating() @ 0x00CB7940.
// Data: pGlobalScriptDef @ 0x0143E90C: DBNumMinions{High,Medium,Low,VeryLow}Health +0xBC0..+0xBCC and
//   DBNumSummoners{...}Health +0xBD0..+0xBDC (Ego_r.pdb CScriptDef +0xC68 / +0xC78; retail = PDB - 0xA8 here, as
//   DBDragonMediumHealth PDB +0xC5C is read at +0xBB4 by CDragon::Init).
// Layout (retail = Ego_r.pdb CQ_DragonBossFightScript - 0x14, STLport vectors 12 bytes): DragonState +0x48,
//   MinionSpawnPoints +0x4C, SummonerSpawnPoints +0x58, NextSummonerSpawnPoint +0x64, TargetNumMinions +0x68,
//   TargetNumSummoners +0x6C.
// Shape: speed TU (no pragma). The state is stored first, then an if/else-if chain over the four states (`test`, then
//   `cmp 1/2/3`); each arm is the script translator's `if (IsActiveThreadTerminating()) return;` guard followed by the
//   two loads, the def pointer re-read for each (the member stores may alias it). The first arm reuses ecx = this.
//   The chain tests the member, not the argument: FableWin.exe compares [this+6Ch] four times. With the argument 0x00D259A0 comes out with another register.
// Unit: 0x00D259A0 CDragon::OnPredicateFail is a thin row of this file. FableWin.pdb has both in register_scripts.obj (q_dragonbossfight.hpp 204 to 230
//   and 376 to 381), and retail's code there has this function expanded for DS_DEAD, where only the store is left.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_DRAGON_ORIGINAL_TYPES
#define FABLE_RETAIL_DRAGON_STATE_BODY
#include "engine/fable_script_def_global.h"
#include "engine/CQ_DragonBossFightScript.h"

void NScript::CQ_DragonBossFightScript::SetDragonState(EDragonState state)
{
    DragonState = state;
    if (DragonState == DS_HEALTH_HIGH) {
        if (IsActiveThreadTerminating())
            return;
        TargetNumMinions = pGlobalScriptDef->DBNumMinionsHighHealth;
        TargetNumSummoners = pGlobalScriptDef->DBNumSummonersHighHealth;
    }
    else if (DragonState == DS_HEALTH_MEDIUM) {
        if (IsActiveThreadTerminating())
            return;
        TargetNumMinions = pGlobalScriptDef->DBNumMinionsMediumHealth;
        TargetNumSummoners = pGlobalScriptDef->DBNumSummonersMediumHealth;
    }
    else if (DragonState == DS_HEALTH_LOW) {
        if (IsActiveThreadTerminating())
            return;
        TargetNumMinions = pGlobalScriptDef->DBNumMinionsLowHealth;
        TargetNumSummoners = pGlobalScriptDef->DBNumSummonersLowHealth;
    }
    else if (DragonState == DS_HEALTH_VERY_LOW) {
        if (IsActiveThreadTerminating())
            return;
        TargetNumMinions = pGlobalScriptDef->DBNumMinionsVeryLowHealth;
        TargetNumSummoners = pGlobalScriptDef->DBNumSummonersVeryLowHealth;
    }
}

void NScript::CQ_DragonBossFightScript::CDragon::OnPredicateFail() {
    if(Me.MsgIsKilledBy("")) ParentClass.SetDragonState(DS_DEAD);
}
