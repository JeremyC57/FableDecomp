// 006b9f10 SGI::AdjustHeap_count12_006b9f10
// Flags: /O2 /Oy /Gr
// Leaf: ??$__adjust_heap@PAU?$pair@KV?$CCountedPointer@VCFaction@@@@@std@@HU12@V?$CKeyPairCompareLess@KV?$CCountedPointer@VCFaction@@@@@@@std@@YIXPAU?$pair@KV?$CCountedPointer@VCFaction@@@@@0@HHU10@V?$CKeyPairCompareLess@KV?$CCountedPointer@VCFaction@@@@@@@Z
// Layout: retail counted block has count +0, destroy callback +4 and object +8.
// (HEAD stand-in, retired below.)
// PLAN5 round 22 (agent B, kit P4B_R22B): the FableHeap_<addr> local pair / CCountedPointer / comparator models are retired. The
//   row is the STLport 4.6 _heap.c __adjust_heap by explicit instantiation (FABLE_RETAIL_STLP_DECAL_HEAP body; /Gr makes it __fastcall)
//   on the shared stlport std::pair, engine/CCountedPointer.h and engine/CVectorMap.h CKeyPairCompareLess. Its own spelling is the
//   ??$__adjust_heap one the TU's __pop_heap row binds; leaf COMDAT equal to HEAD under the __push_heap and pair operator= pairs; the
//   emitted pair operator= copy is comdat-identical to the landed operator= row of the same element type.
#define FABLE_RETAIL_STLP_DECAL_HEAP
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CVectorMap.h"
class CFaction;
template void std::__adjust_heap(std::pair<unsigned long,CCountedPointer<CFaction> >*,int,int,std::pair<unsigned long,CCountedPointer<CFaction> >,CKeyPairCompareLess<unsigned long,CCountedPointer<CFaction> >);
