// CCombatAbilityAttackBase::CCombatAbilityAttackBase(ECombatAbilityInterfaceType interfaceType) -- the definition base, then the melee attack data for the interface type
// Leaf: ??0CCombatAbilityAttackBase@@QAE@W4ECombatAbilityInterfaceType@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0044C503, 50 bytes.
// Name: Ego_r.pdb 0x00451E5C, FableWin.pdb 0x0194CFD0. It stores the class table 0x012324D4.
// Class: engine/CCombatAbilityAttackBase.h with the members and the virtual functions of the PDB class record, so the table this unit writes has all 25 slots of Fable.exe.
// Shape: the definition modules are compiled for size. The pragma stands behind engine/CSubDefClassBase.h and before the combat ability classes: in Fable.exe their small inline functions are compiled for size, the ones of the bases are not.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOMBATABILITY_INTERFACE_CTORS
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYMELEEATTACKDATA
#define FABLE_RETAIL_CCOMBATABILITYATTACKBASE
#define FABLE_RETAIL_CCOMBATABILITYATTACKBASE_TRANSFER
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
#pragma optimize("s", on)
#include "engine/CCombatAbilityAttackBase.h"

CCombatAbilityAttackBase::CCombatAbilityAttackBase(ECombatAbilityInterfaceType interfaceType)
    : CombatAbility(interfaceType)
{
}
