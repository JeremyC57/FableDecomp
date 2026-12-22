// bool operator==(const CBaseObject*, const CIntelligentPointer<CThingCreatureBase>&) -- the raw item against the pointer's item
// Leaf: ??$?8VCThingCreatureBase@@@@YI_NPBVCBaseObject@@ABV?$CIntelligentPointer@VCThingCreatureBase@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0084A950.
// Identity: placed (rebuild/oracles/placement_guesses.tsv): FableWin.pdb creature_action.obj has this instance only, and the row stands in the creature_action run. Form of the landed 0x005CBDFA.
#include "rebuild_abi.h"
class CBaseObject;
class CThingCreatureBase;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW_ITEM_FIRST
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW_ITEM_FIRST_BODY
#include "engine/CIntelligentPointer.h"
template bool FABLE_FASTCALL operator==(const CBaseObject* item, const CIntelligentPointer<CThingCreatureBase>& pointer);
