// CWorldMap::GetMap(long) -- the map of a slot
// Leaf: ?GetMap@CWorldMap@@UAEAAVCMap@@J@Z
// Name: FableWin.pdb 0x01C781D0; slot 18 of the class table 0x01244AEC in Fable.exe.
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_GETMAPBOX
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "engine/CMapInfo.h"
#include "engine/CWorldMap.h"

CMap& CWorldMap::GetMap(long map)
{
    return *Maps[map].PMap;
}
