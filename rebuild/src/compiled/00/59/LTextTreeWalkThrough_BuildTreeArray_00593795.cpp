// std::_Rb_tree<CDateAndTime, pair<CDateAndTime const, CWideString> >::_M_erase(node) -- STLport 4.6: erase a subtree without rebalancing (recurse right, destroy and free the node, go left)
// Leaf: ?_M_erase@?$_Rb_tree@VCDateAndTime@@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@U?$_Select1st@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@@3@U?$less@VCDateAndTime@@@3@V?$allocator@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00593795, 55 bytes, compiled for size.
// Identity (best evidence, one source): the clear() 0x00593B99 calls it; landed 0x005940D5 binds that clear by this tree's full name.
//   No PDB name set lists STLport instances. Was the stand-in ?BuildTreeArray@LTextTreeWalkThrough@@QAEXPAUCTextTreeNode@@@Z.
// The body is stlport/fable_map.h's; the explicit instantiation emits it as its own COMDAT.
#include "stlport/fable_map.h"
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDATEANDTIME_LESS
#include "fable_string.h"
#include "engine/CDateAndTime.h"
// The size pragma follows the includes, as in the landed siblings: a template member takes the state at the end of the file.
#pragma optimize("s", on)
template void std::_Rb_tree<CDateAndTime, std::pair<CDateAndTime const, CWideString>, std::_Select1st<std::pair<CDateAndTime const, CWideString> >, std::less<CDateAndTime>, std::allocator<std::pair<CDateAndTime const, CWideString> > >::_M_erase(std::_Rb_tree_node<std::pair<CDateAndTime const, CWideString> >*);
