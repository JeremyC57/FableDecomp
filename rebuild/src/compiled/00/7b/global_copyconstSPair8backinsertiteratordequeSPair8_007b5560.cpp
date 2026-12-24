// std::copy<const CCrimeWaitingForBribe*, back_insert_iterator<deque<CCrimeWaitingForBribe> > >(...) -- STLport copy into a deque back-inserter: dispatch to the random-access __copy
// Leaf: ??$copy@PBVCCrimeWaitingForBribe@@V?$back_insert_iterator@V?$deque@VCCrimeWaitingForBribe@@V?$allocator@VCCrimeWaitingForBribe@@@std@@@std@@@std@@@std@@YI?AV?$back_insert_iterator@V?$deque@VCCrimeWaitingForBribe@@V?$allocator@VCCrimeWaitingForBribe@@@std@@@std@@@0@PBVCCrimeWaitingForBribe@@0V10@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007B5560, 33 bytes, __fastcall: the hidden result pointer in ecx (returned in
//   eax), first in edx (passed straight through), last / result on the stack (`ret 8`). Unreferenced twin of the
//   __copy_aux 0x007B5530, here with the __copy_aux dispatch inlined. Callee: __copy(first, last, result,
//   random_access_iterator_tag(), (int*)0) 0x007B5400.
// Name: by form (STLport 4.6 template instance of the bribe deque CTCGuard::PendingCrimes); no PDB name set has it.
// Shape: the empty tag temporaries have user constructors (no zero byte store) and the random_access_iterator_tag
//   is homed in the dead `result` argument slot.
#include "fable_compiler.h"
#define FABLE_STLPORT_DEQUE_PUSH_BACK
#define FABLE_RETAIL_STLP_BACK_INSERTER
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#include "stlport/fable_deque.h"
#include "engine/CCrimeWaitingForBribe.h"

typedef std::back_insert_iterator<std::deque<CCrimeWaitingForBribe> > CBribeInserter;

namespace std {
// STLport 4.6 _algobase.h: the body of the shared header's copy(), which it only declares under this opt-in
template <class _InputIter, class _OutputIter>
FABLE_FORCEINLINE _OutputIter __fastcall __copy_aux(_InputIter __first, _InputIter __last, _OutputIter __result, const __false_type&)
{
    return __copy(__first, __last, __result, random_access_iterator_tag(), (int*)0);
}
template <class _InputIter, class _OutputIter>
_OutputIter __fastcall copy(_InputIter __first, _InputIter __last, _OutputIter __result)
{
    return __copy_aux(__first, __last, __result, __false_type());
}
}
template CBribeInserter __fastcall std::copy(const CCrimeWaitingForBribe*, const CCrimeWaitingForBribe*, CBribeInserter);
