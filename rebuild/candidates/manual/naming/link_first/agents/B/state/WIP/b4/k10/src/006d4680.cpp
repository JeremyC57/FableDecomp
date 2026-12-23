// std::vector<std::pair<CCharString,long> >::reserve -- STLport 4.6: grow the capacity to n and move the elements
// Leaf: ?reserve@?$vector@U?$pair@VCCharString@@J@std@@V?$allocator@U?$pair@VCCharString@@J@std@@@2@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006D4680, length 151 bytes, thiscall `ret 4`. Single caller:
// CThingNPC::TransferLoveState (call at 0x006D3024). The manifest label "CCombatWheel_ReserveRings" is descriptive and
// wrong: the element is the 8-byte pair<CCharString, long> (the copy loop 0x006D3770 calls CCharString's copy ctor
// 0x0099EC30, _M_clear 0x006D45C0 runs ~CCharString 0x0099EAE0 over [start, finish) before freeing).
// Callees: malloc @ 0x00BFEA0E (inline allocator, both arms), __uninitialized_copy(first, last, result, const
// __false_type&) @ 0x006D3770 (`__fastcall`, landed), _M_clear() @ 0x006D45C0.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "fable_string.h"
#include "stlport/fable_containers.h"
template void std::vector<std::pair<CCharString,long> >::reserve(unsigned int);
