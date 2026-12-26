// std::vector<CTCInventoryMap::CUIMiniMapMarker>::resize(size_type) -- the one-argument form: new markers default-constructed
// Leaf: ?resize@?$vector@VCUIMiniMapMarker@CTCInventoryMap@@V?$allocator@VCUIMiniMapMarker@CTCInventoryMap@@@std@@@std@@@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00619220, 103 bytes, `ret 4`.
// Identity: STLport's `resize(n) { resize(n, T()); }`: `this` is the vector, the two-argument form 0x00619050 takes the count and the default marker by address. Its caller 0x006194A0 reads
//   the vector MiniMapMarkers of CTCInventoryMap; both PDBs have vector<CTCInventoryMap::CUIMiniMapMarker>::resize(unsigned int).
// Callees: vector::resize(size_type, const T&) 0x00619050, CCharString::CCharString(const char*, long) 0x0099EBF0 on "" 0x0122D70E, ~CCharString 0x0099EAE0.
// Class (account C, 2026-12-26): the explicit instantiation of stlport/fable_containers.h on engine/CTCInventoryMap.h; the element was a local record without a name.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CTCInventoryMap.h"

template <> void std::vector<CTCInventoryMap::CUIMiniMapMarker, std::allocator<CTCInventoryMap::CUIMiniMapMarker> >::resize(unsigned int size, const CTCInventoryMap::CUIMiniMapMarker& value);   // 0x00619050, out of line
template void std::vector<CTCInventoryMap::CUIMiniMapMarker>::resize(unsigned int size);
