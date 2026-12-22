// std::vector<CTextureReplacementDef::CEntry>::resize(size_type new_size, const T& x) -- erase the tail or append copies of x
// Leaf: ?resize@?$vector@VCEntry@CTextureReplacementDef@@V?$allocator@VCEntry@CTextureReplacementDef@@@std@@@std@@QAEXIABVCEntry@CTextureReplacementDef@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00469E00, thiscall `ret 8`; size-optimised TU.
// Identity: STLport 4.6 vector<T>::resize(n, const T&), form of the landed 0x0046ACCE. Its caller GFSerialiseVectorBinaryIn<CTextureReplacementDef::CEntry> 0x00469CB2 binds it.
// Callees: erase(first, last) 0x00469E3E and _M_fill_insert 0x00469E74, out of line.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CTextureReplacementDef.h"
#pragma optimize("s", on)                         // after the includes (GOTCHAS F519-3)

template void std::vector<CTextureReplacementDef::CEntry>::resize(std::vector<CTextureReplacementDef::CEntry>::size_type, const CTextureReplacementDef::CEntry&);
