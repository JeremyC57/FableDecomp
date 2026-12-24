// std::vector<std::vector<NThingMap::CThingMapCell> >::_M_fill_insert(iterator position, size_type n, const vector& x) -- STLport: inserts n copies of x before position
// Leaf: ?_M_fill_insert@?$vector@V?$vector@VCThingMapCell@NThingMap@@V?$allocator@VCThingMapCell@NThingMap@@@std@@@std@@V?$allocator@V?$vector@VCThingMapCell@NThingMap@@V?$allocator@VCThingMapCell@NThingMap@@@std@@@std@@@2@@std@@QAEXPAV?$vector@VCThingMapCell@NThingMap@@V?$allocator@VCThingMapCell@NThingMap@@@std@@@2@IABV32@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0085EBB0, thiscall, `ret 0Ch`.
// Callees: the copy constructor 0x0085DE40, _M_insert_overflow 0x0085EAA0, __uninitialized_copy 0x0085E3E0, uninitialized_fill_n 0x0085E440, __copy_backward 0x0085E4C0,
//   fill 0x0085E410 and free. The helpers must be visible here; their copies are pick-any and equal their homes.
// Identity: resize 0x0085ED20 binds this name.
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#include "stlport/fable_containers.h"
#include "engine/NThingMap_CThingMap.h"
template void std::vector<std::vector<NThingMap::CThingMapCell, std::allocator<NThingMap::CThingMapCell> > >::_M_fill_insert(std::vector<NThingMap::CThingMapCell, std::allocator<NThingMap::CThingMapCell> >*, unsigned int, const std::vector<NThingMap::CThingMapCell, std::allocator<NThingMap::CThingMapCell> >&);
