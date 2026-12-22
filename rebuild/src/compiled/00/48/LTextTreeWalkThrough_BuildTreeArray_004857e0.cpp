// std::_Rb_tree<CWideString, pair<CWideString const, bool> >::_M_erase(node) -- STLport 4.6: erase a subtree without rebalancing (recurse right, destroy and free the node, go left)
// Leaf: ?_M_erase@?$_Rb_tree@VCWideString@@U?$pair@$$CBVCWideString@@_N@std@@U?$_Select1st@U?$pair@$$CBVCWideString@@_N@std@@@3@U?$less@VCWideString@@@3@V?$allocator@U?$pair@$$CBVCWideString@@_N@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBVCWideString@@_N@std@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004857E0, 53 bytes, compiled for size.
// Identity (best evidence, one source): the clear() 0x00485AEF calls it; it destroys the key with ~CWideString 0x0099B510.
//   No PDB name set lists STLport instances. Was the stand-in ?BuildTreeArray@CTextTreeWalkThrough@@QAEXPAVTreeNode@@@Z.
// The body is stlport/fable_map.h's; the explicit instantiation emits it as its own COMDAT.
#include "fable_string.h"
#include "stlport/fable_map.h"
// The size pragma follows the includes, as in the landed siblings: a template member takes the state at the end of the file.
#pragma optimize("s", on)
template void std::_Rb_tree<CWideString, std::pair<CWideString const, bool>, std::_Select1st<std::pair<CWideString const, bool> >, std::less<CWideString>, std::allocator<std::pair<CWideString const, bool> > >::_M_erase(std::_Rb_tree_node<std::pair<CWideString const, bool> >*);
