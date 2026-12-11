// Leaf: ??$?9VCThingBuilding@@@@YI_NABV?$CIntelligentPointer@VCThingBuilding@@@@PBVCBaseObject@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_ITEM_NE
#include "engine/CIntelligentPointer.h"

class CThingBuilding;
template bool FABLE_FASTCALL operator!=<CThingBuilding>(
    const CIntelligentPointer<CThingBuilding>& pointer, const CBaseObject* item);
