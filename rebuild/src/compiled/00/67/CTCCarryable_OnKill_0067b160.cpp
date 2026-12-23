// std::map::clear() -- STLport 4.6: when the tree holds nodes _M_erase 0x004507FB on the root, then the header reset and the count zeroed
// Leaf: ?clear@?$map@W4EOpinionReactionType@@_NU?$less@W4EOpinionReactionType@@@std@@V?$allocator@U?$pair@$$CBW4EOpinionReactionType@@_N@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0067B160, 51 bytes.
// Type: that of the landed callee 0x004507FB. The tree's own clear is 0x0045110C in another unit: ~_Rb_tree 0x00451981 calls it. This is the
//   container's clear with the same work. STLport instances are in no PDB name set: descriptive_names.tsv.
// Was the shared stand-in ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z.
// Pick-any: ?clear@?$_Rb_tree@W4EOpinionReactionType@@U?$pair@$$CBW4EOpinionReactionType@@_N@std@@U?$_Select1st@U?$pair@$$CBW4EOpinionReactionType@@_N@std@@@3@U?$less@W4EOpinionReactionType@@@3@V?$allocator@U?$pair@$$CBW4EOpinionReactionType@@_N@std@@@3@@std@@QAEXXZ -- unreferenced (only its own .debug$F), comdat_cmp IDENTICAL to the landed emitter 0x00678460's copy; its home 0x0045110C is the size form (EXTRA_RULES 2026-12-18)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_ASSIGN_BODY
#include "stlport/fable_map.h"
#define FABLE_RETAIL_OPINION_FILTER_PASS27
#include "engine/EOpinionReactionType.h"

template void std::map<EOpinionReactionType, bool, std::less<EOpinionReactionType >, std::allocator<std::pair<EOpinionReactionType const, bool > > >::clear();
