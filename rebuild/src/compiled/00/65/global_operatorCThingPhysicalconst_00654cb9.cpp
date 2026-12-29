// Original player_gui_draw_modules.obj raw-first comparison for a const physical thing.
// Leaf: ??$?8$$CBVCThingPhysical@@@@YI_NPBVCBaseObject@@ABV?$CIntelligentPointer@$$CBVCThingPhysical@@@@@Z

// Size mode: 0x00654CB9 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#include "rebuild_abi.h"
class CBaseObject;
class CThingPhysical;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW_ITEM_FIRST
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW_ITEM_FIRST_BODY
#include "engine/CIntelligentPointer.h"

template bool FABLE_FASTCALL operator==(const CBaseObject*, const CIntelligentPointer<const CThingPhysical>&);
