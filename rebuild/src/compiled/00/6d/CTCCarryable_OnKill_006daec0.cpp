// std::map::clear() -- STLport 4.6: when the tree holds nodes _M_erase 0x004DA27F on the root, then the header reset and the count zeroed
// Leaf: ?clear@?$map@JVCDefString@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCDefString@@@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006DAEC0, 51 bytes.
// Type: that of the landed callee 0x004DA27F. The tree's own clear is 0x004DB88A in another unit: ~_Rb_tree 0x004DD21C calls it. This is the
//   container's clear with the same work. STLport instances are in no PDB name set: descriptive_names.tsv.
// Was the shared stand-in ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z.
// Pick-any: ?clear@?$_Rb_tree@JU?$pair@$$CBJVCDefString@@@std@@U?$_Select1st@U?$pair@$$CBJVCDefString@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCDefString@@@std@@@2@@std@@QAEXXZ -- a 51-byte copy in this unit that nothing refers to; the linker keeps its home 0x004DB88A, the 41-byte size form (EXTRA_RULES 2026-12-23, harmless copy; proof in the kit E1_TYPED_1)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CDefString.h"

template void std::map<long, CDefString, std::less<long >, std::allocator<std::pair<long const, CDefString > > >::clear();
