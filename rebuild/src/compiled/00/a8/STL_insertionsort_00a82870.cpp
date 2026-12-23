// std::__insertion_sort(pair<unsigned __int64, CANavQuadTreeNode*>* first, pair<unsigned __int64, CANavQuadTreeNode*>* last, CKeyPairCompareLess comp) -- STLport insertion sort over 16-byte pair<unsigned __int64, CANavQuadTreeNode*> records: every element after the first goes through the out-of-line __linear_insert(first, i, *i, comp)
// Leaf: ??$__insertion_sort@PAU?$pair@_KPAVCANavQuadTreeNode@@@std@@V?$CKeyPairCompareLess@_KPAVCANavQuadTreeNode@@@@@std@@YIXPAU?$pair@_KPAVCANavQuadTreeNode@@@0@0V?$CKeyPairCompareLess@_KPAVCANavQuadTreeNode@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A82870, 68 bytes, `ret 4` (__fastcall: first in ecx, last in edx, the
// 4-byte comparator on the stack -- the SGI/STLport algorithm TUs are /Gr).
// Callee: 0x00A81CC0 std::__linear_insert(first, last, value, comp) (manifest "InsertionSort_Callback_MeshInfo" is
// propagated; only this body calls it). That callee orders on a 64-bit unsigned key (`cmp hi ; ja/jb ; cmp lo ; jae`)
// and assigns `*first = value` as four dwords, so the element is a 16-byte, 8-aligned pair<unsigned __int64, CANavQuadTreeNode*>.
// Label: catalogued as `_Insertion_sort1<NGraphicAppearance::CMeshInfo*, CSortPrimaryMeshesFirst>` (propagated); the
// code is STLport's `__insertion_sort`.
// Shape: STLport's pair has an explicit memberwise copy constructor, so the by-value `*i` is built in the argument area
// (`sub esp,10h ; mov eax,esp`) with three dword moves -- the 4 padding bytes after `second` are not copied.
// Form (link names): explicit instantiation of the shared STLport 4.6 header body on the element and comparator of its caller 0x00A841F0.
#define FABLE_RETAIL_STLP_INSERTION_SORT_BODY
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
class CANavQuadTreeNode;

template void __fastcall std::__insertion_sort<std::pair<unsigned __int64, CANavQuadTreeNode*>*, CKeyPairCompareLess<unsigned __int64, CANavQuadTreeNode*> >(
    std::pair<unsigned __int64, CANavQuadTreeNode*>*, std::pair<unsigned __int64, CANavQuadTreeNode*>*, CKeyPairCompareLess<unsigned __int64, CANavQuadTreeNode*>);
