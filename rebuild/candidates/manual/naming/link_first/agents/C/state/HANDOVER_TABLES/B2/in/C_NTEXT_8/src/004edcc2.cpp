// std::__copy_backward_ptrs(CPrizeScoreDef* first, CPrizeScoreDef* last, CPrizeScoreDef* result, const __false_type&) -- STLport backward copy for the non-POD prize score def: assign the 48-byte elements of [first, last) downward ending at result, return the new start
// Leaf: ??$__copy_backward_ptrs@PAVCPrizeScoreDef@@PAV1@@std@@YIPAVCPrizeScoreDef@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EDCC2, 81 bytes, `ret 8` (/Gr __fastcall: first in ecx, last in edx; result and the
//   tag reference on the stack).
// Caller: 0x004EDBD1, the vector<CPrizeScoreDef> insert path (shift the tail up one slot before assigning the new element;
//   the same body copy-constructs through CPrizeScoreDef's copy ctor 0x004EDC9B and _Construct 0x004EAC30).
// Label correction: the catalog's "Vector_InsertCopyRange_Backward_0x30" is descriptive; the element is CPrizeScoreDef
//   (0x30: the 0x28 CDefClassBase, Score +0x28, Mult +0x2C; vtable 0x012437D4 stored by its landed copy ctor 0x004EDC9B).
// Callee: CDefClassBase::operator=(const CDefClassBase&) @ 0x00431F10.
// Shape: STLport `__copy_backward_ptrs(first, last, result, __false_type)` = `__copy_backward(first, last, result,
//   random_access_iterator_tag(), (ptrdiff_t*)0)` inlined: `for (n = last - first; n > 0; --n) *--result = *--last;` with
//   the count from the size-TU division (`push 30h ; cdq ; pop ecx ; idiv ecx`), the running result in its argument slot
//   (`sub [ebp+8],30h`, re-homed: `mov ebx,[ebp+8] ; mov [ebp+8],ebx`), the source walked as `result + (last - result)`.
//   the operator= of the header is spelled out and __forceinline (base operator= out of line, then Score, then Mult),
//   as is __copy_backward (the size TU would out-line both). Frame-pointer size TU: `optimize("y", off)` + `("s", on)`.
// Model: engine/CPrizeScoreDef.h.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPRIZESCOREDEF_ASSIGN_FORCEINLINE
#include "fable_compiler.h"
#include "engine/CPrizeScoreDef.h"
#pragma optimize("y", off)
#pragma optimize("s", on)

namespace std {
struct __false_type { __false_type() { } };
struct random_access_iterator_tag { random_access_iterator_tag() { } };
template <class _RandomAccessIter, class _BidirectionalIter, class _Distance>
FABLE_FORCEINLINE _BidirectionalIter __copy_backward(_RandomAccessIter first, _RandomAccessIter last, _BidirectionalIter result,
                                                 const random_access_iterator_tag&, _Distance*)
{
    for (_Distance n = last - first; n > 0; --n)
        *--result = *--last;
    return result;
}
template <class _BidirectionalIter1, class _BidirectionalIter2>
_BidirectionalIter2 __fastcall __copy_backward_ptrs(_BidirectionalIter1 first, _BidirectionalIter1 last, _BidirectionalIter2 result, const __false_type&)
{
    return __copy_backward(first, last, result, random_access_iterator_tag(), (int*)0);
}
template CPrizeScoreDef* __fastcall __copy_backward_ptrs<CPrizeScoreDef*, CPrizeScoreDef*>(CPrizeScoreDef* first, CPrizeScoreDef* last,
                                                                          CPrizeScoreDef* result, const __false_type&);
}
