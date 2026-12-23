// std::vector<CTextureReplacementDef::CEntry>::_M_clear() -- STLport 4.6 _vector.h: the element needs no destructor, so only the block is freed
// Leaf: ?_M_clear@?$vector@VCEntry@CTextureReplacementDef@@V?$allocator@VCEntry@CTextureReplacementDef@@@std@@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00456389, 14 bytes, thiscall; size TU
// Identity: its only caller is operator= 0x00456263 of this vector; CTextureReplacementDef::Copy 0x00456244 calls it for Entries (Ego_r.pdb).
// Callees: free 0x00BFEA14.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CTextureReplacementDef.h"
#pragma optimize("s", on)
template void std::vector<CTextureReplacementDef::CEntry>::_M_clear();
