#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_DIRECT
#include "engine/CIntelligentPointer.h"
class CThingBuilding;
template CIntelligentPointer<CThingBuilding>& CIntelligentPointer<CThingBuilding>::operator=(const CIntelligentPointer<CThingBuilding>&);
