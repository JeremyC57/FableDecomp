// std::vector<CAppearanceModifierGraphics::CEntry>::resize(unsigned int new_size, const CEntry& x) -- erase the surplus or insert copies of x
// Leaf: ?resize@?$vector@UCEntry@CAppearanceModifierGraphics@@V?$allocator@UCEntry@CAppearanceModifierGraphics@@@std@@@std@@QAEXIABUCEntry@CAppearanceModifierGraphics@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046FFD0, 73 bytes, thiscall, `ret 8`; size-optimised TU.
// Callees: erase 0x00470019, _M_fill_insert 0x0047005B (both landed under this element type). Caller: CAppearanceModifierGraphics::TransferBinaryIn 0x0046FEE9.
// Shape: STLport 4.6 resize; the element count is a signed division by 24 (`cdq ; idiv`).
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE    // 0x00470019
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY    // 0x0047005B
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#include "engine/CAppearanceModifierGraphics.h"
#pragma optimize("s", on)
template void std::vector<CAppearanceModifierGraphics::CEntry>::resize(unsigned int, const CAppearanceModifierGraphics::CEntry&);
