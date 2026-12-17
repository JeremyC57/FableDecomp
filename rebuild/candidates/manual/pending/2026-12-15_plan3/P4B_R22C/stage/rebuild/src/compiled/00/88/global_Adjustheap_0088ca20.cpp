// _global::_Adjust_heap(SKeyedPair*, long, long, SKeyedPair, SKeyGreater) -- Dinkumware heap sift-down for 8-byte (long key, dword value) pairs ordered by a GREATER-key comparator, then _Push_heap @ 0x0088C7C0
// Flags: /Gr
// Leaf: ??$__adjust_heap@PAU?$pair@JPAVCAIStateGroupBase@@@std@@HU12@V?$CKeyPairCompareGreater@JPAVCAIStateGroupBase@@@@@std@@YIXPAU?$pair@JPAVCAIStateGroupBase@@@0@HHU10@V?$CKeyPairCompareGreater@JPAVCAIStateGroupBase@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0088ca20, 106 bytes.
// Callee: 0x0088C7C0 _Push_heap (same instantiation; its loop also tests `jle`, i.e. moves the parent
// down while parent.key > value.key).  Callers 0x0088CB2E.. are the make_heap/pop_heap/sort_heap of
// the same instantiation.  first arrives in ecx, hole in edx (link-time __fastcall); bottom, the pair
// by value (8 bytes, built in its argument slot by the user copy constructor: `sub esp,8 ; mov eax,esp`)
// and the empty comparator (4-byte slot) follow on the stack (`ret 10h`).
// Shape: VC7.1 <algorithm> `_Adjust_heap`: idx = 2*idx+2 (`lea eax,[eax+eax+2]`), step to the left
// child when pred(right, left), take the lone child at the bottom, push the saved value back up.
// The compare is a SIGNED dword `cmp ; jle` that decrements when right.key > left.key: the key is a
// long and the comparator is "greater" (a min-heap), not CKeyPairCompareLess<float,...> as the
// propagated label pair<float,EConversationAttitude> claims.
// PLAN5 round 22 (agent B, kit P4B_R22C): the local SPair / SLess / FableHeap pair and comparator models are retired. The
//   row is the STLport 4.6 _heap.c __adjust_heap by explicit instantiation (FABLE_RETAIL_STLP_DECAL_HEAP body; /Gr makes it __fastcall)
//   on the shared stlport std::pair and the engine comparator header (CVectorMap.h / CKeyPairCompareGreater.h). Its own spelling is the
//   ??$__adjust_heap one its partial_sort and sort_heap callers bind; leaf COMDAT equal to HEAD under the __push_heap pair; the __push_heap
//   is emitted out of line as in retail (callee address in the header comment).
#define FABLE_RETAIL_STLP_DECAL_HEAP
#define FABLE_RETAIL_CAIBRAIN_INITGROUPS_PASS26
#include "stlport/fable_containers.h"
#include "engine/CKeyPairCompareGreater.h"
class CAIStateGroupBase;
template void std::__adjust_heap(std::pair<long,CAIStateGroupBase* >*,int,int,std::pair<long,CAIStateGroupBase* >,CKeyPairCompareGreater<long,CAIStateGroupBase* >);
