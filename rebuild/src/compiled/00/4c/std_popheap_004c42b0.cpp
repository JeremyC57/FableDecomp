// std::pop_heap(CMeshInfo* first, CMeshInfo* last, CSortPrimaryMeshesFirst comp) -- STLport pop_heap over a thing's mesh infos: forwards to __pop_heap_aux with the value-type tag
// Flags: /Gr
// Leaf: ??$pop_heap@PAVCMeshInfo@NGraphicAppearance@@VCSortPrimaryMeshesFirst@@@std@@YIXPAVCMeshInfo@NGraphicAppearance@@0VCSortPrimaryMeshesFirst@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C42B0, 15 bytes, `ret 4` (/Gr: first in ecx, last in edx, the empty comparator
//   on the stack). An out-of-line COMDAT with no direct caller.
// Identity: the callee 0x004C3BF0 is __pop_heap_aux<NGraphicAppearance::CMeshInfo*, CMeshInfo, CSortPrimaryMeshesFirst>; this row is
//   the pop_heap that pushes `comp` then the null value-type tag (`push eax ; push 0`), as the landed sort_heap 0x00AD4960.
#include "engine/NGraphicAppearance_CMeshInfo.h"
using NGraphicAppearance::CMeshInfo;
namespace std {
template <class RandomAccessIter, class T, class Compare>
void __fastcall __pop_heap_aux(RandomAccessIter first, RandomAccessIter last, T*, Compare comp);    // 0x004C3BF0
template <class RandomAccessIter, class Compare>
void __fastcall pop_heap(RandomAccessIter first, RandomAccessIter last, Compare comp)
{
    __pop_heap_aux(first, last, (CMeshInfo*)0, comp);
}
template void __fastcall pop_heap(CMeshInfo*, CMeshInfo*, CSortPrimaryMeshesFirst);
}
