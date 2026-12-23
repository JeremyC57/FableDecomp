// std::vector<CShopItemDef>::resize(unsigned int new_size, const CShopItemDef& x) -- erase the tail past new_size, or fill-insert copies of x at the end
// Leaf: ?resize@?$vector@VCShopItemDef@@V?$allocator@VCShopItemDef@@@std@@@std@@QAEXIABVCShopItemDef@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004ED07D, 73 bytes, `ret 8`. Caller: 0x004ED04D. Callees: erase(first, last) 0x004ED0C6, _M_fill_insert(pos, n, x) 0x004ED161.
// Name: STLport 4.6 _vector.h with the element type of its caller (72-byte elements: size() is a real signed idiv by 48h, size-optimised TU).
// Form: explicit instantiation of the shared header's body; end() and size() are read again on the insert branch.
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSHOPITEMDEF
#include "fable_string.h"
#include "engine/CShopItemDef.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
template void std::vector<CShopItemDef>::resize(unsigned int, const CShopItemDef&);
