// std::__uninitialized_copy for vector<NThingMap::CThingMapCell> -- copy-constructs [first, last) at result, one vector at a time
// Leaf: ??$__uninitialized_copy@PAV?$vector@VCThingMapCell@NThingMap@@V?$allocator@VCThingMapCell@NThingMap@@@std@@@std@@PAV12@@std@@YIPAV?$vector@VCThingMapCell@NThingMap@@V?$allocator@VCThingMapCell@NThingMap@@@std@@@0@PAV10@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0085E3E0, 46 bytes, __fastcall. Callee: the copy constructor 0x0085DE40.
// Identity: called by _M_insert_overflow 0x0085EAA0, which binds this name, and _M_fill_insert 0x0085EBB0.
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "stlport/fable_containers.h"
#include "engine/NThingMap_CThingMap.h"
template std::vector<NThingMap::CThingMapCell, std::allocator<NThingMap::CThingMapCell> >* __fastcall std::__uninitialized_copy(std::vector<NThingMap::CThingMapCell, std::allocator<NThingMap::CThingMapCell> >*, std::vector<NThingMap::CThingMapCell, std::allocator<NThingMap::CThingMapCell> >*, std::vector<NThingMap::CThingMapCell, std::allocator<NThingMap::CThingMapCell> >*, const std::__false_type&);
