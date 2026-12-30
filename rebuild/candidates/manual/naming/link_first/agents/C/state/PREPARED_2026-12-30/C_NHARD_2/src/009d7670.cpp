// std::_Rb_tree of std::set<CBankFileAsyncData*>::clear() -- erase every node, reset the header, zero the count
// Leaf: ?clear@?$_Rb_tree@PAVCBankFileAsyncData@@PAV1@U?$_Identity@PAVCBankFileAsyncData@@@std@@U?$less@PAVCBankFileAsyncData@@@3@V?$allocator@PAVCBankFileAsyncData@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D7670.
// Identity: it calls 0x009D7430, the _M_erase of the two sets of CBankFileAsync (AsyncDataInstances and ReadsToRestart, Ego_r.pdb; name landed there).
// Order: in one unit the lower of two equal clear() is the tree's, the higher one (0x009D7A90) the container's: VC7.1 writes a called function first.
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY                  // 0x009D7430
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
class CBankFileAsyncData;

typedef CBankFileAsyncData* Value;
typedef std::_Rb_tree<CBankFileAsyncData*, Value, std::_Identity<Value>, std::less<CBankFileAsyncData*>, std::allocator<Value> > Tree;
template void Tree::clear();
