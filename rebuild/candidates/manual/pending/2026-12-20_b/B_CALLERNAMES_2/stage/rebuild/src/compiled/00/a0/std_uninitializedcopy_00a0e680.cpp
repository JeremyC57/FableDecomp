// std::uninitialized_copy(_Deque_iterator<SElement8> first, _Deque_iterator<SElement8> last, _Deque_iterator<SElement8> result) -- STLport uninitialized_copy over deque iterators: forward to the non-POD __uninitialized_copy loop with a __false_type tag and return the advanced destination
// Leaf: ??$uninitialized_copy@U?$_Deque_iterator@VC2DVector@@U?$_Nonconst_traits@VC2DVector@@@std@@@std@@U12@@std@@YI?AU?$_Deque_iterator@VC2DVector@@U?$_Nonconst_traits@VC2DVector@@@std@@@0@U10@00@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A0E680, length 116 bytes (+ int3 padding), `ret 30h`.
// Callees: 0x00A0E3D0 std::__uninitialized_copy(first, last, result, const __false_type&) (the placement-construct loop: null-tested 8-byte element copies, 0x80-byte node buffers; catalogued as DequeIterator_CopySegments).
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
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY       // the callee stays a call, its body visible in this file as in retail
#include "engine/C2DVector.h"
#include "stlport/fable_deque.h"

namespace std {
template <class _InputIter, class _ForwardIter>
_ForwardIter __fastcall uninitialized_copy(_InputIter __first, _InputIter __last, _ForwardIter __result)
{
    return __uninitialized_copy(__first, __last, __result, __false_type());
}
typedef _Deque_iterator<C2DVector, _Nonconst_traits<C2DVector> > _Iter;
template _Iter __fastcall uninitialized_copy(_Iter, _Iter, _Iter);
}
