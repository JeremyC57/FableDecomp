// std::_Rb_tree::clear() -- STLport 4.6: when the tree holds nodes _M_erase 0x004C2950 on the root, then the header reset and the count zeroed
// Leaf: ?clear@?$_Rb_tree@PAXU?$pair@QAXVCRGBColour@@@std@@U?$_Select1st@U?$pair@QAXVCRGBColour@@@std@@@2@U?$less@PAX@2@V?$allocator@U?$pair@QAXVCRGBColour@@@std@@@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C3620, 51 bytes.
// Type: that of the landed callee 0x004C2950. No other clear() in Fable.exe calls this _M_erase; one clear alone is the tree's. STLport instances are
//   in no PDB name set: descriptive_names.tsv.
// Was the shared stand-in ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "engine/CRGBColour.h"

template void std::_Rb_tree<void*, std::pair<void* const, CRGBColour >, std::_Select1st<std::pair<void* const, CRGBColour > >, std::less<void* >, std::allocator<std::pair<void* const, CRGBColour > > >::clear();
