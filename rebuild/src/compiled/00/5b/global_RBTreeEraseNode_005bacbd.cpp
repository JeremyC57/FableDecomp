// std::_Rb_tree<EClothingSuitPart, EClothingSuitPart, ..>::erase(iterator) -- STLport 4.6 _tree.h: unlink one node and rebalance, free it, count it off
// Leaf: ?erase@?$_Rb_tree@W4EClothingSuitPart@@W41@U?$_Identity@W4EClothingSuitPart@@@std@@U?$less@W4EClothingSuitPart@@@3@V?$allocator@W4EClothingSuitPart@@@3@@std@@QAEXU?$_Rb_tree_iterator@W4EClothingSuitPart@@U?$_Nonconst_traits@W4EClothingSuitPart@@@std@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BACBD, compiled for size.
// Identity (best evidence): the landed erase(iterator, iterator) 0x005BB102 of set<EClothingSuitPart> calls it.
//   No PDB name set lists STLport instances. Was the stand-in ?RBTree_EraseNode@MapEraseState@@QAEXK@Z.
// The body is stlport/fable_map.h's; the explicit instantiation emits it as its own COMDAT.
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#include "stlport/fable_map.h"
#include "engine/EClothingSuitPart.h"
// The size pragma follows the includes, as in the landed siblings: a template member takes the state at the end of the file.
#pragma optimize("s", on)
template void std::_Rb_tree<EClothingSuitPart, EClothingSuitPart, std::_Identity<EClothingSuitPart>, std::less<EClothingSuitPart>, std::allocator<EClothingSuitPart > >::erase(iterator);
