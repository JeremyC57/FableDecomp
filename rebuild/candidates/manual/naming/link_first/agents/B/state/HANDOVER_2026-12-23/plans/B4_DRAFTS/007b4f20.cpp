// std::back_insert_iterator<vector<CCrimeWaitingForBribe> >::operator=(const CCrimeWaitingForBribe& value) -- append one bribe record through the iterator's vector (STLport push_back inlined: construct in place, or grow through _M_insert_overflow) and return the iterator
// Leaf: ??4?$back_insert_iterator@V?$vector@VCCrimeWaitingForBribe@@V?$allocator@VCCrimeWaitingForBribe@@@std@@@std@@@std@@QAEAAV01@ABVCCrimeWaitingForBribe@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007B4F20, 69 bytes (+11 int3), thiscall `ret 4`, returns this.
// Callees: vector<CCrimeWaitingForBribe>::_M_insert_overflow(pointer, const T&, const __false_type&, size_type, bool)
//   0x007B4BE0 (`ret 14h`; element loops, no memmove: STLport's __false_type path).
// Identity: no direct callers (an emitted COMDAT of the CTCGuard TU, whose save path copies the guard's
//   deque<CCrimeWaitingForBribe> PendingCrimes into a vector through back_inserter: copy 0x007B52B0 -> __copy_aux
//   0x007B51B0 -> __copy 0x007B5030). Catalog label "std_pair_InsertAt" is descriptive.
// Shape: STLport `container->push_back(value); return *this;` with push_back = `if (_M_finish != _M_end_of_storage)
//   { _Construct(_M_finish, x); ++_M_finish; } else _M_insert_overflow(_M_finish, x, __false_type(), 1, true);` -- the
//   placement-new null test, the 8-byte record copied through edi/edx, `add [ecx+4],8`. The empty tag temporary is
//   homed on the value's argument slot (`lea edx,[esp+10h]` pushed before the value itself): VC7.1 does that only when
//   _M_insert_overflow has a same-TU noinline body that reads the value and never touches the (unnamed) tag.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_BACK_INSERTER
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "stlport/fable_containers.h"
#include "engine/CCrimeWaitingForBribe.h"
template std::back_insert_iterator<std::vector<CCrimeWaitingForBribe> >& std::back_insert_iterator<std::vector<CCrimeWaitingForBribe> >::operator=(const CCrimeWaitingForBribe&);
