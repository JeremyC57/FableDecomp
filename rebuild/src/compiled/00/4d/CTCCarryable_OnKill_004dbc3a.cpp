// std::_Rb_tree<EIdleStateGroup, pair<const EIdleStateGroup, CAIStateGroupBase*>, ...>::clear() -- STLport 4.6: when the tree holds nodes,
//   _M_erase(root), then reset the header (leftmost / rightmost = header, root = 0, count = 0)
// Leaf: ?clear@?$_Rb_tree@W4EIdleStateGroup@@U?$pair@$$CBW4EIdleStateGroup@@PAVCAIStateGroupBase@@@std@@U?$_Select1st@U?$pair@$$CBW4EIdleStateGroup@@PAVCAIStateGroupBase@@@std@@@3@U?$less@W4EIdleStateGroup@@@3@V?$allocator@U?$pair@$$CBW4EIdleStateGroup@@PAVCAIStateGroupBase@@@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DBC3A, 41 bytes, /Os; byte-identical to 0x004DBBED (the <EIdleStateGroup,long> tree's clear) but for
//   the _M_erase callee.
// Identity (agent DEF58, PRIORITY def59): the clear of CTCIdleScheduler::IdleStates' tree, called by that tree's destructor 0x004DD56C
//   (respelt in this run); its _M_erase 0x004DA468 already carries this tree's spelling as its self. Was the made-up self
//   ?OnKill@@YIXPAUAutoTinyOwnedList@@@Z (shared with 0x004DBBED: one name, two addresses), binding
//   ?CActiveFile_helper_004dbc3a@@YIXPAUCActiveFile@@@Z (witness 0x004DD56C).
// Name: STLport 4.6 _tree.h `void clear()`; a plain std:: spelling (agree_std, Q57-2).
// Model: stlport/fable_map.h's STLport clear body (inline in the class; this row is the out-of-line COMDAT the destructor calls):
//   explicit instantiation of the one member; _M_erase declared only (FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY, the landed 0x00593235 form): a call.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "stlport/fable_map.h"
enum EIdleStateGroup;
class CAIStateGroupBase;
template void std::_Rb_tree<EIdleStateGroup, std::pair<const EIdleStateGroup, CAIStateGroupBase*>,
                           std::_Select1st<std::pair<const EIdleStateGroup, CAIStateGroupBase*> >, std::less<EIdleStateGroup>,
                           std::allocator<std::pair<const EIdleStateGroup, CAIStateGroupBase*> > >::clear();
