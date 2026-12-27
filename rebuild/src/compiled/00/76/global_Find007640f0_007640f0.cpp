// std::__find(CTCShapeManager** first, CTCShapeManager** last, CTCShapeManager* const& value, const random_access_iterator_tag&) -- STLport 4.6 search in fours, for the list of all shape managers
// Leaf: ??$__find@PAPAVCTCShapeManager@@PAV1@@std@@YIPAPAVCTCShapeManager@@PAPAV1@0ABQAV1@ABUrandom_access_iterator_tag@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007640F0, 112 bytes, __fastcall (first in ecx, last in edx), `ret 8`.
// Identity: called by the landed destructor ??1CTCShapeManager 0x00762110 at 0x0076213C on RegisteredInstantiations 0x013BAD80
//   (vector<CTCShapeManager*>) through std::remove and std::find. The text is that of the shared stlport/fable_algorithm.h.
// Form: explicit instantiation of the shared template.
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
class CTCShapeManager;
template CTCShapeManager** __fastcall std::__find(CTCShapeManager**, CTCShapeManager**, CTCShapeManager* const&, const std::random_access_iterator_tag&);
