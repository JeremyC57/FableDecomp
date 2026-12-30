// STLport __insertion_sort<pair<EReactionSpeechType, long>*, ...> -- __linear_insert(first, i, T(*i), comp) @ 0x00680CB0 for every element after the first
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00680DC0, oracle length 62 bytes.
// Leaf: ??$__insertion_sort@PAU?$pair@W4EReactionSpeechType@@J@std@@V?$CKeyPairCompareLess@W4EReactionSpeechType@@J@@@std@@YIXPAU?$pair@W4EReactionSpeechType@@J@0@0V?$CKeyPairCompareLess@W4EReactionSpeechType@@J@@@Z
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push ebx ; push ebp ; push esi ; push edi ; mov edi,edx ; mov ebx,ecx ; cmp ebx,edi ; je E ; lea esi,[ebx+0x8] ; cmp esi,edi ; je E ; mov ebp,[comp] ; L: (push comp ; build the 8-byte copy of *i in the argument area) ; mov edx,esi ; mov ecx,ebx ; call __linear_insert ; add esi,0x8 ; cmp esi,edi ; jne L ; E: pop edi ; pop esi ; pop ebp ; pop ebx ; ret 4
// STLport `__insertion_sort(first, last, comp)`: `if (first != last) for (i = first + 1; i != last;
// ++i) __linear_insert(first, i, T(*i), comp);` -- the value travels BY VALUE (copied into the
// argument area) with the 4-byte comparator functor. /Gr TU (`__fastcall`: first in ecx, last in
// edx, comp on the stack). The manifest label (`_Insertion_sort1`) is propagated. One of 9 bodies.
#define FABLE_RETAIL_CVECTORMAP_SORT
#include "stlport/fable_containers.h"
#include "engine/EReactionSpeechType.h"
#include "engine/CVectorMap.h"
typedef std::pair<EReactionSpeechType, long > TEntry;
typedef CKeyPairCompareLess<EReactionSpeechType, long > TLess;
namespace std {
template <class _RandomAccessIter, class _Tp, class _Compare>
void __fastcall __linear_insert(_RandomAccessIter __first, _RandomAccessIter __last, _Tp __val, _Compare __comp);
template <class _RandomAccessIter, class _Compare>
void __fastcall __insertion_sort(_RandomAccessIter __first, _RandomAccessIter __last, _Compare __comp)
{
    if (__first == __last) return;
    for (_RandomAccessIter __i = __first + 1; __i != __last; ++__i)
        __linear_insert(__first, __i, *__i, __comp);
}
template void __fastcall __insertion_sort<TEntry*, TLess>(TEntry*, TEntry*, TLess);
}
