// std::__make_heap(std::pair<unsigned __int64, CANavQuadTreeNode*>* ...) -- STLport heap helper over CVectorMap entries keyed by an unsigned __int64 (CKeyPairCompareLess)
// Leaf: ??$__make_heap@PAU?$pair@_KPAVCANavQuadTreeNode@@@std@@V?$CKeyPairCompareLess@_KPAVCANavQuadTreeNode@@@@U12@H@std@@YIXPAU?$pair@_KPAVCANavQuadTreeNode@@@0@0V?$CKeyPairCompareLess@_KPAVCANavQuadTreeNode@@@@0PAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A80080, 88 bytes, `ret 0Ch` (/Gr: first in ecx, last in edx; the empty
// Identity: STLport 4.6 _heap.c __make_heap for pair<unsigned __int64, CANavQuadTreeNode*> under CKeyPairCompareLess, the /Gr __fastcall instance
//   the CVectorMap sort chain binds (std::__introsort_loop 0x00A83BC0 emits it as a pick-any COMDAT; __partial_sort / sort_heap call it).
// Port (B_NAVSORT_1): the row-local model is gone; stlport/fable_containers.h + engine/CVectorMap.h with FABLE_RETAIL_STLP_HEAP + FABLE_RETAIL_STLP_MAKE_HEAP_BODY (the existing out-of-line __fastcall __make_heap body).
//   One explicit instantiation (pick-any); every COMDAT it shares with 0x00A83BC0 is comdat_cmp IDENTICAL.
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_MAKE_HEAP_BODY
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
class CANavQuadTreeNode;
template void FABLE_STLP_FASTCALL std::__make_heap(std::pair<unsigned __int64,CANavQuadTreeNode*>*,std::pair<unsigned __int64,CANavQuadTreeNode*>*,CKeyPairCompareLess<unsigned __int64,CANavQuadTreeNode*>,std::pair<unsigned __int64,CANavQuadTreeNode*>*,int*);
