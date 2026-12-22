// std::vector<std::pair<CCharString, CCharString> >::_M_insert_overflow -- STLport 4.6: grow to size + max(size, n), copy both halves and construct the new elements between them
// Leaf: ?_M_insert_overflow@?$vector@U?$pair@VCCharString@@V1@@std@@V?$allocator@U?$pair@VCCharString@@V1@@std@@@2@@std@@IAEXPAU?$pair@VCCharString@@V1@@2@ABU32@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007704A0, 203 bytes, thiscall `ret 14h`.
// Callees: malloc @ 0x00BFEA0E (STLport's malloc allocator: `n != 0 ? malloc(n * 8) : 0`),
//   __uninitialized_copy<pair*> @ 0x0076F700 (__fastcall first/last, result + tag on the stack),
//   CCharString::CCharString(const CCharString&) @ 0x0099EC30 (the n == 1 placement pair copy),
//   __uninitialized_fill_n<pair*> @ 0x0076F740 (this chunk), vector::_M_clear() @ 0x007701C0 (out of line: destroy + free).
// Caller: vector<pair<CCharString,CCharString> >::push_back 0x007706A0 (CTCWeaponTrail::HelperNames).
// Label correction: catalogued as `Vector_Insert_CCharString_Pair_MoveAndRealloc`; the body is STLport
//   `vector<pair<CCharString,CCharString> >::_M_insert_overflow` (non-POD path).
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "fable_string.h"
#include "stlport/fable_containers.h"
template void std::vector<std::pair<CCharString, CCharString> >::_M_insert_overflow(std::pair<CCharString, CCharString>*, const std::pair<CCharString, CCharString>&, const std::__false_type&, unsigned int, bool);
