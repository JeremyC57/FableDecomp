// std::vector<CQuickAccessItemButtonGuiDef>::resize(unsigned int new_size, const CQuickAccessItemButtonGuiDef& x) -- erase the tail past new_size, or fill-insert copies of x at the end
// Leaf: ?resize@?$vector@VCQuickAccessItemButtonGuiDef@@V?$allocator@VCQuickAccessItemButtonGuiDef@@@std@@@std@@QAEXIABVCQuickAccessItemButtonGuiDef@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00476123, 75 bytes, `ret 8`. Caller: 0x00476024. Callees: erase(first, last) 0x0047616E, _M_fill_insert(pos, n, x) 0x00476212.
// Name: STLport 4.6 _vector.h with the element type of its caller (80-byte elements: size() is a real signed idiv by 50h, size-optimised TU).
// Form: explicit instantiation of the shared header's body; end() and size() are read again on the insert branch.
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CQUICKACCESSITEMBUTTONGUIDEF
#include "fable_string.h"
#include "engine/CQuickAccessItemButtonGuiDef.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
template void std::vector<CQuickAccessItemButtonGuiDef>::resize(unsigned int, const CQuickAccessItemButtonGuiDef&);
