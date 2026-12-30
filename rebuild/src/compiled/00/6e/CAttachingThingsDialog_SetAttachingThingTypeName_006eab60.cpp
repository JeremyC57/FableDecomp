// CCombatManager::RegisterSequence(creator, name) -- records the function that creates a combat sequence under the name of the sequence
// Leaf: ?RegisterSequence@CCombatManager@@AAEXP6IPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@ZVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006EAB60, 71 bytes. Called 63 times by RegisterCombatSequences 0x008B0D10.
// Name: Ego_r.pdb, Ego_d.pdb and FableWin.pdb (private); the debug build (FableWin 0x02417C60) builds the pair from the two arguments and inserts it.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOMBATMANAGER_REGISTERCOMBATSEQUENCES
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
class CCombatSequenceBase;
#include "engine/CCombatManager.h"

void CCombatManager::RegisterSequence(CCombatSequenceBase* (FABLE_FASTCALL* creator)(CThingCreatureBase&, CThingCreatureBase&), CCharString name)
{
    RegisteredCombatSequences.insert(std::pair<const CCharString, CCombatSequenceBase* (FABLE_FASTCALL*)(CThingCreatureBase&, CThingCreatureBase&)>(name, creator));
}
