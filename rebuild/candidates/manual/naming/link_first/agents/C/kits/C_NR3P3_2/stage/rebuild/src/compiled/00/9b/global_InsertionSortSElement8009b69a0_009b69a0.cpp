// STLport __insertion_sort<std::pair<unsigned long, long>*, CKeyPairCompareLess<unsigned long, long> > -- __linear_insert(first, i, T(*i), comp) @ 0x009B5920 for every element after the first
// Leaf: ??$__insertion_sort@PAU?$pair@KJ@std@@V?$CKeyPairCompareLess@KJ@@@std@@YIXPAU?$pair@KJ@0@0V?$CKeyPairCompareLess@KJ@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009B69A0, oracle length 62 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push ebx ; push ebp ; push esi ; push edi ; mov edi,edx ; mov ebx,ecx ; cmp ebx,edi ; je E ; lea esi,[ebx+0x8] ; cmp esi,edi ; je E ; mov ebp,[comp] ; L: (push comp ; build the 8-byte copy of *i in the argument area) ; mov edx,esi ; mov ecx,ebx ; call __linear_insert ; add esi,0x8 ; cmp esi,edi ; jne L ; E: pop edi ; pop esi ; pop ebp ; pop ebx ; ret 4
// STLport `__insertion_sort(first, last, comp)`: `if (first != last) for (i = first + 1; i != last;
// ++i) __linear_insert(first, i, T(*i), comp);` -- the value travels BY VALUE (copied into the
// argument area) with the 4-byte comparator functor. /Gr TU (`__fastcall`: first in ecx, last in
// edx, comp on the stack). The manifest label (`_Insertion_sort1`) is propagated. One of 9 bodies.
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_DECAL_HEAP
#define FABLE_RETAIL_STLP_INSERTION_SORT_BODY
#define FABLE_RETAIL_STLP_UNGUARDED_LINEAR_INSERT_BODY
#define FABLE_RETAIL_STLP_SORT_COPY_BACKWARD_AUX_INLINE
#define FABLE_RETAIL_CVECTORMAP_SORT
#include <new>
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
extern template void __fastcall std::__linear_insert<std::pair<unsigned long, long>*, std::pair<unsigned long, long>, CKeyPairCompareLess<unsigned long, long> >(std::pair<unsigned long, long>*, std::pair<unsigned long, long>*, std::pair<unsigned long, long>, CKeyPairCompareLess<unsigned long, long>);   // 0x009B5920
template void __fastcall std::__insertion_sort<std::pair<unsigned long, long>*, CKeyPairCompareLess<unsigned long, long> >(std::pair<unsigned long, long>*, std::pair<unsigned long, long>*, CKeyPairCompareLess<unsigned long, long>);
