// std::set::clear() -- STLport 4.6: when the tree holds nodes _M_erase 0x004A9CB0 on the root, then the header reset and the count zeroed
// Leaf: ?clear@?$set@JU?$less@J@std@@V?$allocator@J@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00638E50, 51 bytes.
// Type: that of the landed callee 0x004A9CB0. 0x004AB570 has the same bytes over the same callee in an earlier unit: that lower one is the tree's,
//   this one the container's (EXTRA_RULES 2026-12-23, two units). STLport instances are in no PDB name set: descriptive_names.tsv.
// Was the shared stand-in ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "stlport/fable_map.h"

template void std::set<long, std::less<long >, std::allocator<long > >::clear();
