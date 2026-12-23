// std::set::clear() -- STLport 4.6: when the tree holds nodes _M_erase 0x00824830 on the root, then the header reset and the count zeroed
// Leaf: ?clear@?$set@_KU?$less@_K@std@@V?$allocator@_K@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0082F310, 51 bytes.
// Type: that of the landed callee 0x00824830. The tree's own clear is the landed 0x00824E40, the same bytes. STLport instances are in no PDB name
//   set: descriptive_names.tsv.
// Was the shared stand-in ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_NOINLINE
#include "fable_compiler.h"
#include "stlport/fable_map.h"

template void std::set<unsigned __int64, std::less<unsigned __int64 >, std::allocator<unsigned __int64 > >::clear();
