// std::set<CBankFileAsyncData*>::clear() -- the clear() of its tree, expanded
// Leaf: ?clear@?$set@PAVCBankFileAsyncData@@U?$less@PAVCBankFileAsyncData@@@std@@V?$allocator@PAVCBankFileAsyncData@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D7A90.
// Identity: it calls 0x009D7430, the _M_erase of the two sets of CBankFileAsync (AsyncDataInstances and ReadsToRestart, Ego_r.pdb; name landed there).
// Order: in one unit the lower of two equal clear() is the tree's (0x009D7670), the higher one the container's: VC7.1 writes a called function first.
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY                  // 0x009D7430
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_POSTINC
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
class CBankFileAsyncData;

template void std::set<CBankFileAsyncData*>::clear();
