// std::vector<std::pair<CCharString, float> >::push_back -- STLport 4.6: append x, growing through _M_insert_overflow when full
// Leaf: ?push_back@?$vector@U?$pair@VCCharString@@M@std@@V?$allocator@U?$pair@VCCharString@@M@std@@@2@@std@@QAEXABU?$pair@VCCharString@@M@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006fc520, 72 bytes, thiscall, `ret 4`.
// Identity (probable): its growth callee 0x006FC130 is bound ?_M_insert_overflow@?$vector@U?$pair@VCCharString@@M@std@@...; an identical pair<CCharString, long> instantiation would have the same bytes; no caller (unreferenced).
// Callees: CCharString::CCharString(const CCharString&) 0x0099EC30, vector::_M_insert_overflow 0x006FC130.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"
template void std::vector<std::pair<CCharString, float> >::push_back(const std::pair<CCharString, float>&);
