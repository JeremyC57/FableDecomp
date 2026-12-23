// std::map::clear() -- STLport 4.6: when the tree holds nodes _M_erase 0x007ACC50 on the root, then the header reset and the count zeroed
// Leaf: ?clear@?$map@VCCharString@@_NU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@_N@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007ADAF0, 51 bytes.
// Type: that of the landed callee 0x007ACC50. Pair with 0x007ACE20, the same bytes over the same callee in one unit: the lower address is
//   _Rb_tree::clear, the higher the container's clear (EXTRA_RULES, ruling corrected 2026-12-23). TransferMap 0x007AE3D0 calls it as map.clear().
//   STLport instances are in no PDB name set: descriptive_names.tsv.
// Was the shared stand-in ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z.
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "stlport/fable_map.h"

template void std::map<CCharString, bool, std::less<CCharString >, std::allocator<std::pair<CCharString const, bool > > >::clear();
