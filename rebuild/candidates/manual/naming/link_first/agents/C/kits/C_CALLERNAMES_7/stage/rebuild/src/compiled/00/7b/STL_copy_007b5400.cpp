// std::__copy(const CCrimeWaitingForBribe* first, const CCrimeWaitingForBribe* last, back_insert_iterator<deque<CCrimeWaitingForBribe> > result, const random_access_iterator_tag&, int*) -- STLport random-access copy of a bribe-record array into a deque through a back inserter: n = last - first push_backs, returns the inserter
// Leaf: ??$__copy@PBVCCrimeWaitingForBribe@@V?$back_insert_iterator@V?$deque@VCCrimeWaitingForBribe@@V?$allocator@VCCrimeWaitingForBribe@@@std@@@std@@@std@@H@std@@YI?AV?$back_insert_iterator@V?$deque@VCCrimeWaitingForBribe@@V?$allocator@VCCrimeWaitingForBribe@@@std@@@std@@@0@PBVCCrimeWaitingForBribe@@0V10@ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007B5400, 105 bytes (+7 int3), `ret 10h`: /Gr __fastcall returning the 4-byte
//   back_insert_iterator through the hidden pointer in ecx (it has a user constructor), `first` in edx, then last, the
//   inserter by value, the tag reference and the distance pointer on the stack.
// Name: by form (STLport 4.6 _algobase.h template instance; CTCGuard::OnSerialise 0x007B3760 binds this spelling); no PDB name set has it.
// Form: explicit instantiation of the shared stlport templates (fable_deque.h push_back) on engine/CCrimeWaitingForBribe.h.
// Callees: deque<CCrimeWaitingForBribe>::_M_push_back_aux_v 0x007B4F70 (the inline deque::push_back's slow path).
// Identity: called by the CTCGuard transfer 0x007B3760 (call 0x007B381A: `copy(records.begin(), records.end(),
//   back_inserter(PendingCrimes))` after the vector was loaded) and twice from 0x007B5546 / 0x007B5576. Catalog label
//   "Vector_InsertRange_8byte_StdVector" is descriptive.
// Shape: STLport `for (_Distance __n = __last - __first; __n > 0; --__n) { *__result = *__first; ++__first;
//   ++__result; } return __result;` with the inserter's operator= (deque::push_back) inline: the container stays in
//   esi, the count in ebx, the hidden result pointer in ecx (spilled to the `push ecx` word around the call); the
//   empty range stores the inserter straight from its argument slot.
#define FABLE_STLPORT_DEQUE_PUSH_BACK
#define FABLE_RETAIL_STLP_BACK_INSERTER
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#include "stlport/fable_deque.h"
#include "engine/CCrimeWaitingForBribe.h"
template std::back_insert_iterator<std::deque<CCrimeWaitingForBribe> > __fastcall std::__copy(const CCrimeWaitingForBribe*, const CCrimeWaitingForBribe*, std::back_insert_iterator<std::deque<CCrimeWaitingForBribe> >, const std::random_access_iterator_tag&, int*);
