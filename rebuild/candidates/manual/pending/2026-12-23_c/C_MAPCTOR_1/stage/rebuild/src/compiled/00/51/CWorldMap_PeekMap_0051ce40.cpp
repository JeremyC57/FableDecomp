// CWorldMap::PeekMap(long) const -- the map of a slot, read only
// Leaf: ?PeekMap@CWorldMap@@UBEABVCMap@@J@Z
// Name: Ego_r.pdb 0x004EAA50 and FableWin.pdb 0x01C78420; slot 19 of the class table 0x01244AEC in Fable.exe.
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_GETMAPBOX
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "engine/CMapInfo.h"
#include "engine/CWorldMap.h"

const CMap& CWorldMap::PeekMap(long map) const
{
    return *Maps[map].PMap;
}
