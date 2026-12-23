// std::map::clear() -- STLport 4.6: when the tree holds nodes _M_erase 0x004DA360 on the root, then the header reset and the count zeroed
// Leaf: ?clear@?$map@W4EOpinionAttitudeType@@MU?$less@W4EOpinionAttitudeType@@@std@@V?$allocator@U?$pair@$$CBW4EOpinionAttitudeType@@M@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0067B2E0, 51 bytes.
// Type: that of the landed callee 0x004DA360. The tree's own clear is 0x004DBA86 in another unit: ~_Rb_tree 0x004DD3EE calls it. This is the
//   container's clear with the same work. STLport instances are in no PDB name set: descriptive_names.tsv.
// Was the shared stand-in ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z.
// Pick-any: ?clear@?$_Rb_tree@W4EOpinionAttitudeType@@U?$pair@$$CBW4EOpinionAttitudeType@@M@std@@U?$_Select1st@U?$pair@$$CBW4EOpinionAttitudeType@@M@std@@@3@U?$less@W4EOpinionAttitudeType@@@3@V?$allocator@U?$pair@$$CBW4EOpinionAttitudeType@@M@std@@@3@@std@@QAEXXZ -- unreferenced (only its own .debug$F), comdat_cmp IDENTICAL to the landed emitter 0x00678460's copy; its home 0x004DBA86 is the size form (EXTRA_RULES 2026-12-18)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "stlport/fable_map.h"
#include "engine/EOpinionAttitudeType.h"

template void std::map<EOpinionAttitudeType, float, std::less<EOpinionAttitudeType >, std::allocator<std::pair<EOpinionAttitudeType const, float > > >::clear();
