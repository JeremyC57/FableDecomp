// std::sort(pair<long, CRandomAppearanceMorph::CSkeletalMorph>* first, pair<long, CRandomAppearanceMorph::CSkeletalMorph>* last, CKeyPairCompareLess<long, CRandomAppearanceMorph::CSkeletalMorph> comp) -- STLport sort: introsort loop 0x0086DB30 to depth 2*lg(n), then the final insertion sort (inlined, threshold 16)
// Leaf: ??$sort@PAU?$pair@JVCSkeletalMorph@CRandomAppearanceMorph@@@std@@V?$CKeyPairCompareLess@JVCSkeletalMorph@CRandomAppearanceMorph@@@@@std@@YIXPAU?$pair@JVCSkeletalMorph@CRandomAppearanceMorph@@@0@0V?$CKeyPairCompareLess@JVCSkeletalMorph@CRandomAppearanceMorph@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0086DD80, 115 bytes, `ret 4`: first in ecx, last in edx, the empty comparator on the stack (/Gr TU).
// Callees: __introsort_loop 0x0086DB30, __insertion_sort 0x0086C830 and, for more than 16 elements, the unguarded pass behind it.
// Name: landed 0x0086BB60 (CRandomAppearanceMorph::AddSkeletalMorph) binds it; the element is the entry of CRandomAppearanceMorph::SkeletalMorphs.
// B_SH_SORT_SKELMORPH (2026-12-22): was a row-local 16-byte element model. Bytes unchanged.
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CArray.h"
#include "engine/CRandomAppearanceMorph.h"
#include "engine/CVectorMap.h"
typedef std::pair<long, CRandomAppearanceMorph::CSkeletalMorph> TElem;
typedef CKeyPairCompareLess<long, CRandomAppearanceMorph::CSkeletalMorph> TLess;
template void __fastcall std::sort(TElem*, TElem*, TLess);
