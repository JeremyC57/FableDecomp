// CCombatAbilityMeleeAttackData::CCombatAbilityMeleeAttackData(ECombatAbilityInterfaceType interfaceType) -- the base part with the interface type, then blockable, no knockdown, no damage
// Leaf: ??0CCombatAbilityMeleeAttackData@@QAE@W4ECombatAbilityInterfaceType@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0044C47B, 37 bytes.
// Name: Ego_r.pdb 0x00451E16, FableWin.pdb 0x0194D039. It stores the class table 0x01232498.
// Class: engine/CCombatAbilityMeleeAttackData.h with the members and the virtual functions of the PDB class record, so the table this unit writes has all 4 slots of Fable.exe.
// Shape: the definition modules are compiled for size. The pragma stands behind engine/CDefString.h and before the combat ability classes: in Fable.exe their small inline functions are compiled for size, the ones of the bases are not.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOMBATABILITY_INTERFACE_CTORS
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYMELEEATTACKDATA
#include "fable_string.h"
#include "engine/CDefString.h"
#pragma optimize("s", on)
#include "engine/CCombatAbilityMeleeAttackData.h"

CCombatAbilityMeleeAttackData::CCombatAbilityMeleeAttackData(ECombatAbilityInterfaceType interfaceType)
    : CCombatAbilityData(interfaceType)
    , Blockable(true)
    , Knockdown(false)
    , Damage(0.0f)
{
}
