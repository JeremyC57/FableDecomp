// std::deque<CCrimeWaitingForBribe>::_M_push_back_aux_v(const CCrimeWaitingForBribe& t) -- STLport deque push_back slow path: copy the value, make room for one more node at the back of the map, allocate the new 128-byte node buffer, construct the value at the old finish cursor and step the finish iterator onto the new node
// Leaf: ?_M_push_back_aux_v@?$deque@VCCrimeWaitingForBribe@@V?$allocator@VCCrimeWaitingForBribe@@@std@@@std@@IAEXABVCCrimeWaitingForBribe@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007B4F70, 111 bytes (+1 int3), thiscall `ret 4`.
// Callees: deque::_M_reallocate_map(size_type nodes_to_add, bool add_at_front) 0x007B4980, malloc 0x00BFEA0E.
// Identity: called from the inline deque::push_back of back_insert_iterator<deque<CCrimeWaitingForBribe> >::operator=
//   0x007B5270 and __copy 0x007B5400 (and a tail jump at 0x007B5108); the deque is CTCGuard::PendingCrimes.
//   Catalog label "StdVector_PushBack" is descriptive.
// Form: explicit instantiation of the shared stlport templates on engine/CCrimeWaitingForBribe.h; the full STLport name (allocator argument, protected member).
// Shape: STLport 4.5 `value_type __t_copy = __t; _M_reserve_map_at_back(); *(_M_finish._M_node + 1) =
//   _M_map_size.allocate(buffer_size()); _Construct(_M_finish._M_cur, __t_copy); _M_finish._M_set_node(_M_finish._M_node
//   + 1); _M_finish._M_cur = _M_finish._M_first;` (no EH: the TU is built without exceptions). The copy lives in
//   edi/ebx from the entry; `_M_reserve_map_at_back(1)` is `if (2 > _M_map_size - (_M_finish._M_node - _M_map))
//   _M_reallocate_map(1, false)`; allocate(0x80 / 8 = 16) folds to `malloc(0x80)`.
#define FABLE_STLPORT_DEQUE_PUSH_BACK
#define FABLE_STLPORT_DEQUE_PUSH_BACK_AUX_NOINLINE
#include "stlport/fable_deque.h"
#include "engine/CCrimeWaitingForBribe.h"
template void std::deque<CCrimeWaitingForBribe>::_M_push_back_aux_v(const CCrimeWaitingForBribe&);
