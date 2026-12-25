// CWorldMap::DrawGetGranularity() const -- the size of a map block, for CIDrawWorldMap (`this` is that base, +0x04)
// Leaf: ?DrawGetGranularity@CWorldMap@@UBEJXZ
// Name: Ego_r.pdb 0x004CE950 and FableWin.pdb 0x01C860C0; slot 3 of the class table 0x01244AB4 in Fable.exe.
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_GETMAPBOX
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "engine/CMapInfo.h"
#include "engine/CWorldMap.h"

long CWorldMap::DrawGetGranularity() const
{
    return Granularity;
}
