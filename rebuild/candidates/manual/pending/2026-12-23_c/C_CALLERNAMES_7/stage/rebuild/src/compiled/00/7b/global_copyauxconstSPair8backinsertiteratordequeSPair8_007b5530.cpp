// std::__copy_aux<const CCrimeWaitingForBribe*, back_insert_iterator<deque<CCrimeWaitingForBribe> > >(...) -- STLport copy dispatch: forward to the random-access __copy
// Leaf: ??$__copy_aux@PBVCCrimeWaitingForBribe@@V?$back_insert_iterator@V?$deque@VCCrimeWaitingForBribe@@V?$allocator@VCCrimeWaitingForBribe@@@std@@@std@@@std@@@std@@YI?AV?$back_insert_iterator@V?$deque@VCCrimeWaitingForBribe@@V?$allocator@VCCrimeWaitingForBribe@@@std@@@std@@@0@PBVCCrimeWaitingForBribe@@0V10@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007B5530, 33 bytes, __fastcall: the hidden result pointer in ecx (returned in
//   eax), first in edx (passed straight through), last / result / the __false_type tag on the stack (`ret 0Ch`).
//   Unreferenced. Callee: __copy(first, last, result, random_access_iterator_tag(), (int*)0) 0x007B5400. Its twin 0x007B5560 is copy() itself.
// Name: by form (STLport 4.6 template instance of the bribe deque CTCGuard::PendingCrimes); no PDB name set has it.
// Shape: the empty random_access_iterator_tag temporary is homed in the dead `result` argument slot
//   (`lea eax,[esp+10h]` after `result` was read into ecx).
#define FABLE_STLPORT_DEQUE_PUSH_BACK
#define FABLE_RETAIL_STLP_BACK_INSERTER
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#include "stlport/fable_deque.h"
#include "engine/CCrimeWaitingForBribe.h"

typedef std::back_insert_iterator<std::deque<CCrimeWaitingForBribe> > CBribeInserter;

namespace std {
// STLport 4.6 _algobase.h; __fastcall as the rest of the unit (/Gr in retail), like the landed 0x007B51B0
template <class _InputIter, class _OutputIter>
_OutputIter __fastcall __copy_aux(_InputIter __first, _InputIter __last, _OutputIter __result, const __false_type&)
{
    return __copy(__first, __last, __result, random_access_iterator_tag(), (int*)0);
}
}
template CBribeInserter __fastcall std::__copy_aux(const CCrimeWaitingForBribe*, const CCrimeWaitingForBribe*, CBribeInserter, const std::__false_type&);
