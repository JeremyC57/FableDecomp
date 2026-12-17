// _global::_Adjust_heap(CAStarState**, long, long, CAStarState*, CAStarStateTotalGreaterThan) -- sift a hole down the A* open-list heap (min TotalCost at the top), then _Push_heap @ 0x00A206F0
// Flags: /Gr
// Leaf: ??$__adjust_heap@PAPAVCAStarState@CNavigatorAStar@@HPAV12@VCAStarStateTotalGreaterThan@@@std@@YIXPAPAVCAStarState@CNavigatorAStar@@HHPAV12@VCAStarStateTotalGreaterThan@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A20750, 90 bytes.
// Callee: 0x00A206F0 _Push_heap (same instantiation).  Link-time __fastcall: first in ecx, hole in
// edx, then bottom, the state pointer and the empty comparator (4-byte slot); `ret 0xc`.
// CNavigatorAStar keeps its open list in CPriorityQueue<CAStarState*> (a vector heap, PDB);
// CAStarState (PDB, 20 bytes): ParentState +0, Node +4, CostToThisState +8, TotalCost +0xc,
// OnOpenList +0x10, OnClosedList +0x11.  The comparator is `a->TotalCost > b->TotalCost`
// (`fld [a+0xc] ; fcomp [b+0xc] ; test ah,0x41 ; jne`), giving a min-heap on total cost.
// Shape: VC7.1 <algorithm> `_Adjust_heap`; the bottom case reuses idx (`first[idx - 1]`).
// PLAN5 round 23 (agent B, kit P4B_R23A): the local stand-in models above are retired. The row is the STLport 4.6 _heap.c
//   __adjust_heap by explicit instantiation (FABLE_RETAIL_STLP_DECAL_HEAP body; /Gr makes it __fastcall) on
//   CNavigatorAStar::CAStarState* and CAStarStateTotalGreaterThan of engine/CNavigatorAStar.h (its SEARCH_PASS23 opt-in set, as the landed CNavigatorAStar rows use it).
//   Its own spelling is the ??$__adjust_heap one its STLport callers bind; leaf COMDAT equal to HEAD under the __push_heap
//   pair; the __push_heap is emitted out of line as in retail (callee address in the header comment).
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
template void std::__adjust_heap(CNavigatorAStar::CAStarState**,int,int,CNavigatorAStar::CAStarState*,CAStarStateTotalGreaterThan);
