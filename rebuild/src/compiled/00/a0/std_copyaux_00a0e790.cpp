// std::__copy_aux(_Deque_iterator<C2DVector>, _Deque_iterator<C2DVector>, _Deque_iterator<C2DVector>, const __false_type&) -- STLport copy() step for deque iterators: forward to the random-access __copy with the iterator category and a null distance pointer
// Leaf: ??$__copy_aux@U?$_Deque_iterator@VC2DVector@@U?$_Nonconst_traits@VC2DVector@@@std@@@std@@U12@@std@@YI?AU?$_Deque_iterator@VC2DVector@@U?$_Nonconst_traits@VC2DVector@@@std@@@0@U10@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A0E790, 118 bytes (`ret 30h`).
// Label correction: the catalog calls this CNavigatorAStar::MoveToNavLineOfSightProximity (a propagated name; that PDB signature
//   has 12 arguments and a thiscall `this`). The body is a `__fastcall` template: ecx = the hidden result iterator (returned in
//   eax), edx = the unused `const __false_type&`, three 16-byte deque iterators {cur, first, last, node} by value (0x30 bytes).
//   It is called from the copy() forwarder at 0x00A0EB40 and calls __copy (0x00A0E460, label "DequeIterator_CopyForward"),
//   whose distance arithmetic (`sar 3`, 16 elements per node) gives 8-byte elements: deque<C2DVector> in this module.
// Shape: `__copy(first, last, result, random_access_iterator_tag(), (ptrdiff_t*)0)` -- the empty tag temporary lives in the
//   dead slot of `result` and goes in edx by reference; the three iterator copies are built in the argument area right to left.
//   The tag shares that dead slot only when __copy (the const-ref taker of the tag) has a same-TU noinline stand-in;
//   extern, VC7.1 opens a `push ecx` frame word for it (the "tag over a dead argument slot" lane gap was this escape).
#define FABLE_RETAIL_STLP_COPY_NOINLINE          // __copy 0x00A0E460 stays a call, its body visible in this file as in retail
#define FABLE_RETAIL_STLP_STACK_SIZE_PUSH        // with the next two: the iterator difference __copy takes
#define FABLE_RETAIL_STLP_STACK_TOP_POP
#define FABLE_RETAIL_STLP_DEQUE_MSUBTRACT_BODY
#include "engine/C2DVector.h"
#include "stlport/fable_deque.h"

namespace std {
template <class _InputIter, class _OutputIter>
_OutputIter __fastcall __copy_aux(_InputIter __first, _InputIter __last, _OutputIter __result, const __false_type&)
{
    return __copy(__first, __last, __result, random_access_iterator_tag(), (int*)0);
}
typedef _Deque_iterator<C2DVector, _Nonconst_traits<C2DVector> > _Iter;
template _Iter __fastcall __copy_aux(_Iter, _Iter, _Iter, const __false_type&);
}
