// std::vector<C2DCoordI>::resize(size_type n, const C2DCoordI& x) -- erase the tail 0x00515C20, or _M_fill_insert 0x00656A40
// Leaf: ?resize@?$vector@VC2DCoordI@@V?$allocator@VC2DCoordI@@@std@@@std@@QAEXIABVC2DCoordI@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00656FAB, thiscall, `ret 8`.
// Identity: called by the CDrawQuickAccessIcons constructor 0x00652F0A on its EffectPositions member and by resize(n) 0x00657069 of the same vector.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/C2DCoordI.h"
template void std::vector<C2DCoordI>::resize(size_type, const C2DCoordI&);
