// std::vector<CArenaRoundDef>::resize(size_type n, const CArenaRoundDef& x) -- erase the tail, or insert the missing elements
// Leaf: ?resize@?$vector@VCArenaRoundDef@@V?$allocator@VCArenaRoundDef@@@std@@@std@@QAEXIABVCArenaRoundDef@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F34C50, thiscall, `ret 8`.
// Identity: called by resize(n) of the same vector and by CPersistContext_TransferableVectorOfSubComponents<CArenaRoundDef>::Resize.
// Callees: erase(first, last) 0x00F34CC0, _M_fill_insert 0x00F34D70.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/CArenaWaveDef.h"
#include "engine/CArenaRoundDef.h"

template void std::vector<CArenaRoundDef>::resize(size_type, const CArenaRoundDef&);
