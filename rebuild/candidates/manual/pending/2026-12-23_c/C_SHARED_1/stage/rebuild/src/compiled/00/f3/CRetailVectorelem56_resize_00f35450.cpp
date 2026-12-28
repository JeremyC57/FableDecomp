// std::vector<CHeroSoulsRoundDef>::resize(size_type n, const CHeroSoulsRoundDef& x) -- erase the tail, or insert the missing elements
// Leaf: ?resize@?$vector@VCHeroSoulsRoundDef@@V?$allocator@VCHeroSoulsRoundDef@@@std@@@std@@QAEXIABVCHeroSoulsRoundDef@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F35450, thiscall, `ret 8`.
// Identity: called by resize(n) of the same vector and by CPersistContext_TransferableVectorOfSubComponents<CHeroSoulsRoundDef>::Resize.
// Callees: erase(first, last) 0x00F354C0, _M_fill_insert 0x00F35570.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/CHeroSoulsRoundDef.h"

template void std::vector<CHeroSoulsRoundDef>::resize(size_type, const CHeroSoulsRoundDef&);
