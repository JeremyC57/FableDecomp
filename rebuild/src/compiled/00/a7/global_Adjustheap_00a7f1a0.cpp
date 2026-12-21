// std::__adjust_heap(std::pair<unsigned __int64, CANavQuadTreeNode*>* ...) -- STLport heap helper over CVectorMap entries keyed by an unsigned __int64 (CKeyPairCompareLess)
// Leaf: ??$__adjust_heap@PAU?$pair@_KPAVCANavQuadTreeNode@@@std@@HU12@V?$CKeyPairCompareLess@_KPAVCANavQuadTreeNode@@@@@std@@YIXPAU?$pair@_KPAVCANavQuadTreeNode@@@0@HHU10@V?$CKeyPairCompareLess@_KPAVCANavQuadTreeNode@@@@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00a7f1a0, 172 bytes.
// Identity: STLport 4.6 _heap.c __adjust_heap for pair<unsigned __int64, CANavQuadTreeNode*> under CKeyPairCompareLess, the /Gr __fastcall instance
//   the CVectorMap sort chain binds (std::__introsort_loop 0x00A83BC0 emits it as a pick-any COMDAT; __partial_sort / sort_heap call it).
// Port (B_NAVSORT_1): the row-local model is gone; stlport/fable_containers.h + engine/CVectorMap.h with FABLE_RETAIL_STLP_DECAL_HEAP (the existing out-of-line __adjust_heap / __push_heap bodies) under the row's own // Flags: /Gr (unchanged from HEAD).
//   One explicit instantiation (pick-any); every COMDAT it shares with 0x00A83BC0 is comdat_cmp IDENTICAL.
#define FABLE_RETAIL_STLP_DECAL_HEAP
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
class CANavQuadTreeNode;
template void std::__adjust_heap(std::pair<unsigned __int64,CANavQuadTreeNode*>*,int,int,std::pair<unsigned __int64,CANavQuadTreeNode*>,CKeyPairCompareLess<unsigned __int64,CANavQuadTreeNode*>);
