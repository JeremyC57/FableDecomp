// std::vector<std::pair<CCharString, long> >::push_back -- STLport 4.6: append x, growing through _M_insert_overflow when full
// Leaf: ?push_back@?$vector@U?$pair@VCCharString@@J@std@@V?$allocator@U?$pair@VCCharString@@J@std@@@2@@std@@QAEXABU?$pair@VCCharString@@J@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006d4970, 72 bytes, thiscall, `ret 4`.
// Identity (probable): its growth callee 0x006D4750 (also used by CThingNPC::TransferLoveState 0x006D30E0) copies through the __uninitialized_copy 0x006D3770 bound to pair<CCharString, long>, beside that pair's __copy 0x006D3B50 (family L031); Ego_r.pdb has a vector<pair<CCharString, long> >::push_back; no caller (unreferenced).
// Callees: CCharString::CCharString(const CCharString&) 0x0099EC30, vector::_M_insert_overflow 0x006D4750.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"
template void std::vector<std::pair<CCharString, long> >::push_back(const std::pair<CCharString, long>&);
