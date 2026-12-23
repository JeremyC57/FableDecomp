// std::__linear_insert(pair<unsigned long,unsigned long>* first, pair<unsigned long,unsigned long>* last, pair<unsigned long,unsigned long> val, less<pair<unsigned long,unsigned long> > comp) -- insertion-sort step: a value below *first shifts [first, last) up one slot and goes first, anything else goes through the unguarded insert
// Leaf: ??$__linear_insert@PAU?$pair@KK@std@@U12@U?$less@U?$pair@KK@std@@@2@@std@@YIXPAU?$pair@KK@0@0U10@U?$less@U?$pair@KK@std@@@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A6B820, 109 bytes, `ret 0Ch` (link-time __fastcall: first in ecx, last
//   in edx, the 8-byte pair value and the empty comparator on the stack).
// Callee: 0x00A6B1A0 std::__unguarded_linear_insert (same instantiation, out of line).
// Caller: 0x00A6B97B, the landed __insertion_sort 0x00A6B950 (`__linear_insert(first, i, T(*i), comp)`).
// Identity: the manifest's "InsertionSort_InsertElement_u64Pair" is descriptive. Element = std::pair<unsigned long,
//   unsigned long> under the default less<pair> (unsigned `ja/jb` on first, `jae` on second), as in the catalogued
//   _Push_heap 0x00A6B1E0 / _Adjust_heap 0x00A6B4F0 of the same TU.
// Shape: STLport `if (comp(val, *first)) { copy_backward(first, last, last + 1); *first = val; } else
//   __unguarded_linear_insert(last, val, comp);` -- copy_backward is fully inlined down to SGI __copy_backward with
//   the random-access tag (`for (n = last - first; n > 0; --n) *--result = *--last;`, a counted esi loop); the else arm
//   rebuilds val in the argument area (`sub esp,8 ; mov eax,esp`: STLport's user pair copy constructor).
// Form (link names): explicit instantiation of the shared STLport 4.6 header body on the element and comparator of the PDB; the comments above describe the local models it replaced.
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_DECAL_HEAP
#define FABLE_RETAIL_STLP_INSERTION_SORT_BODY
#define FABLE_RETAIL_STLP_UNGUARDED_LINEAR_INSERT_BODY
#define FABLE_RETAIL_STLP_SORT_COPY_BACKWARD_AUX_INLINE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
typedef std::pair<unsigned long, unsigned long> TElem;
typedef std::less<TElem> TLess;
template void __fastcall std::__linear_insert(TElem*, TElem*, TElem, TLess);
