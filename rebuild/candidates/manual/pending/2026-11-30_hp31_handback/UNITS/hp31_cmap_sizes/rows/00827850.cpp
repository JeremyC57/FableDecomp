// CMap::DrawGetHeightMapSizeX() const -- the height map's size in X
// Leaf: ?DrawGetHeightMapSizeX@CMap@@UBEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00827850: mov eax,[ecx+7444] ; ret.
// Identity: CMap vtable 0x0127252C slot 1 (rtti-vtables-full: this address in that one slot only), the CIDrawMap::DrawGetHeightMapSizeX
// override (engine/CIDrawMap.h slot 1); Ego_r.pdb / FableWin.pdb ?DrawGetHeightMapSizeX@CMap@@UBEJXZ.
// Shape (HP31, 2026-11-30): onto the shared engine/CMap.h (retail class: CIDrawMap at +0, CBaseClassNonCopyable at +4; Ego_r.pdb
// member HeightMapSizeX, decimal offset 7444) with the HP31 override declarations; was a free __fastcall stand-in on an untyped self (T3 nf324).
#define FABLE_RETAIL_CMAP_HP31_DECLS
#include "engine/CMap.h"

long CMap::DrawGetHeightMapSizeX() const
{
    return HeightMapSizeX;
}
