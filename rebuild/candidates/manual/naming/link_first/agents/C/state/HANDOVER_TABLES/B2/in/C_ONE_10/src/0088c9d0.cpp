// std::__unguarded_insertion_sort_aux(first, last, value type, comp) -- unguarded insertion sort of the 8-byte keyed pairs of [first, last) (the tail pass of the final insertion sort)
// Leaf: ??$__unguarded_insertion_sort_aux@PAU?$pair@JPAVCAIStateGroupBase@@@std@@U12@V?$CKeyPairCompareGreater@JPAVCAIStateGroupBase@@@@@std@@YIXPAU?$pair@JPAVCAIStateGroupBase@@@0@00V?$CKeyPairCompareGreater@JPAVCAIStateGroupBase@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0088C9D0, length 73 bytes (+ int3 padding), `ret 8`.
// Identity: callers 0x0088CAF7, 0x0088CFAC and the landed sort 0x0088D130 (0x0088D189), which declares this body as its
//   `__unguarded_insertion_sort_aux(first + 16, last, (T*)0, comp)`. The catalog label `_Copy_impl<CNavigationPosition*>`
//   is propagated. Element and comparator as the landed __push_heap 0x0088C7C0 (descriptive names).
// Shape: STLport 4.x `__unguarded_insertion_sort_aux(first, last, _Tp*, comp)` in a /Gr TU (`__fastcall`: first in
//   ecx, last in edx, the null value-type pointer and the empty comparator on the stack, `ret 8`) with the
//   __unguarded_linear_insert of `_Tp(*i)` inlined: the copied pair in edi/ebx, the shift loop through ebp.
#define FABLE_RETAIL_CAIBRAIN_INITGROUPS_PASS26
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_UNGUARDED_LINEAR_INSERT_BODY
#define FABLE_RETAIL_STLP_UNGUARDED_INSERTION_SORT_AUX_BODY
#include "stlport/fable_containers.h"
#include "engine/CKeyPairCompareGreater.h"
class CAIStateGroupBase;
typedef std::pair<long, CAIStateGroupBase*> TElem;
typedef CKeyPairCompareGreater<long, CAIStateGroupBase*> TGreater;
template void __fastcall std::__unguarded_insertion_sort_aux(TElem*, TElem*, TElem*, TGreater);
