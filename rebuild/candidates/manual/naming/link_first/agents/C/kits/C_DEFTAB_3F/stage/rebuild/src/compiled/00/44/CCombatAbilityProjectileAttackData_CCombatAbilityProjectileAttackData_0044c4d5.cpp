// CCombatAbilityProjectileAttackData::CCombatAbilityProjectileAttackData(ECombatAbilityInterfaceType interfaceType) -- the base part with the interface type, then no strafing while shooting and a shot accuracy of 30 percent
// Leaf: ??0CCombatAbilityProjectileAttackData@@QAE@W4ECombatAbilityInterfaceType@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0044C4D5, 35 bytes.
// Name: Ego_r.pdb 0x00451E39, FableWin.pdb 0x0194D8FD. It stores the class table 0x012324C0.
// Class: engine/CCombatAbilityProjectileAttackData.h with the members and the virtual functions of the PDB class record, so the table this unit writes has all 4 slots of Fable.exe.
// Shape: the definition modules are compiled for size. The pragma stands behind engine/CDefString.h and before the combat ability classes: in Fable.exe their small inline functions are compiled for size, the ones of the bases are not.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOMBATABILITY_INTERFACE_CTORS
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYPROJECTILEATTACKDATA
#include "fable_string.h"
#include "engine/CDefString.h"
#pragma optimize("s", on)
#include "engine/CCombatAbilityProjectileAttackData.h"

CCombatAbilityProjectileAttackData::CCombatAbilityProjectileAttackData(ECombatAbilityInterfaceType interfaceType)
    : CCombatAbilityData(interfaceType)
    , AbleToStrafeAndShoot(false)
    , ShotAccuracyPercentage(30)
{
}
