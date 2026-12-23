// std::__uninitialized_fill_n(vector<CCard*>* first, unsigned int n, const vector<CCard*>& x, const __false_type&) -- STLport construct n copies of one card-pointer vector (a blackjack hand) into raw storage: each copy allocates exactly x's size and memmoves the pointers; returns the end of the copies
// Leaf: ??$__uninitialized_fill_n@PAV?$vector@PAVCCard@@V?$allocator@PAVCCard@@@std@@@std@@IV12@@std@@YIPAV?$vector@PAVCCard@@V?$allocator@PAVCCard@@@std@@@0@PAV10@IABV10@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007DC580, 127 bytes (+1 int3), /Gr __fastcall (first in ecx, n in edx, the
//   value and the tag references on the stack, `ret 8`).
// Identity: the vector<vector<CCard*> > fill helper of the CTCTavernGameCardBlackjack TU (PlayersCards), next to the
//   range copy 0x007DC500. The catalog label "Vector_Allocate_Triplets" is descriptive.
// Callees: malloc @ 0x00BFEA0E, memmove @ 0x00BFEAE6.
// Shape: STLport `for (; __n > 0; --__n, ++__cur) _Construct(&*__cur, __x); return __cur;` (unsigned count: `jbe`,
//   the count spilled to the `push ecx` word) over the inline vector copy constructor of 0x007DC500.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "stlport/fable_containers.h"
class CCard;

template std::vector<CCard*>* __fastcall std::__uninitialized_fill_n(std::vector<CCard*>*, unsigned int, const std::vector<CCard*>&, const std::__false_type&);
