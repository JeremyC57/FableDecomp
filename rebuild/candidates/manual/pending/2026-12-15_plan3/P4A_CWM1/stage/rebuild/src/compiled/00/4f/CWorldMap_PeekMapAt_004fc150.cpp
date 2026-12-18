// CWorldMap::PeekMapAt(const C2DCoordI&) const -- the map under a world block: GetMapNumberAt(pos) (virtual, CWorldMap vftable slot 17), then
//   *Maps[number].PMap
// Leaf: ?PeekMapAt@CWorldMap@@UBEABVCMap@@ABVC2DCoordI@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004FC150: `call [vtbl+44h]` on `this`, then the CMapInfo (0x48 bytes) PMap.Data word +0x10
//   of Maps (+0x20).
// Name (P4A round 24, CWorldMap unit; was ?PeekMapAt@CWorldMap_Methods@@QAEPAVCEditMap@@PBVC2DCoordI@@@Z, a stand-in class with a vf0..vf16 slot
//   view): Ego_r.pdb / FableWin.pdb ?PeekMapAt@CWorldMap@@UBEABVCMap@@ABVC2DCoordI@@@Z; the retail RTTI vftable placement (??_7CWorldMap@@6BCBaseClassNonCopyable@@@
//   0x01244AEC) names this address. Defined on the real class of engine/CWorldMap.h (its slot order puts GetMapNumberAt(const C2DCoordI&) at +0x44).
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_GETMAPBOX
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "engine/CMapInfo.h"
#include "engine/CWorldMap.h"

const CMap& CWorldMap::PeekMapAt(const C2DCoordI& pos) const
{
    return *Maps[GetMapNumberAt(pos)].PMap;
}
