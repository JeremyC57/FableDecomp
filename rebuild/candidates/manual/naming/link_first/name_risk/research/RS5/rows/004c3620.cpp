// void __thiscall std::_Rb_tree<void *, struct std::pair<void *const, class CRGBColour>, struct std::_Select1st<struct std::pair<void *const, class CRGBColour>>, struct std::less<void *>, class std::allocator<struct std::pair<void *const, class CRGBColour>>>::clear(void)
// Leaf: ?clear@?$_Rb_tree@PAXU?$pair@QAXVCRGBColour@@@std@@U?$_Select1st@U?$pair@QAXVCRGBColour@@@std@@@2@U?$less@PAX@2@V?$allocator@U?$pair@QAXVCRGBColour@@@std@@@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C3620
// Name: calls the landed _M_erase of this tree at 004c2950.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x004C2950 + pair order. Was ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x004C2950 has its own row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "engine/CRGBColour.h"

template void std::_Rb_tree<void*, std::pair<void* const, CRGBColour >, std::_Select1st<std::pair<void* const, CRGBColour > >, std::less<void* >, std::allocator<std::pair<void* const, CRGBColour > > >::clear();
