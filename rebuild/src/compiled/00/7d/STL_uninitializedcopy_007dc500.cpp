// std::__uninitialized_copy(const vector<CCard*>* first, const vector<CCard*>* last, vector<CCard*>* result, const __false_type&) -- STLport copy-construct a range of card-pointer vectors (the blackjack hands) into raw storage: each copy allocates exactly the source size and memmoves the pointers; returns the end of the copies
// Leaf: ??$__uninitialized_copy@PAV?$vector@PAVCCard@@V?$allocator@PAVCCard@@@std@@@std@@PAV12@@std@@YIPAV?$vector@PAVCCard@@V?$allocator@PAVCCard@@@std@@@0@PAV10@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007DC500, 115 bytes (+13 int3), /Gr __fastcall (first in ecx, last in edx,
//   result and the tag reference on the stack, `ret 8`).
// Identity: the vector<vector<CCard*> > growth/copy helper of the CTCTavernGameCardBlackjack TU (PlayersCards; the
//   element copy is vector<CCard*>'s). The catalog label "std_vector_DeepCopy" is descriptive.
// Callees: malloc @ 0x00BFEA0E, memmove @ 0x00BFEAE6.
// Shape: STLport `for (; __first != __last; ++__first, ++__cur) _Construct(&*__cur, *__first); return __cur;` over the
//   inline vector copy constructor (the landed-shape 0x007ACEA0 `_Vector_base(__x.size(), a)` with the zeroed words,
//   `allocate(n)` = malloc(n * 4) or null reusing the zero register) whose element copy is the trivial
//   __uninitialized_copy (`__copy_trivial`: memmove unless empty, result advanced by the byte count).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "stlport/fable_containers.h"
class CCard;

template std::vector<CCard*>* __fastcall std::__uninitialized_copy(std::vector<CCard*>*, std::vector<CCard*>*, std::vector<CCard*>*, const std::__false_type&);
