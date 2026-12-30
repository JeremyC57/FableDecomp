// std::set<CBankFileAsyncData*>::clear() -- STLport 4.6 _set.h, _M_t.clear() inline: when the tree holds nodes, _M_erase 0x009D7430 on the root, then the header reset and the count zeroed
// Leaf: ?clear@?$set@PAVCBankFileAsyncData@@U?$less@PAVCBankFileAsyncData@@@std@@V?$allocator@PAVCBankFileAsyncData@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D7A90, 51 bytes. Nothing in Fable.exe calls it or holds its address.
// Type: that of the callee 0x009D7430 (_M_erase, named in the same kit). Pair 0x009D7670 / 0x009D7A90, the same bytes over the same callee in one unit: the lower address is
//   _Rb_tree::clear, the higher the set's clear (as the landed 0x008832C0 / 0x00883C20 and 0x00883D60 / 0x00884220).
// The four addresses 0x009D7670 0x009D7A90 0x009D7B80 0x009D7E50 stand in the order of that unit: clear of the tree, clear of the set, ~_Rb_tree, ~set. STLport's tree is in no PDB: descriptive_names.tsv.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_SET_CLEAR
#include "stlport/fable_map.h"
class CBankFileAsyncData;

template void std::set<CBankFileAsyncData*>::clear();
