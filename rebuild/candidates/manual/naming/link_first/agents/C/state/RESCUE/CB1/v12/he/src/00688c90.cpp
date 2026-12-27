// CInputProcessTargetLockCycleTargets::AddToInterface(CInputProcessManager& manager) -- takes the threshold for a click from the combat definition of the hero
// Leaf: ?AddToInterface@CInputProcessTargetLockCycleTargets@@UAE_NAAVCInputProcessManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00688C90, 169 bytes, thiscall, `ret 4`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Slot 1. Calls: CPlayer::PeekPControlledCreature 0x00487DD0, GetPHeroCombatDef 0x00663340, CInputProcessGameBase::AddToInterface.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_HEROCOMBATDEF
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_CONTROLLEDCREATURE
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_CAINPUTPROCESS_ADDTOINTERFACE
#define FABLE_RETAIL_CAINPUTPROCESS_INIT
#define FABLE_RETAIL_INPUTPROCESS_VTABLE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CPlayer.h"
#include "engine/CHeroCombatDef.h"
#include "engine/CInputProcessTargetLockCycleTargets.h"

extern bool g_targetLockAllowPulsesOnly;                                 // 0x013BA8B0

bool CInputProcessTargetLockCycleTargets::AddToInterface(CInputProcessManager& manager)
{
    LastButtonPressure = 0.0f;
    ClickAcceptancePulseTimer = -1;
    AllowPulsesOnly = g_targetLockAllowPulsesOnly;
    CDefPointer<const CHeroCombatDef> def;
    const CThingPlayerCreature* creature = MyPlayer->PeekPControlledCreature();
    if (creature && !creature->IsDead()) {
        def = creature->GetPHeroCombatDef();
        ButtonPressureThresholdForClick = def->TargetingPressureFractionThresholdForToggle;
    } else {
        ButtonPressureThresholdForClick = 0.75f;
    }
    bool added = CInputProcessGameBase::AddToInterface(manager);
    return added;
}
