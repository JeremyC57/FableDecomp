// std::__unguarded_partition(std::pair<unsigned __int64, CANavQuadTreeNode*>* first, std::pair<unsigned __int64, CANavQuadTreeNode*>* last, std::pair<unsigned __int64, CANavQuadTreeNode*> pivot, CKeyPairCompareLess<unsigned __int64, CANavQuadTreeNode*> comp) -- quicksort partition step over the 16-byte (unsigned __int64 unique ID, CANavQuadTreeNode*) entries: swap entries across the pivot key until the scans meet, return the cut
// Leaf: ??$__unguarded_partition@PAU?$pair@_KPAVCANavQuadTreeNode@@@std@@U12@V?$CKeyPairCompareLess@_KPAVCANavQuadTreeNode@@@@@std@@YIPAU?$pair@_KPAVCANavQuadTreeNode@@@0@PAU10@0U10@V?$CKeyPairCompareLess@_KPAVCANavQuadTreeNode@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A7FCB0, 131 bytes, `ret 14h` (/Gr: first in ecx, last in edx; the 16-byte pivot
//   and the empty comparator's slot on the stack; the cut in eax).
// Identity: STLport 4.6 _algo.c __unguarded_partition for pair<unsigned __int64, CANavQuadTreeNode*> under CKeyPairCompareLess (CVectorMap's sort), the /Gr
//   __fastcall instance its caller std::__introsort_loop 0x00A83BC0 binds and emits as a pick-any COMDAT. The HEAD row spelt pair as a
//   class (V); STLport's pair is a struct (U), as the caller binds it.
// Port (B_NAVSORT_1): the row-local std / pair / comparator model is gone; stlport/fable_containers.h + engine/CVectorMap.h with
//   FABLE_RETAIL_STLP_SORT_INTERNALS (the existing opt-in that carries the out-of-line __fastcall body). One explicit instantiation (pick-any); every COMDAT it shares with 0x00A83BC0 is comdat_cmp IDENTICAL.
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
class CANavQuadTreeNode;
template std::pair<unsigned __int64,CANavQuadTreeNode*>* FABLE_STLP_FASTCALL std::__unguarded_partition(std::pair<unsigned __int64,CANavQuadTreeNode*>*,std::pair<unsigned __int64,CANavQuadTreeNode*>*,std::pair<unsigned __int64,CANavQuadTreeNode*>,CKeyPairCompareLess<unsigned __int64,CANavQuadTreeNode*>);
