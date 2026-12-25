// std::vector<CTCInventoryMap::CUIMiniMapMarker>::resize(unsigned int, const CUIMiniMapMarker&) -- erase the tail, or insert the missing elements at the end (28-byte elements)
// Leaf: ?resize@?$vector@VCUIMiniMapMarker@CTCInventoryMap@@V?$allocator@VCUIMiniMapMarker@CTCInventoryMap@@@std@@@std@@QAEXIABVCUIMiniMapMarker@CTCInventoryMap@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00619050, 105 bytes.
// Callees: erase 0x00616D50, _M_fill_insert 0x00618860.
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
class CPersistContext;
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#include "engine/CTCInventoryMap.h"

template void std::vector<CTCInventoryMap::CUIMiniMapMarker>::resize(std::vector<CTCInventoryMap::CUIMiniMapMarker>::size_type, const CTCInventoryMap::CUIMiniMapMarker&);
