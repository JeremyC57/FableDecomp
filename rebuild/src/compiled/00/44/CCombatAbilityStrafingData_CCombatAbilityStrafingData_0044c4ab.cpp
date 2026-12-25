// CCombatAbilityStrafingData::CCombatAbilityStrafingData(ECombatAbilityInterfaceType interfaceType) -- the base part with the interface type, then a rotation speed of 20
// Leaf: ??0CCombatAbilityStrafingData@@QAE@W4ECombatAbilityInterfaceType@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0044C4AB, 31 bytes.
// Name: FableWin.pdb 0x0194D627 (one PDB). It stores the class table 0x012324AC.
// Class: engine/CCombatAbilityStrafingData.h with the members and the virtual functions of the PDB class record, so the table this unit writes has all 4 slots of Fable.exe.
// Shape: the definition modules are compiled for size. The pragma stands behind engine/CDefString.h and before the combat ability classes: in Fable.exe their small inline functions are compiled for size, the ones of the bases are not.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOMBATABILITY_INTERFACE_CTORS
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYSTRAFINGDATA
#include "fable_string.h"
#include "engine/CDefString.h"
#pragma optimize("s", on)
#include "engine/CCombatAbilityStrafingData.h"

CCombatAbilityStrafingData::CCombatAbilityStrafingData(ECombatAbilityInterfaceType interfaceType)
    : CCombatAbilityData(interfaceType)
    , RotationSpeed(20.0f)
{
}
