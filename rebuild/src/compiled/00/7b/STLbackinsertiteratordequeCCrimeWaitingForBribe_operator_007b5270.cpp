// std::back_insert_iterator<deque<CCrimeWaitingForBribe> >::operator=(const CCrimeWaitingForBribe& value) -- append one bribe record through the iterator's deque (STLport push_back inlined: construct at the finish cursor while the node has room, else _M_push_back_aux_v) and return the iterator
// Leaf: ??4?$back_insert_iterator@V?$deque@VCCrimeWaitingForBribe@@V?$allocator@VCCrimeWaitingForBribe@@@std@@@std@@@std@@QAEAAV01@ABVCCrimeWaitingForBribe@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007B5270, 62 bytes (+2 int3), thiscall `ret 4`, returns this.
// Callees: deque<CCrimeWaitingForBribe>::_M_push_back_aux_v(const value_type&) 0x007B4F70.
// Identity: no direct callers (an emitted COMDAT of the CTCGuard TU, whose load path copies the transferred
//   vector<CCrimeWaitingForBribe> back into the guard's deque PendingCrimes through back_inserter: __copy
//   0x007B5400). Catalog label "std_pair_PushBack" is descriptive.
// Form: explicit instantiation of the shared stlport templates on engine/CCrimeWaitingForBribe.h; the full STLport name (allocator argument).
// Shape: STLport `container->push_back(value); return *this;` with deque::push_back = `if (_M_finish._M_cur !=
//   _M_finish._M_last - 1) { _Construct(_M_finish._M_cur, t); ++_M_finish._M_cur; } else _M_push_back_aux_v(t);`
//   (finish iterator at +0x10: cur +0x10, last +0x18); the placement-new null test and the 8-byte copy through edi/edx.
//   Retail STLport deque layout: _M_start +0, _M_finish +0x10, _M_map +0x20, _M_map_size +0x24.
#define FABLE_STLPORT_DEQUE_PUSH_BACK
#define FABLE_RETAIL_STLP_BACK_INSERTER
#include "stlport/fable_deque.h"
#include "engine/CCrimeWaitingForBribe.h"
template std::back_insert_iterator<std::deque<CCrimeWaitingForBribe> >& std::back_insert_iterator<std::deque<CCrimeWaitingForBribe> >::operator=(const CCrimeWaitingForBribe&);
