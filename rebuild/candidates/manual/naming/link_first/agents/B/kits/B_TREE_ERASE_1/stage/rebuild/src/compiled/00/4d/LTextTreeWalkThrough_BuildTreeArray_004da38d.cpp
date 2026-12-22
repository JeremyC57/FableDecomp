// std::_Rb_tree<long, pair<long const, float> >::_M_erase(node) -- STLport 4.6: erase a subtree without rebalancing (recurse right, destroy and free the node, go left)
// Leaf: ?_M_erase@?$_Rb_tree@JU?$pair@$$CBJM@std@@U?$_Select1st@U?$pair@$$CBJM@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJM@std@@@2@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBJM@std@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DA38D, 45 bytes, compiled for size.
// Identity (best evidence, one source): the landed clear() 0x004DBAD3 calls it by this name with the root node.
//   No PDB name set lists STLport instances. Was the stand-in ?BuildTreeArray@@YIXPAUAutoTinyTreeWalker@@UAutoTinyTreeNodeArgument@@@Z.
// The body is stlport/fable_map.h's; the explicit instantiation emits it as its own COMDAT.
#include "stlport/fable_map.h"
// The size pragma follows the includes, as in the landed siblings: a template member takes the state at the end of the file.
#pragma optimize("s", on)
template void std::_Rb_tree<long, std::pair<long const, float>, std::_Select1st<std::pair<long const, float> >, std::less<long>, std::allocator<std::pair<long const, float> > >::_M_erase(std::_Rb_tree_node<std::pair<long const, float> >*);
