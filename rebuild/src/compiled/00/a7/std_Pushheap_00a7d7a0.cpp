// std::__push_heap(std::pair<unsigned __int64, CANavQuadTreeNode*>* first, int hole, int top, value, CKeyPairCompareLess) -- STLport heap sift-up over CVectorMap entries keyed by an unsigned __int64
// Leaf: ??$__push_heap@PAU?$pair@_KPAVCANavQuadTreeNode@@@std@@HU12@V?$CKeyPairCompareLess@_KPAVCANavQuadTreeNode@@@@@std@@YIXPAU?$pair@_KPAVCANavQuadTreeNode@@@0@HHU10@V?$CKeyPairCompareLess@_KPAVCANavQuadTreeNode@@@@@Z
// Flags: /Gr
// Retail: Fable.exe @ 0x00A7D7A0, 129 bytes (/O2). Called from _Adjust_heap @ 0x00A7F1A0 (byte twin of 0x00A7D6F0, a second u64-keyed map of the TU).
// Identity: STLport 4.6 _heap.c __push_heap for pair<unsigned __int64, CANavQuadTreeNode*> under CKeyPairCompareLess, the /Gr __fastcall instance
//   __adjust_heap tail-calls (std::__introsort_loop 0x00A83BC0 emits it as a pick-any COMDAT).
// Port (B_NAVSORT_1): the row-local N00a7d7a0 model is gone; stlport/fable_containers.h + engine/CVectorMap.h with FABLE_RETAIL_STLP_DECAL_HEAP
//   (the existing out-of-line __push_heap body). One explicit instantiation (pick-any); every COMDAT it shares with 0x00A83BC0 is comdat_cmp IDENTICAL.
#define FABLE_RETAIL_STLP_DECAL_HEAP
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
class CANavQuadTreeNode;
template void std::__push_heap(std::pair<unsigned __int64,CANavQuadTreeNode*>*,int,int,std::pair<unsigned __int64,CANavQuadTreeNode*>,CKeyPairCompareLess<unsigned __int64,CANavQuadTreeNode*>);
