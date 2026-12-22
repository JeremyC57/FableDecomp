// std::_Rb_tree<EHeroTrainableStatType, pair<EHeroTrainableStatType const, float> >::_M_erase(node) -- STLport 4.6: erase a subtree without rebalancing (recurse right, destroy and free the node, go left)
// Leaf: ?_M_erase@?$_Rb_tree@W4EHeroTrainableStatType@@U?$pair@$$CBW4EHeroTrainableStatType@@M@std@@U?$_Select1st@U?$pair@$$CBW4EHeroTrainableStatType@@M@std@@@3@U?$less@W4EHeroTrainableStatType@@@3@V?$allocator@U?$pair@$$CBW4EHeroTrainableStatType@@M@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBW4EHeroTrainableStatType@@M@std@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004506ED, 45 bytes, compiled for size.
// Identity (best evidence, one source): the clear() 0x00450EDF calls it; landed ~CCreatureDef 0x006768F0 binds this name.
//   No PDB name set lists STLport instances. Was the stand-in ?LTextTreeWalkThrough_BuildTreeArray@@YIXPAULTextTreeWalkThrough@@UNodeArg@@@Z.
// The body is stlport/fable_map.h's; the explicit instantiation emits it as its own COMDAT.
#include "stlport/fable_map.h"
#include "engine/EHeroTrainableStatType.h"
// The size pragma follows the includes, as in the landed siblings: a template member takes the state at the end of the file.
#pragma optimize("s", on)
template void std::_Rb_tree<EHeroTrainableStatType, std::pair<EHeroTrainableStatType const, float>, std::_Select1st<std::pair<EHeroTrainableStatType const, float> >, std::less<EHeroTrainableStatType>, std::allocator<std::pair<EHeroTrainableStatType const, float> > >::_M_erase(std::_Rb_tree_node<std::pair<EHeroTrainableStatType const, float> >*);
