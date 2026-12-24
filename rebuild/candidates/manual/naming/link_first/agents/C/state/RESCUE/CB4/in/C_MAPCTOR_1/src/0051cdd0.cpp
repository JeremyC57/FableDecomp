// CWorldMap::GetGranularity() const -- the size of a map block
// Leaf: ?GetGranularity@CWorldMap@@UBEJXZ
// Name: Ego_r.pdb 0x004EAA00 and FableWin.pdb 0x01C78190; slot 12 of the class table 0x01244AEC in Fable.exe.
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_GETMAPBOX
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "engine/CMapInfo.h"
#include "engine/CWorldMap.h"

long CWorldMap::GetGranularity() const
{
    return Granularity;
}
