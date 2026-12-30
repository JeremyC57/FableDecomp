// std::vector<CTCInventoryMap::CUIMiniMapMarker>::push_back(const CTCInventoryMap::CUIMiniMapMarker& x) -- STLport vector push_back of a 28-byte record {long, CCharString, five longs}: copy-construct at the finish when there is room, else the overflow path
// Leaf: ?push_back@?$vector@VCUIMiniMapMarker@CTCInventoryMap@@V?$allocator@VCUIMiniMapMarker@CTCInventoryMap@@@std@@@std@@QAEXABVCUIMiniMapMarker@CTCInventoryMap@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00618CA0, length 111 bytes.
// Label correction: the catalog "CScriptModuleFullTransition::OnInitLeaf" is a propagated name; the body is
// an STLport vector<T>::push_back (`this` is the vector: start +0, finish +4, end_of_storage +8) called
// twice from CTCInventoryMap::ConstructRegionExitMarkers (0x005FECB0, 0x005FF025).
// Callees: CCharString copy ctor @ 0x0099EC30, _M_insert_overflow(pos, x, __false_type, 1, true) @ 0x006182F0.
// Shape: the landed 0x00CB7210 push_back: placement new under VC's null test with a `__forceinline`
// memberwise copy ctor, finish re-read and advanced by 0x1c; the empty __false_type temporary is homed in
// the dead `x` argument slot.
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "engine/CTCInventoryMap.h"
template void std::vector<CTCInventoryMap::CUIMiniMapMarker>::push_back(const CTCInventoryMap::CUIMiniMapMarker&);
