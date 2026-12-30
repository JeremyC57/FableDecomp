// Leaf: ?push_back@?$vector@VCDateAndTime@@V?$allocator@VCDateAndTime@@@std@@@std@@QAEXABVCDateAndTime@@@Z
// std::vector<CDateAndTime>::push_back(const CDateAndTime& value) -- STLport 4.6: when there is room copy the 28-byte record into place (`rep movsd` through a null-checked placement new) and advance _M_finish; else the reallocating insert (0x004125A0) with the scalar tag temporary homed in the dead argument slot
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00412970, length 64 bytes.
// The chunk label "CInputManager::EventScanStart" is propagated; named by its effect. Shape: `rep movsd` of 7 dwords, `add dword ptr [eax+4],1Ch`, `ret 4`.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY        // 0x004125A0 has its own row
#include "engine/CDateAndTime.h"
#include "stlport/fable_containers.h"
template void std::vector<CDateAndTime, std::allocator<CDateAndTime> >::push_back(const CDateAndTime& value);
