// Leaf: ??$__final_insertion_sort@PAVCMeshInfo@NGraphicAppearance@@VCSortPrimaryMeshesFirst@@@std@@YIXPAVCMeshInfo@NGraphicAppearance@@0VCSortPrimaryMeshesFirst@@@Z
// SGI __final_insertion_sort<SElement12*, Compare>(12-byte elements) -- insertion sort of the first 16, unguarded insertion sort of the rest
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004C5720, oracle length 80 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,edx ; sub edx,ecx ; (divide by 12) ; cmp eax,10h ; jle S ; push ebx ; mov ebx,[comp] ; push edi ; lea edi,[ecx+0xc0] ; push ebx ; mov edx,edi ; call __insertion_sort ; push ebx ; push 0 ; mov edx,esi ; mov ecx,edi ; call __unguarded_insertion_sort_aux ; pop edi ; pop ebx ; pop esi ; ret 4 ; S: mov edx,[comp] ; push edx ; mov edx,esi ; call __insertion_sort ; pop esi ; ret 4
// SGI-STL `__final_insertion_sort(first, last, comp)`: ranges longer than __stl_threshold (16)
// get `__insertion_sort(first, first + 16, comp)` @ 0x004C5100 followed by
// `__unguarded_insertion_sort_aux(first + 16, last, (T*)0, comp)` @ 0x004C2B90; shorter
// ones a single `__insertion_sort`. The comparator is a 4-byte functor passed by value. /Gr TU
// (__fastcall: first in ecx, last in edx, comp on the stack). The manifest label (`make_heap`)
// is propagated; the body is SGI's. One of 25 bodies of this shape.
#define FABLE_RETAIL_CMESHINFO_FINAL_INSERTION_SORT_BODY
#include "engine/NGraphicAppearance_CMeshInfo.h"
using NGraphicAppearance::CMeshInfo;
namespace std {
template void __fastcall __final_insertion_sort<CMeshInfo*, CSortPrimaryMeshesFirst>(CMeshInfo*, CMeshInfo*, CSortPrimaryMeshesFirst);
}
