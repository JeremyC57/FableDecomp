// std::__copy_ptrs<std::pair<const CRegion*, C3DVector>*, std::pair<const CRegion*, C3DVector>*>(first, last, result, const __false_type&) -- STLport 4.6 _algobase.h: hand the range to __copy with the random-access tag
// Leaf: ??$__copy_ptrs@PAU?$pair@PBVCRegion@@VC3DVector@@@std@@PAU12@@std@@YIPAU?$pair@PBVCRegion@@VC3DVector@@@0@PAU10@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0057F62D, 21 bytes, __fastcall, `ret 8`; size-optimised unit, the tag temporary is homed at `[ebp+0Bh]`.
// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 source. Same body as the landed 0x00433D75; it calls __copy<std::pair<const CRegion*, C3DVector>*, std::pair<const CRegion*, C3DVector>*, int> 0x0057F188 (landed).
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
class CRegion;
class C3DVector;
typedef std::pair<const CRegion*, C3DVector> CRegionPosition;
#pragma optimize("s", on)
namespace std {
template <> CRegionPosition* FABLE_FASTCALL __copy(CRegionPosition* first, CRegionPosition* last, CRegionPosition* result, const random_access_iterator_tag&, ptrdiff_t*);   // 0x0057F188
}
template CRegionPosition* FABLE_FASTCALL std::__copy_ptrs<CRegionPosition*, CRegionPosition*>(CRegionPosition*, CRegionPosition*, CRegionPosition*, const std::__false_type&);
