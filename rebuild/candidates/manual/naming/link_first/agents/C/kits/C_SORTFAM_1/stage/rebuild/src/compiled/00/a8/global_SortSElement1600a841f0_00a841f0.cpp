// SGI sort<pair<unsigned __int64, CANavQuadTreeNode*>*, CKeyPairCompareLess<..>>(16-byte elements) -- introsort loop @ 0x00A83BC0 to depth 2*lg(n), then the final insertion sort (inlined: threshold 16)
// Leaf: ??$sort@PAU?$pair@_KPAVCANavQuadTreeNode@@@std@@V?$CKeyPairCompareLess@_KPAVCANavQuadTreeNode@@@@@std@@YIXPAU?$pair@_KPAVCANavQuadTreeNode@@@0@0V?$CKeyPairCompareLess@_KPAVCANavQuadTreeNode@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A841F0, oracle length 115 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push ebx ; push edi ; mov ebx,edx ; mov edi,ecx ; cmp edi,ebx ; je E ; (n = (last - first) / 16) ; xor ecx,ecx ; cmp eax,1 ; je K ; L: sar eax,1 ; inc ecx ; cmp eax,1 ; jne L ; K: push ebp ; mov ebp,[comp] ; push ebp ; lea eax,[ecx+ecx] ; push eax ; push 0 ; mov edx,ebx ; mov ecx,edi ; call __introsort_loop ; cmp esi,10h ; mov ecx,edi ; push ebp ; jle S ; lea esi,[edi+0x100] ; mov edx,esi ; call __insertion_sort ; push ebp ; push 0 ; mov edx,ebx ; mov ecx,esi ; call __unguarded_insertion_sort_aux ; ... ret 4 ; S: mov edx,ebx ; call __insertion_sort ; ... ret 4
// SGI-STL `sort(first, last, comp)`: for a non-empty range run `__introsort_loop(first, last,
// (T*)0, __lg(last - first) * 2, comp)` (`__lg` is the shift-count loop) and then
// `__final_insertion_sort`: inlined here -- ranges longer than __stl_threshold (16) get `__insertion_sort(first, first + 16, comp)` followed by `__unguarded_insertion_sort_aux(first + 16, last, (T*)0, comp)`, shorter ones a single `__insertion_sort`.
// The comparator is a 4-byte functor passed by value. /Gr TU (__fastcall: first in ecx, last
// in edx, comp on the stack). Labels (`make_heap`, `HeapSort`, `Introsort_TripletPartition`) are
// propagated; the body is SGI's `sort`. One of 22 bodies of this shape.
// Form (link names): explicit instantiation of the shared STLport 4.6 header body on the element and comparator of the PDB, as its twin 0x00A84160.
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
class CANavQuadTreeNode;

template void __fastcall std::sort<std::pair<unsigned __int64, CANavQuadTreeNode*>*, CKeyPairCompareLess<unsigned __int64, CANavQuadTreeNode*> >(
    std::pair<unsigned __int64, CANavQuadTreeNode*>*, std::pair<unsigned __int64, CANavQuadTreeNode*>*, CKeyPairCompareLess<unsigned __int64, CANavQuadTreeNode*>);
