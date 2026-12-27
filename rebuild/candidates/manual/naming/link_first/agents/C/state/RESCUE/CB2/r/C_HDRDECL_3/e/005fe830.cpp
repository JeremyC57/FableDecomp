// CTCInventoryMap::FindMarkerPositionsForActiveRegion() -- collect the active region's quest positions, then its teleport positions
// Leaf: ?FindMarkerPositionsForActiveRegion@CTCInventoryMap@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005FE830, 16 bytes.
// Callees: FindQuestsForActiveRegion @ 0x005FD0F0, FindTeleportsForActiveRegion @ 0x005FD1D0 (tail jump). No reference in Fable.exe reaches it.
// Name: Ego_r.pdb and FableWin.pdb. In Ego_r.pdb the function has the same 16 bytes of room: it stands at 0x00251B00 of the code section and
//   CreateMiniMapMarkers follows at 0x00251B10. In FableWin.pdb it stands directly before FindQuestsForActiveRegion, which it calls first.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYMAP_FINDTELEPORTSFORACTIVEREGION
#define FABLE_RETAIL_CTCINVENTORYMAP_FINDMARKERPOSITIONSFORACTIVEREGION
#include "engine/CTCInventoryMap.h"

void CTCInventoryMap::FindMarkerPositionsForActiveRegion()
{
    FindQuestsForActiveRegion();
    FindTeleportsForActiveRegion();
}
