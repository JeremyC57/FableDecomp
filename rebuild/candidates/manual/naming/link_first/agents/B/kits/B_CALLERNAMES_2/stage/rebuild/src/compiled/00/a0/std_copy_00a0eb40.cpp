// std::copy(_Deque_iterator<C2DVector> first, _Deque_iterator<C2DVector> last, _Deque_iterator<C2DVector> result) -- STLport copy() over deque iterators: forward to __copy_aux with the not-both-pointers __false_type tag
// Leaf: ??$copy@U?$_Deque_iterator@VC2DVector@@U?$_Nonconst_traits@VC2DVector@@@std@@@std@@U12@@std@@YI?AU?$_Deque_iterator@VC2DVector@@U?$_Nonconst_traits@VC2DVector@@@std@@@0@U10@00@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A0EB40, length 116 bytes (+ int3 padding), `ret 30h`.
// Callees: 0x00A0E790 std::__copy_aux(first, last, result, const __false_type&) (itself forwarding to the random-access __copy 0x00A0E460; deque<C2DVector> by its 8-byte elements).
// Label correction: the catalog calls this CEnginePrimitiveRenderer::AddStaticMesh (propagated across the three
// byte-identical instantiations 0x00A0E680 / 0x00A0EB40 / 0x00A0EF90, each forwarding to its own callee); the body is
// a free STLport template function of the algorithm TU.
// Shape: the algorithm TU is compiled with /Gr, so the function is `__fastcall`: the 16-byte iterator result comes
// back through the hidden pointer in ecx (kept in esi and returned in eax), the three iterators arrive by value on the
// stack (`ret 30h`). Each iterator has a user copy constructor, so every by-value argument of the forwarded call is
// built in its reserved slot (`sub esp,10h ; mov eax,esp ; mov [eax],..`); the empty `__false_type` tag (user
// constructor: no zero store) is passed by const reference in edx and homed in the dead `result` argument slot
// (`lea edx,[esp+58h]`). That sharing needs a same-TU noinline stand-in for the callee, the const-ref taker of the
// tag; extern, VC7.1 opens a `push ecx` frame word for it (the "tag over a dead argument slot" lane gap was this escape).
#define FABLE_RETAIL_STLP_COPY_NOINLINE          // __copy 0x00A0E460 stays a call, its body visible in this file as in retail
#define FABLE_RETAIL_STLP_STACK_SIZE_PUSH        // with the next two: the iterator difference __copy takes
#define FABLE_RETAIL_STLP_STACK_TOP_POP
#define FABLE_RETAIL_STLP_DEQUE_MSUBTRACT_BODY
#include "engine/C2DVector.h"
#include "stlport/fable_deque.h"

namespace std {
template <class _InputIter, class _OutputIter>
__declspec(noinline) _OutputIter __fastcall __copy_aux(_InputIter __first, _InputIter __last, _OutputIter __result, const __false_type&)
{
    return __copy(__first, __last, __result, random_access_iterator_tag(), (int*)0);
}
template <class _InputIter, class _OutputIter>
_OutputIter __fastcall copy(_InputIter __first, _InputIter __last, _OutputIter __result)
{
    return __copy_aux(__first, __last, __result, __false_type());
}
typedef _Deque_iterator<C2DVector, _Nonconst_traits<C2DVector> > _Iter;
template _Iter __fastcall copy(_Iter, _Iter, _Iter);
}
