// std::copy_backward(_Deque_iterator<C2DVector> first, _Deque_iterator<C2DVector> last, _Deque_iterator<C2DVector> result) --
//   STLport copy_backward() over deque iterators: forward to __copy_backward_aux with the not-both-pointers __false_type tag
// Leaf: ??$copy_backward@U?$_Deque_iterator@VC2DVector@@U?$_Nonconst_traits@VC2DVector@@@std@@@std@@U12@@std@@YI?AU?$_Deque_iterator@VC2DVector@@U?$_Nonconst_traits@VC2DVector@@@std@@@0@U10@00@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A0EF90, length 116 bytes (+ int3 padding), `ret 30h`. First landed as
//   std::copy over an unidentified 8-byte "SPair8"; the catalog label CEnginePrimitiveRenderer::AddStaticMesh is propagated.
// Evidence: its only callee is 0x00A0ED80 __copy_backward_aux, which calls __copy_backward 0x00A0E850 (FINDINGS chunk 415);
//   its callers 0x00A0F173 / 0x00A0F94F sit in the deque<C2DVector> insert code of the same TU (Ego_r.pdb
//   CJoystickPositionTracker::RecentPositions is deque<C2DVector>).
// Shape: the TU is compiled with /Gr, so the function is `__fastcall`: the 16-byte iterator result comes back through the
//   hidden pointer in ecx (kept in esi and returned in eax), the three iterators arrive by value on the stack (`ret 30h`).
//   Each iterator has a user constructor, so every by-value argument of the forwarded call is built in its reserved slot;
//   the empty `__false_type` tag (user constructor: no zero store) is passed by const reference in edx and homed in the dead
//   `__result` argument slot. That sharing needs the body of __copy_backward_aux in sight (here STLport's own);
//   extern, VC7.1 opens a `push ecx` frame word for it.
#include "rebuild_abi.h"
#define FABLE_STLPORT_DEQUE_PUSH_BACK            // the iterator's operator--
#define FABLE_RETAIL_STLP_STACK_SIZE_PUSH        // with the next two: the iterator difference __copy_backward takes
#define FABLE_RETAIL_STLP_STACK_TOP_POP
#define FABLE_RETAIL_STLP_DEQUE_MSUBTRACT_BODY
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD       // with the next: __copy_backward 0x00A0E850
#define FABLE_RETAIL_STLP_PASS22_COPY_BACKWARD_FASTCALL
#define FABLE_RETAIL_STLP_DEQUE_COPY_BACKWARD_BODIES
#include "engine/C2DVector.h"
#include "stlport/fable_deque.h"

namespace std {
typedef _Deque_iterator<C2DVector, _Nonconst_traits<C2DVector> > _Iter;
template _Iter __fastcall copy_backward(_Iter, _Iter, _Iter);
}
