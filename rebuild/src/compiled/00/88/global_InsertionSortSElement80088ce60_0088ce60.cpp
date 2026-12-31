// std::__insertion_sort over (priority, state group)
// Leaf: ??$__insertion_sort@PAU?$pair@JPAVCAIStateGroupBase@@@std@@V?$CKeyPairCompareGreater@JPAVCAIStateGroupBase@@@@@std@@YIXPAU?$pair@JPAVCAIStateGroupBase@@@0@0V?$CKeyPairCompareGreater@JPAVCAIStateGroupBase@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0088CE60, oracle length 62 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push ebx ; push ebp ; push esi ; push edi ; mov edi,edx ; mov ebx,ecx ; cmp ebx,edi ; je E ; lea esi,[ebx+0x8] ; cmp esi,edi ; je E ; mov ebp,[comp] ; L: (push comp ; build the 8-byte copy of *i in the argument area) ; mov edx,esi ; mov ecx,ebx ; call __linear_insert ; add esi,0x8 ; cmp esi,edi ; jne L ; E: pop edi ; pop esi ; pop ebp ; pop ebx ; ret 4
// STLport `__insertion_sort(first, last, comp)`: `if (first != last) for (i = first + 1; i != last;
// ++i) __linear_insert(first, i, T(*i), comp);` -- the value travels BY VALUE (copied into the
// argument area) with the 4-byte comparator functor. /Gr TU (`__fastcall`: first in ecx, last in
// edx, comp on the stack). The manifest label (`_Insertion_sort1`) is propagated. One of 9 bodies.
#define FABLE_RETAIL_CAIBRAIN_INITGROUPS_PASS26
#define FABLE_RETAIL_STLP_INSERTION_SORT_BODY
#include "stlport/fable_containers.h"
#include "engine/CKeyPairCompareGreater.h"
class CAIStateGroupBase;
typedef std::pair<long, CAIStateGroupBase*> TElem;
typedef CKeyPairCompareGreater<long, CAIStateGroupBase*> TGreater;
template void __fastcall std::__insertion_sort(TElem*, TElem*, TGreater);
