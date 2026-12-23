// std::map::clear() -- STLport 4.6: when the tree holds nodes _M_erase 0x004DA43B on the root, then the header reset and the count zeroed
// Leaf: ?clear@?$map@W4EIdleStateGroup@@JU?$less@W4EIdleStateGroup@@@std@@V?$allocator@U?$pair@$$CBW4EIdleStateGroup@@J@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008015B0, 51 bytes.
// Type: that of the landed callee 0x004DA43B. The tree's own clear is 0x004DBBED in another unit: ~_Rb_tree 0x004DD52B calls it. This is the
//   container's clear with the same work. STLport instances are in no PDB name set: descriptive_names.tsv.
// Was the shared stand-in ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z.
// Pick-any: ?clear@?$_Rb_tree@W4EIdleStateGroup@@U?$pair@$$CBW4EIdleStateGroup@@J@std@@U?$_Select1st@U?$pair@$$CBW4EIdleStateGroup@@J@std@@@3@U?$less@W4EIdleStateGroup@@@3@V?$allocator@U?$pair@$$CBW4EIdleStateGroup@@J@std@@@3@@std@@QAEXXZ -- a 51-byte copy in this unit that nothing refers to; the linker keeps its home 0x004DBBED, the 41-byte size form (EXTRA_RULES 2026-12-23, harmless copy; proof in the kit E1_TYPED_1)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "stlport/fable_map.h"
enum EIdleStateGroup;

template void std::map<EIdleStateGroup, long, std::less<EIdleStateGroup >, std::allocator<std::pair<EIdleStateGroup const, long > > >::clear();
