// Original player_gui_draw_modules.obj raw-first comparison for a const physical thing.
// Leaf: ??$?8$$CBVCThingPhysical@@@@YI_NPBVCBaseObject@@ABV?$CIntelligentPointer@$$CBVCThingPhysical@@@@@Z

#include "rebuild_abi.h"
class CBaseObject;
class CThingPhysical;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW_ITEM_FIRST
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW_ITEM_FIRST_BODY
#include "engine/CIntelligentPointer.h"

template bool FABLE_FASTCALL operator==(const CBaseObject*, const CIntelligentPointer<const CThingPhysical>&);
