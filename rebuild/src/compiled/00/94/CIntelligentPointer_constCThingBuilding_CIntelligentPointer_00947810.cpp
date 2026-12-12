// Leaf: ??$?0VCThingBuilding@@@?$CIntelligentPointer@$$CBVCThingBuilding@@@@QAE@AAV?$CIntelligentPointer@VCThingBuilding@@@@@Z
// VC7.1 emits the original mutable-source converting constructor and const-building vtable.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#include "fable_string.h"
#include "engine/CThingBuilding.h"
#include "engine/CIntelligentPointer.h"

template CIntelligentPointer<const CThingBuilding>::CIntelligentPointer(CIntelligentPointer<CThingBuilding>&);
