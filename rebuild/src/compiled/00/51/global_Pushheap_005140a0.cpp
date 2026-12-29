// std::__push_heap over the houses with CIsHouseLargerThan -- moves the hole up past every parent for which the comparator says yes and drops the pointer there
// Leaf: ??$__push_heap@PAPAVCThingBuilding@@HPAV1@VCIsHouseLargerThan@@@std@@YIXPAPAVCThingBuilding@@HHPAV1@VCIsHouseLargerThan@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005140A0, 97 bytes, `ret 0Ch`. Callee: CIsHouseLargerThan::operator() 0x00512410.
// Name: the STLport 4.6 function of this body on CThingBuilding pointers and engine/CIsHouseLargerThan.h; the landed caller 0x00515570 spells it so.

#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_ASTAR_PUSHHEAP_PASS23
#define FABLE_RETAIL_STLP_ASTAR_REAL_PUSH_HEAP_PASS23
#include "stlport/fable_containers.h"
#include "engine/CIsHouseLargerThan.h"
template void __fastcall std::__push_heap(CThingBuilding**, int, int, CThingBuilding*, CIsHouseLargerThan);
