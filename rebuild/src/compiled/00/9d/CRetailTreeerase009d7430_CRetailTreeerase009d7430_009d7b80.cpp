// std::_Rb_tree<CBankFileAsyncData*, CBankFileAsyncData*, std::_Identity<CBankFileAsyncData*>, std::less<CBankFileAsyncData*>, std::allocator<CBankFileAsyncData*> >::~_Rb_tree() -- STLport 4.6: clear() inline (when the tree holds nodes, _M_erase 0x009D7430 on the root, header reset, count zeroed), then the header node freed (free 0x00BFEA14)
// Leaf: ??1?$_Rb_tree@PAVCBankFileAsyncData@@PAV1@U?$_Identity@PAVCBankFileAsyncData@@@std@@U?$less@PAVCBankFileAsyncData@@@3@V?$allocator@PAVCBankFileAsyncData@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D7B80, 66 bytes. Nothing in Fable.exe calls it or holds its address.
// Type: that of the callee 0x009D7430 (_M_erase, named in the same kit). Pair 0x009D7B80 / 0x009D7E50, the same bytes over the same callee in one unit: the lower address is
//   ~_Rb_tree, the higher the set's destructor (as the landed 0x008832C0 / 0x00883C20 and 0x00883D60 / 0x00884220).
// The four addresses 0x009D7670 0x009D7A90 0x009D7B80 0x009D7E50 stand in the order of that unit: clear of the tree, clear of the set, ~_Rb_tree, ~set. STLport's tree is in no PDB: descriptive_names.tsv.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "stlport/fable_map.h"
class CBankFileAsyncData;

template std::_Rb_tree<CBankFileAsyncData*, CBankFileAsyncData*, std::_Identity<CBankFileAsyncData*>, std::less<CBankFileAsyncData*>, std::allocator<CBankFileAsyncData*> >::~_Rb_tree();
