// std::_Rb_tree::clear() -- STLport 4.6: when the tree holds nodes _M_erase 0x004A9CB0 on the root, then the header reset and the count zeroed
// Leaf: ?clear@?$_Rb_tree@JJU?$_Identity@J@std@@U?$less@J@2@V?$allocator@J@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004AB570, 51 bytes.
// Type: that of the landed callee 0x004A9CB0 (set<long>). Two bodies over that callee: this lower one is the tree's, 0x00638E50 in a later unit the
//   container's (EXTRA_RULES 2026-12-23, two units). STLport instances are in no PDB name set: descriptive_names.tsv.
// Was the generated name ?clear_004ab570@@YIXPAVCTCCarryable@@@Z.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "stlport/fable_map.h"

template void std::_Rb_tree<long, long, std::_Identity<long >, std::less<long >, std::allocator<long > >::clear();
