// std::__insertion_sort(pair<long, CRandomAppearanceMorph::CSkeletalMorph>* first, pair<long, CRandomAppearanceMorph::CSkeletalMorph>* last, CKeyPairCompareLess<long, CRandomAppearanceMorph::CSkeletalMorph> comp) -- STLport: insertion-sort [first, last) by linear insertion of each element
// Leaf: ??$__insertion_sort@PAU?$pair@JVCSkeletalMorph@CRandomAppearanceMorph@@@std@@V?$CKeyPairCompareLess@JVCSkeletalMorph@CRandomAppearanceMorph@@@@@std@@YIXPAU?$pair@JVCSkeletalMorph@CRandomAppearanceMorph@@@0@0V?$CKeyPairCompareLess@JVCSkeletalMorph@CRandomAppearanceMorph@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0086C830, length 83 bytes (`ret 4`).
// Identity: the landed callers name this body `__insertion_sort`; the element is the entry of CRandomAppearanceMorph::SkeletalMorphs,
//   whose map sorts through 0x0086DD80. Callee: `__linear_insert(first, last, value, comp)` @ 0x0086C620 (`__fastcall`).
// Callers: the landed __final_insertion_sort 0x0086CFF0 and the landed sort 0x0086DD80 (two calls each).
// Shape: SGI/STLport `__insertion_sort(first, last, comp)`, `__fastcall` (first in ecx, last in edx, the 4-byte functor on
//   the stack, `ret 4`): an empty range returns at once; for every i in [first + 1, last) the out-of-line
//   `__linear_insert(first, i, *i, comp)` is called with the element passed BY VALUE (STLport supplies `*__i` as `__val`):
//   the functor is pushed, `sub esp,N ; mov eax,esp` reserves the value slot and the copy constructor fills it in place.
//   STLport's pair has a USER copy constructor (`first(p.first), second(p.second)`): the key word is stored first, then
//   the POD second is block-copied through `add eax,4 ; mov edx,edi` with an induction register at &i->second. With the
//   implicit pair copy constructor the whole 16 bytes go as one block (tried).
// B_SH_SORT_SKELMORPH (2026-12-22): the row-local models the notes above mention are replaced by the shared headers. Bytes unchanged.
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_INSERTION_SORT_BODY
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CArray.h"
#include "engine/CRandomAppearanceMorph.h"
#include "engine/CVectorMap.h"
typedef std::pair<long, CRandomAppearanceMorph::CSkeletalMorph> TElem;
typedef CKeyPairCompareLess<long, CRandomAppearanceMorph::CSkeletalMorph> TLess;
template void __fastcall std::__insertion_sort(TElem*, TElem*, TLess);
