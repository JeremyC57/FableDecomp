// Leaf: ?FindMarkerPositionsForActiveRegion@CTCInventoryMap@@AAEXXZ
// CTCInventoryMap::FindMarkerPositionsForActiveRegion() -- finds the quest markers and then the teleports of the active region.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005FE830, 16 bytes. Private member in Ego_r.pdb, Ego_d.pdb and FableWin.pdb; in
//   FableWin.exe (0x0208E840) it is the only caller of FindTeleportsForActiveRegion and calls the same two functions.
#define FABLE_RETAIL_CTCINVENTORYMAP_FINDQUESTSFORACTIVEREGION_ONE
#define FABLE_RETAIL_CTCINVENTORYMAP_FINDTELEPORTSFORACTIVEREGION_ONE
#define FABLE_RETAIL_CTCINVENTORYMAP_FINDFORACTIVEREGION_CALLER_ONE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#include "stlport/fable_containers.h"
#include "fable_string.h"
class CPersistContext;
#include "engine/CTCInventoryMap.h"

void CTCInventoryMap::FindMarkerPositionsForActiveRegion()
{
    FindQuestsForActiveRegion();
    FindTeleportsForActiveRegion();
}
