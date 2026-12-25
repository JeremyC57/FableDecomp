// CWorldMap::IsMapUsed(long) const -- is the map slot in use?
// Leaf: ?IsMapUsed@CWorldMap@@UBE_NJ@Z
// Name: Ego_r.pdb 0x004EAA30 and FableWin.pdb 0x01C78160; slot 11 of the class table 0x01244AEC in Fable.exe.
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_GETMAPBOX
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "engine/CMapInfo.h"
#include "engine/CWorldMap.h"

bool CWorldMap::IsMapUsed(long map) const
{
    return Maps[map].Used;
}
