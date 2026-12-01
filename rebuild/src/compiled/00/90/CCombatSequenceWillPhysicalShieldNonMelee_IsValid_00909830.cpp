// Leaf: ?IsValid@CCombatSequence_WillPhysicalShieldNonMelee@@UBE_NXZ
// CCombatSequence_WillPhysicalShieldNonMelee::IsValid() -- invalid while the creature carries interface 0x93 (bit 19 of dword +0x30), otherwise valid unless the creature's will component (type 0xce) says its flag byte at +0xc is clear
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00909830, length 84 bytes (+ int3 padding).
// Callees: CVectorMap lower bound 0x004365B0 (the expanded PeekTC of the will-power indicator, TC 0xCE = TCI_AICREATURE_WILL_POWER_INDICATOR); the bitset test of TCI_PHYSICAL_SHIELD_SPELL (0x93) first.
// HP33 (2026-12-01, F560-1): onto engine/CCombatSequence_WillPhysicalShieldNonMelee.h (_VIRTUAL_MODEL) over engine/CCombatSequenceBase.h (FABLE_RETAIL_CCOMBATSEQUENCEBASE
//   + HP33's _ACCESSORS: the protected inline FableWin.pdb GetCreature const), the engine CThing PeekTC (FABLE_RETAIL_CTHING_GETTC_EXPANDED,
//   the 0x00909A00 form) and engine/CTCAICreatureWillPowerIndicator.h (HP33's _ISPOWEREDUP: FableWin.pdb inline IsPoweredUp). Was the
//   row-local CThing / CTCWill / CCombatSequenceBase_Retail models and the stand-in self ?IsValid@CCombatSequence_WillPhysicalShieldNonMelee_Retail@@UAE_NXZ.
#include <stddef.h>
#define FABLE_RETAIL_STLP_BITSET_INDEX
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CTCAICREATUREWILLPOWERINDICATOR_ISPOWEREDUP
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_ACCESSORS
#define FABLE_RETAIL_CCOMBATSEQUENCE_WILLPHYSICALSHIELDNONMELEE_VIRTUAL_MODEL
#include "engine/C3DVector.h"
#include "engine/CVectorMap.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCAICreatureWillPowerIndicator.h"
#include "engine/CCombatSequence_WillPhysicalShieldNonMelee.h"
bool CCombatSequence_WillPhysicalShieldNonMelee::IsValid() const
{
    const CThingCreatureBase& creature = GetCreature();
    if (creature.HasTC(TCI_PHYSICAL_SHIELD_SPELL))
        return false;
    const CTCAICreatureWillPowerIndicator* indicator;
    if (creature.PeekTC(TCI_AICREATURE_WILL_POWER_INDICATOR, &indicator))
        return indicator->IsPoweredUp() ? true : false;
    return true;
}
