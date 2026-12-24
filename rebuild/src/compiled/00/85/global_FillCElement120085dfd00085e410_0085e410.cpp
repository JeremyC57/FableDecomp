// std::fill for vector<NThingMap::CThingMapCell> -- assigns value to every vector of [first, last)
// Leaf: ??$fill@PAV?$vector@VCThingMapCell@NThingMap@@V?$allocator@VCThingMapCell@NThingMap@@@std@@@std@@V12@@std@@YIXPAV?$vector@VCThingMapCell@NThingMap@@V?$allocator@VCThingMapCell@NThingMap@@@std@@@0@0ABV10@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0085E410, 37 bytes, __fastcall. Callee: operator= 0x0085DFD0.
// Identity: called by _M_fill_insert 0x0085EBB0.
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#include "stlport/fable_containers.h"
#include "engine/NThingMap_CThingMap.h"
template void __fastcall std::fill(std::vector<NThingMap::CThingMapCell, std::allocator<NThingMap::CThingMapCell> >*, std::vector<NThingMap::CThingMapCell, std::allocator<NThingMap::CThingMapCell> >*, const std::vector<NThingMap::CThingMapCell, std::allocator<NThingMap::CThingMapCell> >&);
