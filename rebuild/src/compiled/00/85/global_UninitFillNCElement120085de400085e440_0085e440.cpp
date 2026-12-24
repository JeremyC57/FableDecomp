// std::uninitialized_fill_n for vector<NThingMap::CThingMapCell> -- copy-constructs n copies of x from first and returns the end
// Leaf: ??$uninitialized_fill_n@PAV?$vector@VCThingMapCell@NThingMap@@V?$allocator@VCThingMapCell@NThingMap@@@std@@@std@@IV12@@std@@YIPAV?$vector@VCThingMapCell@NThingMap@@V?$allocator@VCThingMapCell@NThingMap@@@std@@@0@PAV10@IABV10@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0085E440, 42 bytes, __fastcall. Callee: the copy constructor 0x0085DE40.
// Identity: called by _M_fill_insert 0x0085EBB0.
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#include "stlport/fable_containers.h"
#include "engine/NThingMap_CThingMap.h"
template std::vector<NThingMap::CThingMapCell, std::allocator<NThingMap::CThingMapCell> >* __fastcall std::uninitialized_fill_n(std::vector<NThingMap::CThingMapCell, std::allocator<NThingMap::CThingMapCell> >*, unsigned int, const std::vector<NThingMap::CThingMapCell, std::allocator<NThingMap::CThingMapCell> >&);
