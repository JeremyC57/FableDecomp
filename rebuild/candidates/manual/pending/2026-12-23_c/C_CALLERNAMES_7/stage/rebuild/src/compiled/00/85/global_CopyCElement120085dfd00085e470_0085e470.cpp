// std::__copy for vector<NThingMap::CThingMapCell> -- assigns [first, last) to the range that starts at result
// Leaf: ??$__copy@PAV?$vector@VCThingMapCell@NThingMap@@V?$allocator@VCThingMapCell@NThingMap@@@std@@@std@@PAV12@H@std@@YIPAV?$vector@VCThingMapCell@NThingMap@@V?$allocator@VCThingMapCell@NThingMap@@@std@@@0@PAV10@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0085E470, 66 bytes, __fastcall. Callee: operator= 0x0085DFD0.
// Identity: called by 0x0085EA40, which binds this name.
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#include "stlport/fable_containers.h"
#include "engine/NThingMap_CThingMap.h"
template std::vector<NThingMap::CThingMapCell, std::allocator<NThingMap::CThingMapCell> >* __fastcall std::__copy(std::vector<NThingMap::CThingMapCell, std::allocator<NThingMap::CThingMapCell> >*, std::vector<NThingMap::CThingMapCell, std::allocator<NThingMap::CThingMapCell> >*, std::vector<NThingMap::CThingMapCell, std::allocator<NThingMap::CThingMapCell> >*, const std::random_access_iterator_tag&, int*);
