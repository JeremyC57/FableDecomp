// std::__partial_sort(std::pair<unsigned __int64, CANavQuadTreeNode*>* first, std::pair<unsigned __int64, CANavQuadTreeNode*>* middle, std::pair<unsigned __int64, CANavQuadTreeNode*>* last, std::pair<unsigned __int64, CANavQuadTreeNode*>*, CKeyPairCompareLess<unsigned __int64, CANavQuadTreeNode*> comp) -- STLport partial sort of the 16-byte (unsigned __int64 node ID, switchable node pointer) entries: heap [first, middle), pop every later entry with a smaller 64-bit key into it, then sort the heap
// Leaf: ??$__partial_sort@PAU?$pair@_KPAVCANavQuadTreeNode@@@std@@U12@V?$CKeyPairCompareLess@_KPAVCANavQuadTreeNode@@@@@std@@YIXPAU?$pair@_KPAVCANavQuadTreeNode@@@0@000V?$CKeyPairCompareLess@_KPAVCANavQuadTreeNode@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A829E0, 160 bytes, `ret 0Ch` (/Gr: first in ecx, middle in
//   edx; last, the null value-type pointer and the empty comparator's slot on the stack).
// Identity: STLport 4.6 _algo.c __partial_sort for pair<unsigned __int64, CANavQuadTreeNode*> under CKeyPairCompareLess (CVectorMap's sort), the /Gr
//   __fastcall instance its caller std::__introsort_loop 0x00A83BC0 binds and emits as a pick-any COMDAT. The HEAD row spelt pair as a
//   class (V); STLport's pair is a struct (U), as the caller binds it.
// Port (B_NAVSORT_1): the row-local std / pair / comparator model is gone; stlport/fable_containers.h + engine/CVectorMap.h with
//   FABLE_RETAIL_STLP_PARTIAL_SORT_BODY + _INLINE_MAKE_HEAP + FABLE_RETAIL_STLP_HEAP (the existing opt-ins: make_heap the inline front end over the out-of-line __make_heap, __pop_heap visible and expanded over the out-of-line __adjust_heap, sort_heap out of line). One explicit instantiation (pick-any); every COMDAT it shares with 0x00A83BC0 is comdat_cmp IDENTICAL.
#define FABLE_RETAIL_STLP_PARTIAL_SORT_BODY
#define FABLE_RETAIL_STLP_PARTIAL_SORT_INLINE_MAKE_HEAP
#define FABLE_RETAIL_STLP_HEAP
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
class CANavQuadTreeNode;
template void FABLE_STLP_FASTCALL std::__partial_sort(std::pair<unsigned __int64,CANavQuadTreeNode*>*,std::pair<unsigned __int64,CANavQuadTreeNode*>*,std::pair<unsigned __int64,CANavQuadTreeNode*>*,std::pair<unsigned __int64,CANavQuadTreeNode*>*,CKeyPairCompareLess<unsigned __int64,CANavQuadTreeNode*>);
