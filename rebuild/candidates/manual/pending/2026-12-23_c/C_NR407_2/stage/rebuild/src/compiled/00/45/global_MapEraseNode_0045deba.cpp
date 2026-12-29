// std::_Rb_tree<EOpinionReactionType, std::pair<EOpinionReactionType const, bool>, ..>::erase(iterator) -- STLport 4.6 _tree.h: unlink one node and rebalance, free it, count it off
// Leaf: ?erase@?$_Rb_tree@W4EOpinionReactionType@@U?$pair@$$CBW4EOpinionReactionType@@_N@std@@U?$_Select1st@U?$pair@$$CBW4EOpinionReactionType@@_N@std@@@3@U?$less@W4EOpinionReactionType@@@3@V?$allocator@U?$pair@$$CBW4EOpinionReactionType@@_N@std@@@3@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@$$CBW4EOpinionReactionType@@_N@std@@U?$_Nonconst_traits@U?$pair@$$CBW4EOpinionReactionType@@_N@std@@@2@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0045DEBA, compiled for size.
// Identity (best evidence): the landed COpinionReactionMaskDef::Transfer 0x0045DE67 erases with it from ReactionEnabled, in Ego_r.pdb a map<EOpinionReactionType, bool>.
//   No PDB name set lists STLport instances. Was the stand-in ?Map_EraseNode@MapEraseState@@QAEXK@Z.
// The body is stlport/fable_map.h's; the explicit instantiation emits it as its own COMDAT.
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#include "stlport/fable_map.h"
#define FABLE_RETAIL_OPINION_REACTION_MASK_PASS29      // the enum of engine/EOpinionReactionType.h
#include "engine/EOpinionReactionType.h"
// The size pragma follows the includes, as in the landed siblings: a template member takes the state at the end of the file.
#pragma optimize("s", on)
template void std::_Rb_tree<EOpinionReactionType, std::pair<EOpinionReactionType const, bool>, std::_Select1st<std::pair<EOpinionReactionType const, bool> >, std::less<EOpinionReactionType>, std::allocator<std::pair<EOpinionReactionType const, bool> > >::erase(iterator);
