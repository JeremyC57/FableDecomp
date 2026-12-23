// std::set::clear() -- STLport 4.6: when the tree holds nodes _M_erase 0x0052DCA0 on the root, then the header reset and the count zeroed
// Leaf: ?clear@?$set@W4EEvent@NUISystem@@U?$less@W4EEvent@NUISystem@@@std@@V?$allocator@W4EEvent@NUISystem@@@4@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0052DFD0, 51 bytes.
// Type: that of the landed callee 0x0052DCA0. Pair with 0x0052DE50, the same bytes over the same callee in one unit: the lower address is
//   _Rb_tree::clear, the higher the container's clear (EXTRA_RULES, ruling corrected 2026-12-23). STLport instances are in no PDB name set:
//   descriptive_names.tsv.
// Was the shared stand-in ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_NOINLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY
#include "stlport/fable_map.h"
#include "engine/NUISystem_enums.h"

template void std::set<NUISystem::EEvent, std::less<NUISystem::EEvent >, std::allocator<NUISystem::EEvent > >::clear();
