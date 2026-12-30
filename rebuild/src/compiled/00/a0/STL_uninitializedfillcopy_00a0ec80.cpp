// std::__uninitialized_fill_copy(_Deque_iterator result, _Deque_iterator mid, const C2DVector& x, _Deque_iterator first, _Deque_iterator last) -- fill [result, mid) with x, then copy-construct [first, last) at mid and return the end of the copy
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A0EC80, length 191 bytes (`__fastcall`: hidden result in ecx, x in edx,
// `ret 40h`). Caller: 0x00A0F9FB (the deque fill-insert path).
// Callees: __uninitialized_fill @ 0x00A0E740 and __uninitialized_copy @ 0x00A0E3D0 (both with the __false_type tag).
// Shape: as 0x00A0EBC0 -- the forwarders written as direct calls (`__uninitialized_fill(__result, __mid, __x, __false_type());
// return __uninitialized_copy(__first, __last, __mid, __false_type());`), the copy's result built straight through the hidden
// pointer; the callees are the STLport bodies of their own rows, equal to retail.
// Leaf: ??$__uninitialized_fill_copy@U?$_Deque_iterator@VC2DVector@@U?$_Nonconst_traits@VC2DVector@@@std@@@std@@VC2DVector@@U12@@std@@YI?AU?$_Deque_iterator@VC2DVector@@U?$_Nonconst_traits@VC2DVector@@@std@@@0@U10@0ABVC2DVector@@00@Z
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
template <class _ForwardIter, class _Tp, class _InputIter>
_ForwardIter __fastcall __uninitialized_fill_copy(_ForwardIter __result, _ForwardIter __mid, const _Tp& __x, _InputIter __first, _InputIter __last)
{
    __uninitialized_fill(__result, __mid, __x, __false_type());
    return __uninitialized_copy(__first, __last, __mid, __false_type());
}
typedef _Deque_iterator<C2DVector, _Nonconst_traits<C2DVector> > _Iter;
template _Iter __fastcall __uninitialized_fill_copy(_Iter, _Iter, const C2DVector&, _Iter, _Iter);
}
