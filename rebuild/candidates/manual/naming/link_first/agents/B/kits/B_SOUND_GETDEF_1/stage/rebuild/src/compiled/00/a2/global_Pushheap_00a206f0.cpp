// std::__push_heap(CNavigatorAStar::CAStarState**, int, int, CNavigatorAStar::CAStarState*, CAStarStateTotalGreaterThan) -- heap sift-up of the A* open list (min TotalCost at the top)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A206F0, 89 bytes, `ret 0xc`.  No callees.
// Label correction: the catalog "_Push_heap<float*,int,float,std::less<float>>" is propagated; the
// landed callers _Adjust_heap @ 0x00A20750 and CPriorityQueue<CAStarState*>::UpdateElement
// @ 0x00A21C30 name this instantiation (CNavigatorAStar's open list).
// CAStarState (PDB, 20 bytes): ParentState +0, Node +4, CostToThisState +8, TotalCost +0xc,
// OnOpenList +0x10, OnClosedList +0x11.  Comparator `a->TotalCost > b->TotalCost`
// (`fld [parent+0xc] ; fcomp [value+0xc] ; test ah,41h ; jne`).
// Link-time __fastcall (/Gr algorithm TU): first in ecx, hole in edx, then top, the state pointer
// and the empty comparator (4 + 4 + 4 = 0xc).
// Shape: SGI/STLport `__push_heap`; the drop is tail-duplicated into both exits.
// Leaf: ??$__push_heap@PAPAVCAStarState@CNavigatorAStar@@HPAV12@VCAStarStateTotalGreaterThan@@@std@@YIXPAPAVCAStarState@CNavigatorAStar@@HHPAV12@VCAStarStateTotalGreaterThan@@@Z
#define FABLE_RETAIL_STLP_ASTAR_REAL_PUSH_HEAP_PASS23
#define FABLE_RETAIL_STLP_LIST_CREATE_NODE_NOINLINE   // only for its FABLE_STLP_FASTCALL
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_NAV_NODETYPE_ORIGINAL_POLYMORPHISM_PASS23
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REMOVE_IF_OUTOFLINE
#define FABLE_RETAIL_STLP_DECAL_HEAP
#define FABLE_RETAIL_CNAVIGATORBASE
#define FABLE_RETAIL_CNAVIGATORBASE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE
#define FABLE_RETAIL_CANAVQUADTREENODE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CNAVIGATORMANAGER
#define FABLE_RETAIL_CNAVIGATORMANAGER_QUEUE_PASS23
#define FABLE_RETAIL_CPRIORITYQUEUE_API_PASS23
#define FABLE_RETAIL_CNAVIGATORASTAR_SEARCH_PASS23
#include "engine/CNavigatorAStar.h"
template void std::__push_heap(CNavigatorAStar::CAStarState**,int,int,CNavigatorAStar::CAStarState*,CAStarStateTotalGreaterThan);
