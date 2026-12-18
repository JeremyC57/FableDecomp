// CWorldMap::DrawGetNoMaps() const -- the CIDrawWorldMap slot: the number of maps, Maps.size() (CArray<CMapInfo>, 0x48-byte elements)
// Leaf: ?DrawGetNoMaps@CWorldMap@@UBEJXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004FB4B0, thiscall on the CIDrawWorldMap subobject (+0x04): Maps' start / finish read at
//   +0x1C / +0x20 from that `this` (= CWorldMap +0x20 / +0x24), the byte span divided by 0x48.
// Name (P4A round 24, CWorldMap unit; was ?DrawGetNoMaps@CWorldMap@@QAEJXZ on a row-local model): Ego_r.pdb / FableWin.pdb
//   ?DrawGetNoMaps@CWorldMap@@UBEJXZ, the CIDrawWorldMap override (engine/CIDrawWorldMap.h slot 0); the retail RTTI vftable placement
//   (??_7CWorldMap@@6BCIDrawWorldMap@@@ 0x01244AB4 slot 0) names this address. Defined on the real class of engine/CWorldMap.h.
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "engine/CMapInfo.h"
#include "engine/CWorldMap.h"

long CWorldMap::DrawGetNoMaps() const
{
    return Maps.size();
}
