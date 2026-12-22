// std::_Rb_tree<EClothingSuitPart, pair<EClothingSuitPart const, bool> >::_M_erase(node) -- STLport 4.6: erase a subtree without rebalancing (recurse right, destroy and free the node, go left)
// Leaf: ?_M_erase@?$_Rb_tree@W4EClothingSuitPart@@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@U?$_Select1st@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@3@U?$less@W4EClothingSuitPart@@@3@V?$allocator@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BA7CC, 45 bytes, compiled for size.
// Identity (best evidence, one source): the only caller, the landed clear() 0x005BAC05, binds this name.
//   No PDB name set lists STLport instances. Was the stand-in ?BuildTreeArray@@YIXPAUAutoTinyTreeWalker@@UAutoTinyTreeNodeArgument@@@Z.
// The body is stlport/fable_map.h's; the explicit instantiation emits it as its own COMDAT.
#include "stlport/fable_map.h"
#include "engine/EClothingSuitPart.h"
// The size pragma follows the includes, as in the landed siblings: a template member takes the state at the end of the file.
#pragma optimize("s", on)
template void std::_Rb_tree<EClothingSuitPart, std::pair<EClothingSuitPart const, bool>, std::_Select1st<std::pair<EClothingSuitPart const, bool> >, std::less<EClothingSuitPart>, std::allocator<std::pair<EClothingSuitPart const, bool> > >::_M_erase(std::_Rb_tree_node<std::pair<EClothingSuitPart const, bool> >*);
