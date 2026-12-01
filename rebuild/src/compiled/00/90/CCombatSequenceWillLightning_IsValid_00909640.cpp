// Leaf: ?IsValid@CCombatSequence_WillLightning@@UBE_NXZ
// CCombatSequence_WillLightning::IsValid() -- valid unless the creature's will component (type 0xce) says its flag byte at +0xc is clear
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00909640, length 71 bytes (+ int3 padding).
// Callees: CVectorMap lower bound 0x004365B0 (the expanded PeekTC of the will-power indicator, TC 0xCE = TCI_AICREATURE_WILL_POWER_INDICATOR).
// HP33 (2026-12-01, F560-1): onto engine/CCombatSequence_WillLightning.h (_VIRTUAL_MODEL) over engine/CCombatSequenceBase.h (FABLE_RETAIL_CCOMBATSEQUENCEBASE
//   + HP33's _ACCESSORS: the protected inline FableWin.pdb GetCreature const), the engine CThing PeekTC (FABLE_RETAIL_CTHING_GETTC_EXPANDED,
//   the 0x00909A00 form) and engine/CTCAICreatureWillPowerIndicator.h (HP33's _ISPOWEREDUP: FableWin.pdb inline IsPoweredUp). Was the
//   row-local CThing / CTCWill / CCombatSequenceBase_Retail models and the stand-in self ?IsValid@CCombatSequence_WillLightning_Retail@@UAE_NXZ.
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
#define FABLE_RETAIL_CCOMBATSEQUENCE_WILLLIGHTNING_VIRTUAL_MODEL
#include "engine/C3DVector.h"
#include "engine/CVectorMap.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCAICreatureWillPowerIndicator.h"
#include "engine/CCombatSequence_WillLightning.h"
bool CCombatSequence_WillLightning::IsValid() const
{
    const CThingCreatureBase& creature = GetCreature();
    const CTCAICreatureWillPowerIndicator* indicator;
    if (creature.PeekTC(TCI_AICREATURE_WILL_POWER_INDICATOR, &indicator))
        return indicator->IsPoweredUp() ? true : false;
    return true;
}
