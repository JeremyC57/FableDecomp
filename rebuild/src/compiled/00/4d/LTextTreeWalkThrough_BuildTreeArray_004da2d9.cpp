// std::_Rb_tree<EObjectAugmentationType, pair<EObjectAugmentationType const, CDefString> >::_M_erase(node) -- STLport 4.6: erase a subtree without rebalancing (recurse right, destroy and free the node, go left)
// Leaf: ?_M_erase@?$_Rb_tree@W4EObjectAugmentationType@@U?$pair@$$CBW4EObjectAugmentationType@@VCDefString@@@std@@U?$_Select1st@U?$pair@$$CBW4EObjectAugmentationType@@VCDefString@@@std@@@3@U?$less@W4EObjectAugmentationType@@@3@V?$allocator@U?$pair@$$CBW4EObjectAugmentationType@@VCDefString@@@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBW4EObjectAugmentationType@@VCDefString@@@std@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DA2D9, 45 bytes, compiled for size.
// Identity (best evidence, one source): the landed clear() 0x004DB99F calls it by this name with the root node.
//   No PDB name set lists STLport instances. Was the stand-in ?BuildTreeArray@@YIXPAUAutoTinyTreeWalker@@UAutoTinyTreeNodeArgument@@@Z.
// The body is stlport/fable_map.h's; the explicit instantiation emits it as its own COMDAT.
#include "stlport/fable_map.h"
#include "engine/EObjectAugmentationType.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "engine/CDefString.h"
// The size pragma follows the includes, as in the landed siblings: a template member takes the state at the end of the file.
#pragma optimize("s", on)
template void std::_Rb_tree<EObjectAugmentationType, std::pair<EObjectAugmentationType const, CDefString>, std::_Select1st<std::pair<EObjectAugmentationType const, CDefString> >, std::less<EObjectAugmentationType>, std::allocator<std::pair<EObjectAugmentationType const, CDefString> > >::_M_erase(std::_Rb_tree_node<std::pair<EObjectAugmentationType const, CDefString> >*);
