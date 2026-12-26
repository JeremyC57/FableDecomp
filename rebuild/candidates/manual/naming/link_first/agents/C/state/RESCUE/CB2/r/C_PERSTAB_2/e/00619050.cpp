// std::vector<CTCInventoryMap::CUIMiniMapMarker>::resize(size_type, const T&) -- erases the tail, or inserts the missing elements at the end (28-byte elements)
// Leaf: ?resize@?$vector@VCUIMiniMapMarker@CTCInventoryMap@@V?$allocator@VCUIMiniMapMarker@CTCInventoryMap@@@std@@@std@@@@QAEXIABVCUIMiniMapMarker@CTCInventoryMap@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00619050, 105 bytes, `ret 8`.
// Identity: called by 0x00619220 and 0x006193B0 (slot 1 of the class table 0x01257164, RTTI) with a CUIMiniMapMarker; both PDBs have vector<CTCInventoryMap::CUIMiniMapMarker>::resize with two
//   arguments (by value there, as their library has it; STLport's form takes the value by reference: Fable.exe passes its address).
// Callees: vector::erase(iterator, iterator) 0x00616D50, vector::_M_fill_insert 0x00618860.
// Class (account C, 2026-12-26): the explicit instantiation of stlport/fable_containers.h on engine/CTCInventoryMap.h; both classes were local ones.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CTCInventoryMap.h"

template <> CTCInventoryMap::CUIMiniMapMarker* std::vector<CTCInventoryMap::CUIMiniMapMarker, std::allocator<CTCInventoryMap::CUIMiniMapMarker> >::erase(CTCInventoryMap::CUIMiniMapMarker* first, CTCInventoryMap::CUIMiniMapMarker* last);   // 0x00616D50, out of line
template <> void std::vector<CTCInventoryMap::CUIMiniMapMarker, std::allocator<CTCInventoryMap::CUIMiniMapMarker> >::_M_fill_insert(CTCInventoryMap::CUIMiniMapMarker* position, unsigned int count, const CTCInventoryMap::CUIMiniMapMarker& value);   // 0x00618860, out of line
template void std::vector<CTCInventoryMap::CUIMiniMapMarker>::resize(unsigned int size, const CTCInventoryMap::CUIMiniMapMarker& value);
