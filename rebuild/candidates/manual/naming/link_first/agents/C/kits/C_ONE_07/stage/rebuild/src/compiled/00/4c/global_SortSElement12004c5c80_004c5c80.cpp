// SGI sort<SElement12*, Compare>(12-byte elements) -- introsort loop @ 0x004C59B0 to depth 2*lg(n), then the final insertion sort @ 0x004C5720
// Leaf: ??$sort@PAVCMeshInfo@NGraphicAppearance@@VCSortPrimaryMeshesFirst@@@std@@YIXPAVCMeshInfo@NGraphicAppearance@@0VCSortPrimaryMeshesFirst@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004C5C80, oracle length 82 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push ebx ; push edi ; mov ebx,edx ; mov edi,ecx ; cmp edi,ebx ; je E ; (n = (last - first) / 12) ; xor ecx,ecx ; cmp eax,1 ; je K ; L: sar eax,1 ; inc ecx ; cmp eax,1 ; jne L ; K: push ebp ; mov ebp,[comp] ; push ebp ; lea eax,[ecx+ecx] ; push eax ; push 0 ; mov edx,ebx ; mov ecx,edi ; call __introsort_loop ; push ebx ; mov edx,esi ; mov ecx,edi ; call __final_insertion_sort ; pop ebx ; E: pop edi ; pop esi ; ret 4
// SGI-STL `sort(first, last, comp)`: for a non-empty range run `__introsort_loop(first, last,
// (T*)0, __lg(last - first) * 2, comp)` (`__lg` is the shift-count loop) and then
// `__final_insertion_sort` out of line @ 0x004C5720.
// The comparator is a 4-byte functor passed by value. /Gr TU (__fastcall: first in ecx, last
// in edx, comp on the stack). Labels (`make_heap`, `HeapSort`, `Introsort_TripletPartition`) are
// propagated; the body is SGI's `sort`. One of 15 bodies of this shape.
// The two callees with their own names.
#include "engine/NGraphicAppearance_CMeshInfo.h"
namespace std { template <class T0, class T1, class T2, class T3> void __fastcall __introsort_loop(NGraphicAppearance::CMeshInfo*, NGraphicAppearance::CMeshInfo*, NGraphicAppearance::CMeshInfo*, int, CSortPrimaryMeshesFirst); }
namespace std { template <class T0, class T1> void __fastcall __final_insertion_sort(NGraphicAppearance::CMeshInfo*, NGraphicAppearance::CMeshInfo*, CSortPrimaryMeshesFirst); }


template<class Size> inline Size Lg(Size n)
{
    Size k;
    for (k = 0; n != 1; n >>= 1)
        ++k;
    return k;
}

   // 0x004C59B0


   // 0x004C5720

namespace std { template <class T0, class T1> void __fastcall sort(NGraphicAppearance::CMeshInfo*, NGraphicAppearance::CMeshInfo*, CSortPrimaryMeshesFirst); }
template <> void __fastcall std::sort<NGraphicAppearance::CMeshInfo*, CSortPrimaryMeshesFirst>(NGraphicAppearance::CMeshInfo* first, NGraphicAppearance::CMeshInfo* last, CSortPrimaryMeshesFirst comp)
{
    if (first != last) {
        std::__introsort_loop<NGraphicAppearance::CMeshInfo*, NGraphicAppearance::CMeshInfo, int, CSortPrimaryMeshesFirst>(first, last, (NGraphicAppearance::CMeshInfo*)0, (int)(Lg(last - first) * 2), comp);
        std::__final_insertion_sort<NGraphicAppearance::CMeshInfo*, CSortPrimaryMeshesFirst>(first, last, comp);
    }
}