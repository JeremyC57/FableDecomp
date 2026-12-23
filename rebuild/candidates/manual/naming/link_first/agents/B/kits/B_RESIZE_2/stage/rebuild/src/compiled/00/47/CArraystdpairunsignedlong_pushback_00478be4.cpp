// std::vector<CAbilityTrackLevelDef>::resize(unsigned int new_size, const CAbilityTrackLevelDef& x) -- erase the tail past new_size, or fill-insert copies of x at the end
// Leaf: ?resize@?$vector@VCAbilityTrackLevelDef@@V?$allocator@VCAbilityTrackLevelDef@@@std@@@std@@QAEXIABVCAbilityTrackLevelDef@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00478BE4, 73 bytes, `ret 8`. Caller: 0x00478AE5. Callees: erase(first, last) 0x00478C2D, _M_fill_insert(pos, n, x) 0x00478C79.
// Name: STLport 4.6 _vector.h with the element type of its caller (72-byte elements: size() is a real signed idiv by 48h, size-optimised TU).
// Form: explicit instantiation of the shared header's body; end() and size() are read again on the insert branch.
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CABILITYTRACKLEVELDEF
#include "fable_string.h"
#include "engine/CAbilityTrackLevelDef.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
template void std::vector<CAbilityTrackLevelDef>::resize(unsigned int, const CAbilityTrackLevelDef&);
