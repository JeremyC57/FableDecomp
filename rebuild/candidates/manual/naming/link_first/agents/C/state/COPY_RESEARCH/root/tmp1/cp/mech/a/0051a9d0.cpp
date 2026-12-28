// std::fill(CRegion* first, CRegion* last, CRegion const& x) -- STLport 4.6 _algobase.h: assign x to every element of [first, last)
// Leaf: ??$fill@PAVCRegion@@V1@@std@@YIXPAVCRegion@@0ABV1@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0051A9D0, 37 bytes, /Gr `__fastcall` TU (first argument ecx, second edx, the rest on the stack), `ret 4`.
// Identity: caller 0051d0a0 std::vector<CRegion, std::allocator<CRegion>>::_M_fill_insert; callee 00519b80 CRegion::operator=; binder ??$fill@PAVCRegion@@V1@@std@@YIXPAVCRegion@@0ABV1@@Z
// Body: the STLport 4.6 template from the shared model rebuild/include/stlport/fable_containers.h, explicitly instantiated over CRegion.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_CREGION_ASSIGN   // 0x00519B80 as in Fable.exe
#include "stlport/fable_containers.h"
#include "engine/CRegion.h"
template void std::fill<CRegion*,CRegion >(CRegion*, CRegion*, CRegion const&);
