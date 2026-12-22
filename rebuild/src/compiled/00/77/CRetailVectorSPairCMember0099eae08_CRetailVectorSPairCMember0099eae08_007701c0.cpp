// std::vector<std::pair<CCharString, CCharString> >::_M_clear() -- STLport 4.6: destroy every pair (both strings, second first), then free the array
// Leaf: ?_M_clear@?$vector@U?$pair@VCCharString@@V1@@std@@V?$allocator@U?$pair@VCCharString@@V1@@std@@@2@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007701C0, 57 bytes, thiscall, plain `ret`.
// Identity: called by vector<pair<CCharString, CCharString> >::_M_insert_overflow 0x007704A0 before the new storage is stored.
// Callees: ~CCharString 0x0099EAE0, free 0x00BFEA14.
// Form: explicit instantiation of the shared stlport/fable_containers.h member on the real element type.
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"
template void std::vector<std::pair<CCharString, CCharString> >::_M_clear();
