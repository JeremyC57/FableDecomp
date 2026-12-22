// std::vector<std::pair<const CRegion*, C3DVector> >::_M_insert_overflow -- STLport 4.6: grow to size + max(size, n), copy both halves and construct the new elements between them
// Leaf: ?_M_insert_overflow@?$vector@U?$pair@PBVCRegion@@VC3DVector@@@std@@V?$allocator@U?$pair@PBVCRegion@@VC3DVector@@@std@@@2@@std@@IAEXPAU?$pair@PBVCRegion@@VC3DVector@@@2@ABU32@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00580A7B, 180 bytes, `ret 14h`.
// Element: std::pair<const CRegion*, C3DVector> (16 bytes; CTCHeroStats::HousePositions, retail +0x160): the only
// caller is its push_back @ 0x00581132 (called by the landed CTCHeroStats::AddHousePosition 0x0057CB4B).
// Callees: malloc @ 0x00BFEA0E / free @ 0x00BFEA14 (the inline allocate / `_M_clear` deallocate),
// __uninitialized_copy(first, last, result, const __false_type&) @ 0x0057F658, the pair copy ctor @ 0x0057F092
// (manifest label "GFToScreen" is propagated; four dword copies), __uninitialized_fill_n(first, n, x, const
// __false_type&) @ 0x0057F683 (both `/Gr` `__fastcall`, landed as UninitCopy/UninitFillN_CElement16).
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR
#pragma optimize("s", on)
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
class CRegion;
template void std::vector<std::pair<const CRegion*, C3DVector> >::_M_insert_overflow(std::pair<const CRegion*, C3DVector>*, const std::pair<const CRegion*, C3DVector>&, const std::__false_type&, unsigned int, bool);
