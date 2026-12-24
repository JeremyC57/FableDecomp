// std::vector<NThingMap::CThingMapCell>::vector(const vector& x) -- allocates size() elements and copies them (4-byte elements)
// Leaf: ??0?$vector@VCThingMapCell@NThingMap@@V?$allocator@VCThingMapCell@NThingMap@@@std@@@std@@QAE@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0085DE40, 112 bytes, thiscall, `ret 4` (&x), returns this. Callee: malloc 0x00BFEA0E.
// Identity: its caller 0x0085EAA0 is _M_insert_overflow of vector<vector<NThingMap::CThingMapCell> >, which copies this vector.
#include "stlport/fable_containers.h"
#include "engine/NThingMap_CThingMap.h"
template std::vector<NThingMap::CThingMapCell>::vector(const std::vector<NThingMap::CThingMapCell>&);
