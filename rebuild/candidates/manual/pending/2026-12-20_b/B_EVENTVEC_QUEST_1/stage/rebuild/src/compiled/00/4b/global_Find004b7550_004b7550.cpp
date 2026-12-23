// std::__find<const CRegion**, const CRegion*>(first, last, value, random_access_iterator_tag) -- STLport 4.6 _algobase.c random-access find: four-way unrolled scan, then a switch on the 0..3 remaining elements
// Leaf: ??$__find@PAPBVCRegion@@PBV1@@std@@YIPAPBVCRegion@@PAPBV1@0ABQBV1@ABUrandom_access_iterator_tag@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004B7550, 112 bytes, __fastcall (first in ecx, last in edx), `ret 8` (value, tag).
// Form: the landed twin 0x00A7D0E0 with CRegion; explicit instantiation of the shared stlport/fable_algorithm.h body, so pick-any.
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
class CRegion;
template const CRegion** FABLE_FASTCALL std::__find<const CRegion**, const CRegion*>(const CRegion**, const CRegion**, const CRegion* const&, const std::random_access_iterator_tag&);
