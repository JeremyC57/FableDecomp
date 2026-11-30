// CMap::DrawGetHeightMapSizeY() const -- the height map's size in Y
// Leaf: ?DrawGetHeightMapSizeY@CMap@@UBEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00827860: mov eax,[ecx+7448] ; ret.
// Identity: CMap vtable 0x0127252C slot 2 (rtti-vtables-full: this address in that one slot only), the CIDrawMap::DrawGetHeightMapSizeY
// override (engine/CIDrawMap.h slot 2); Ego_r.pdb / FableWin.pdb ?DrawGetHeightMapSizeY@CMap@@UBEJXZ.
// Shape (HP31, 2026-11-30): onto the shared engine/CMap.h (retail class: CIDrawMap at +0, CBaseClassNonCopyable at +4; Ego_r.pdb
// member HeightMapSizeY, decimal offset 7448) with the HP31 override declarations; was a free __fastcall stand-in on an untyped self (T3 nf324).
#define FABLE_RETAIL_CMAP_HP31_DECLS
#include "engine/CMap.h"

long CMap::DrawGetHeightMapSizeY() const
{
    return HeightMapSizeY;
}
