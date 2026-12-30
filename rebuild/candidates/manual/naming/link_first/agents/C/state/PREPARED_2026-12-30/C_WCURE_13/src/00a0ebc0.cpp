// std::__uninitialized_copy_fill(_Deque_iterator first1, _Deque_iterator last1, _Deque_iterator first2, _Deque_iterator last2, const C2DVector& x) -- copy-construct [first1, last1) to first2, then fill the rest of [first2, last2) with x
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A0EBC0, length 191 bytes (`__fastcall`: x in ecx, `ret 40h`, + int3 padding).
// Caller: 0x00A0F75F (the deque fill-insert path).
// Callees: __uninitialized_copy @ 0x00A0E3D0 and __uninitialized_fill @ 0x00A0E740 (both with the __false_type tag).
// Shape: the two forwarders written out as direct calls -- `_ForwardIter __mid2 = __uninitialized_copy(__first1, __last1,
// __first2, __false_type()); __uninitialized_fill(__mid2, __last2, __x, __false_type());`: the mid iterator and the copy's tag
// share first2's dead argument slot (`lea edx,[esp+58h] ; lea ecx,[esp+58h]`). Spelled through the inline
// uninitialized_copy / uninitialized_fill forwarders, VC7.1 drops the copy call's tag (no `lea edx`) and re-colours the
// argument copies (187 v 191). The two callees are the
// STLport bodies of their own rows 0x00A0E3D0 / 0x00A0E740, whose copies here equal retail; no inline control is needed.
// Leaf: ??$__uninitialized_copy_fill@U?$_Deque_iterator@VC2DVector@@U?$_Nonconst_traits@VC2DVector@@@std@@@std@@U12@VC2DVector@@@std@@YIXU?$_Deque_iterator@VC2DVector@@U?$_Nonconst_traits@VC2DVector@@@std@@@0@000ABVC2DVector@@@Z
// Model: STLport 4.6 as TLC links it -- deque<C2DVector> (Ego_r.pdb: CJoystickPositionTracker::RecentPositions) with
// 8-byte elements in 0x80-byte node buffers (16 per node); the deque is {_M_start, _M_finish, _M_map, _M_map_size} =
// +0x00/+0x10/+0x20/+0x24, an iterator {_M_cur, _M_first, _M_last, _M_node}; the allocator is malloc 0x00BFEA0E / free
// 0x00BFEA14 (deallocate null-tests). The TU's free functions are `__fastcall` (/Gr): a 16-byte iterator result comes back
// through the hidden pointer in ecx, the first register-sized argument goes in edx (ecx when there is no hidden result).
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_DEQUE_UNINIT_FILL_BODY
#include "engine/C2DVector.h"
#include "stlport/fable_deque.h"

namespace std {
template <class _InputIter, class _ForwardIter, class _Tp>
void __fastcall __uninitialized_copy_fill(_InputIter __first1, _InputIter __last1, _ForwardIter __first2, _ForwardIter __last2, const _Tp& __x)
{
    _ForwardIter __mid2 = __uninitialized_copy(__first1, __last1, __first2, __false_type());
    __uninitialized_fill(__mid2, __last2, __x, __false_type());
}
typedef _Deque_iterator<C2DVector, _Nonconst_traits<C2DVector> > _Iter;
template void __fastcall __uninitialized_copy_fill(_Iter, _Iter, _Iter, _Iter, const C2DVector&);
}
