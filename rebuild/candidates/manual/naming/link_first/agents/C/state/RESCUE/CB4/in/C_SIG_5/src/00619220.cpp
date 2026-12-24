// std::vector<CTCInventoryMap::CUIMiniMapMarker>::resize(unsigned int) -- resize with a default marker
// Leaf: ?resize@?$vector@VCUIMiniMapMarker@CTCInventoryMap@@V?$allocator@VCUIMiniMapMarker@CTCInventoryMap@@@std@@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00619220, 103 bytes, `ret 4`.
// Callees: resize(size_type, const T&) 0x00619050, CCharString(const char*, long) 0x0099EBF0, ~CCharString 0x0099EAE0.
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
class CPersistContext;
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#include "engine/CTCInventoryMap.h"

template void std::vector<CTCInventoryMap::CUIMiniMapMarker>::resize(std::vector<CTCInventoryMap::CUIMiniMapMarker>::size_type);
