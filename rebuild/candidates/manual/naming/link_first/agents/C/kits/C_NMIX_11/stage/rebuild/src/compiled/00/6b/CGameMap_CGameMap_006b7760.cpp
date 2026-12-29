// CGameMap::CGameMap(CWorld& world, CMap& map, const CGameMapInit& init) -- CBase base, own vtable, an empty cell vector, the map/world pointers and the cell grid size; when SizeX * SizeY fits a positive 32-bit count, size the cell vector to it and clear every cell
// Leaf: ??0CGameMap@@AAE@AAVCWorld@@AAVCMap@@ABVCGameMapInit@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006B7760, length 137 bytes. `ret 0Ch`.
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable @ 0x0099A2F0, vector<CGameMapCell>::resize(unsigned, const CGameMapCell&) @ 0x006B81F0 (label propagated from the
// CBrainBehaviour instantiation), CGameMap::Clear @ 0x006B7510 (landed). Vtable 0x0125D558 = CGameMap (rtti-vtables.tsv).
// Layout: Ego_r.pdb CGameMap with the retail 12-byte vector (as the landed Clear): Cells +4, Map +0x10, World +0x14, WorldSeed +0x18,
// SizeX +0x1c, SizeY +0x20.
// Shape: the init list in declaration order after the vtable store (the STLport vector's three zero words); the overflow guard is a
// 64-bit product of the INIT ARGUMENT's fields tested against [0, 0x7fffffff]; the fill value is a `CGameMapCell()` TEMPORARY of a cell
// whose user constructor does nothing (frame bytes 1..7, `lea eax,[esp+0Dh]`; a named local sits at frame byte 0).
// Headers: engine/CGameMap.h with _CTOR and _INLINE_DTOR: the empty destructor (??1 0x006B7570) is in sight, so the ??_G this object writes beside the vtable equals
//   its home 0x006B81A0 (vtable store, vector storage freed in place, the base destructor 0x0099A300 called).
// Inline-budget: FABLE_FORCEINLINE on ~CGameMap (switch _INLINE_DTOR) -- ??_G 0x006B81A0; as a plain inline body it is called there.
#define FABLE_RETAIL_CGAMEMAP
#define FABLE_RETAIL_CGAMEMAP_CTOR
#define FABLE_RETAIL_CGAMEMAP_INLINE_DTOR
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#include "engine/CGameMap.h"

CGameMap::CGameMap(CWorld& world, CMap& map, const CGameMapInit& init)
    : CBaseClassNonCopyable()
    , Map(&map)
    , World(&world)
    , SizeX(init.SizeX)
    , SizeY(init.SizeY)
{
    __int64 total = (__int64)init.SizeX * init.SizeY;
    if (total >= 0 && total <= 0x7fffffff) {
        Cells.resize(init.SizeX * init.SizeY, CGameMapCell());
        Clear();
    }
}
