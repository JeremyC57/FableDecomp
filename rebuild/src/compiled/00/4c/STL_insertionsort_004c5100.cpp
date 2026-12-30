// std::__insertion_sort(CMeshInfo* first, CMeshInfo* last, CSortPrimaryMeshesFirst comp) -- STLport insertion sort over NGraphicAppearance::CMeshInfo with __linear_insert inlined: a primary mesh info shifts the run up one slot (out-of-line __copy_backward) and goes first, a non-primary one goes through the out-of-line __unguarded_linear_insert
// Leaf: ??$__insertion_sort@PAVCMeshInfo@NGraphicAppearance@@VCSortPrimaryMeshesFirst@@@std@@YIXPAVCMeshInfo@NGraphicAppearance@@0VCSortPrimaryMeshesFirst@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004C5100, 135 bytes, `ret 4` (__fastcall: first in ecx, last in edx, the
// 4-byte comparator on the stack -- the SGI/STLport algorithm TUs are /Gr).
// Callees: 0x004C2070 __copy_backward(first, last, result, const random_access_iterator_tag&, ptrdiff_t*) (landed as
// global_CopyBackwardSElement12004c2070), 0x004C1EC0 __unguarded_linear_insert(last, value, comp) (`ret 10h`).
// Callers: the landed __final_insertion_sort 0x004C5720 (twice). Sibling: 0x004C5190 (CSortPrimaryMeshesLast, landed; this
// row is its recipe with the comparator's sense flipped -- retry pass agent901).
// Element (Ego_r.pdb): NGraphicAppearance::CMeshInfo { long Index; float SizeX; uchar PrimaryMesh:1; } -- 12-byte POD.
// Comparator: CSortPrimaryMeshesFirst tests only the left operand's bit (`test bl,1`), i.e. `a.PrimaryMesh`; the
// out-of-line unguarded insert tests the same single bit.
// Label: catalogued as `_Insertion_sort1<CMeshInfo*, CSortPrimaryMeshesFirst>` (Dinkumware name); the code is STLport's
// `__insertion_sort` with `__linear_insert(first, i, *i, comp)` inlined.
// Shape: the by-value `*i` is a POD block copy held in edi/ebp/ebx (`mov eax,esi` first); `*first = val` is three dword
// stores; copy_backward's empty iterator tag is a const-reference temporary that VC7.1 homes over the LIVE comparator
// slot (`lea eax,[esp+20h]`) -- only when the real __copy_backward body is defined out of line in the TU (GOTCHAS
// "empty tag over a LIVE argument slot"; an extern declaration gives the tag its own frame dword).
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE   // called out of line, 0x004C2070
#define FABLE_RETAIL_CMESHINFO_INSERTION_SORT_BODY
#include "engine/NGraphicAppearance_CMeshInfo.h"
using NGraphicAppearance::CMeshInfo;
namespace std {
template void __fastcall __insertion_sort<CMeshInfo*, CSortPrimaryMeshesFirst>(CMeshInfo*, CMeshInfo*, CSortPrimaryMeshesFirst);
}
