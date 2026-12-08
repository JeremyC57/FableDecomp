// std::_Rb_tree<EIdleStateGroup, pair<const EIdleStateGroup, long>, ...>::clear() -- STLport 4.6: when the tree holds nodes, _M_erase(root),
//   then reset the header
// Leaf: ?clear@?$_Rb_tree@W4EIdleStateGroup@@U?$pair@$$CBW4EIdleStateGroup@@J@std@@U?$_Select1st@U?$pair@$$CBW4EIdleStateGroup@@J@std@@@3@U?$less@W4EIdleStateGroup@@@3@V?$allocator@U?$pair@$$CBW4EIdleStateGroup@@J@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DBBED, 41 bytes, /Os (the 0x004DBC3A shape, its own _M_erase 0x004DA43B).
// Identity: the clear of map<EIdleStateGroup,long>'s tree (CTCIdleScheduler::IdleStatesWeight, CIdleSchedulerDef::Period): this spelling is
//   already bound here (witness 0x004E62CA GFSerialiseMapBinaryIn<long,EIdleStateGroup,...>), and the tree destructor 0x004DD52B (respelt in
//   this run) calls it. Was the made-up self ?OnKill@@YIXPAUAutoTinyOwnedList@@@Z (the same spelling as 0x004DBC3A's), binding @AF_helper@4
//   (witness 0x004DD52B).
// Name: STLport 4.6 _tree.h `void clear()`; a plain std:: spelling (agree_std, Q57-2).
// Model: stlport/fable_map.h's STLport clear body (inline in the class; this row is the out-of-line COMDAT the destructor calls):
//   explicit instantiation of the one member; _M_erase declared only (FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY, the landed 0x00593235 form): a call.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "stlport/fable_map.h"
enum EIdleStateGroup;
template void std::_Rb_tree<EIdleStateGroup, std::pair<const EIdleStateGroup, long>,
                           std::_Select1st<std::pair<const EIdleStateGroup, long> >, std::less<EIdleStateGroup>,
                           std::allocator<std::pair<const EIdleStateGroup, long> > >::clear();
