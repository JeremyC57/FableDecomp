// std::_Rb_tree::clear() -- STLport 4.6: when the tree holds nodes _M_erase 0x00782FE0 on the root, then the header reset and the count zeroed
// Leaf: ?clear@?$_Rb_tree@_KU?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@U?$_Select1st@U?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00783D90, 51 bytes.
// Type: that of the callee 0x00782FE0 (_M_erase, named in the same kit). Pair with 0x00783E20, the same bytes over the same callee in one unit: the lower address is
//   _Rb_tree::clear, the higher the container's clear (EXTRA_RULES, ruling corrected 2026-12-23). STLport instances are in no PDB name set:
//   descriptive_names.tsv.
// Was the shared stand-in ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_compiler.h"
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#include "stlport/fable_map.h"
#include "engine/CIntelligentPointer.h"
class CThing;

template void std::_Rb_tree<unsigned __int64, std::pair<unsigned __int64 const, CIntelligentPointer<CThing > >, std::_Select1st<std::pair<unsigned __int64 const, CIntelligentPointer<CThing > > >, std::less<unsigned __int64 >, std::allocator<std::pair<unsigned __int64 const, CIntelligentPointer<CThing > > > >::clear();
