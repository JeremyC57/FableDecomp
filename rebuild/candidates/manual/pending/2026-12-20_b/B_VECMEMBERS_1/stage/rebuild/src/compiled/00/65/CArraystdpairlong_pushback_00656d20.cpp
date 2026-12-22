// std::vector<CIntelligentPointer<CThing> >::resize(size_type new_size, const T& x) -- erase the tail or append copies of x
// Leaf: ?resize@?$vector@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAEXIABV?$CIntelligentPointer@VCThing@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00656D20, 62 bytes, thiscall `ret 8`; size-optimised TU.
// Identity: called by NPlayerGui::CDrawSpiritTargetingCursor::CDrawSpiritTargetingCursor 0x0064DD4D under this name.
// Callees: erase(first, last) 0x004AC0F0 and _M_fill_insert 0x006562E7, out of line.
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
class CThing;
#pragma optimize("s", on)                         // after the includes (GOTCHAS F519-3)

template void std::vector<CIntelligentPointer<CThing> >::resize(std::vector<CIntelligentPointer<CThing> >::size_type, const CIntelligentPointer<CThing>&);
