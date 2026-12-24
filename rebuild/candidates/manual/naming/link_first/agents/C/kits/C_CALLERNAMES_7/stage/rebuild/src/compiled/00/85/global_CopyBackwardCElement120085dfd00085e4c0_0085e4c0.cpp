// std::__copy_backward for vector<NThingMap::CThingMapCell> -- assigns [first, last) to the range that ends at result, last element first
// Leaf: ??$__copy_backward@PAV?$vector@VCThingMapCell@NThingMap@@V?$allocator@VCThingMapCell@NThingMap@@@std@@@std@@PAV12@H@std@@YIPAV?$vector@VCThingMapCell@NThingMap@@V?$allocator@VCThingMapCell@NThingMap@@@std@@@0@PAV10@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0085E4C0, 66 bytes, __fastcall. Callee: operator= 0x0085DFD0.
// Identity: called by _M_fill_insert 0x0085EBB0.
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#include "stlport/fable_containers.h"
#include "engine/NThingMap_CThingMap.h"
template std::vector<NThingMap::CThingMapCell, std::allocator<NThingMap::CThingMapCell> >* __fastcall std::__copy_backward(std::vector<NThingMap::CThingMapCell, std::allocator<NThingMap::CThingMapCell> >*, std::vector<NThingMap::CThingMapCell, std::allocator<NThingMap::CThingMapCell> >*, std::vector<NThingMap::CThingMapCell, std::allocator<NThingMap::CThingMapCell> >*, const std::random_access_iterator_tag&, int*);
