// SGI __final_insertion_sort<SElement20*, Compare>(20-byte elements) -- insertion sort of the first 16, unguarded insertion sort of the rest
// Leaf: ??$__final_insertion_sort@PAU?$pair@KVCAnimationEntry@@@std@@V?$CKeyPairCompareLess@KVCAnimationEntry@@@@@std@@YIXPAU?$pair@KVCAnimationEntry@@@0@0V?$CKeyPairCompareLess@KVCAnimationEntry@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005E34B0, oracle length 81 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,edx ; sub edx,ecx ; (divide by 20) ; cmp eax,10h ; jle S ; push ebx ; mov ebx,[comp] ; push edi ; lea edi,[ecx+0x140] ; push ebx ; mov edx,edi ; call __insertion_sort ; push ebx ; push 0 ; mov edx,esi ; mov ecx,edi ; call __unguarded_insertion_sort_aux ; pop edi ; pop ebx ; pop esi ; ret 4 ; S: mov edx,[comp] ; push edx ; mov edx,esi ; call __insertion_sort ; pop esi ; ret 4
// SGI-STL `__final_insertion_sort(first, last, comp)`: ranges longer than __stl_threshold (16)
// get `__insertion_sort(first, first + 16, comp)` @ 0x005E2E50 followed by
// `__unguarded_insertion_sort_aux(first + 16, last, (T*)0, comp)` @ 0x005E1AC0; shorter
// ones a single `__insertion_sort`. The comparator is a 4-byte functor passed by value. /Gr TU
// (__fastcall: first in ecx, last in edx, comp on the stack). The manifest label (`make_heap`)
// is propagated; the body is SGI's. One of 25 bodies of this shape.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#define FABLE_RETAIL_STLP_SORT_FINAL_INSERTION_OUTOFLINE
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"
typedef std::pair<unsigned long, CAnimationEntry> CEntryPair;
typedef CKeyPairCompareLess<unsigned long, CAnimationEntry> CEntryLess;

namespace std {
template <class _RandomAccessIter, class _Compare>
void __fastcall __final_insertion_sort(_RandomAccessIter first, _RandomAccessIter last, _Compare comp)
{
    if (last - first > __stl_threshold) {
        __insertion_sort(first, first + __stl_threshold, comp);
        __unguarded_insertion_sort(first + __stl_threshold, last, comp);
    }
    else
        __insertion_sort(first, last, comp);
}
template void __fastcall __final_insertion_sort<CEntryPair*, CEntryLess>(CEntryPair*, CEntryPair*, CEntryLess);
}
