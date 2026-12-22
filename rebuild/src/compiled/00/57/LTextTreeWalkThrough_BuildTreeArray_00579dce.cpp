// std::_Rb_tree<EHeroAbility, pair<EHeroAbility const, SExpSpendUndo> >::_M_erase(node) -- STLport 4.6: erase a subtree without rebalancing (recurse right, destroy and free the node, go left)
// Leaf: ?_M_erase@?$_Rb_tree@W4EHeroAbility@@U?$pair@$$CBW4EHeroAbility@@USExpSpendUndo@@@std@@U?$_Select1st@U?$pair@$$CBW4EHeroAbility@@USExpSpendUndo@@@std@@@3@U?$less@W4EHeroAbility@@@3@V?$allocator@U?$pair@$$CBW4EHeroAbility@@USExpSpendUndo@@@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBW4EHeroAbility@@USExpSpendUndo@@@std@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00579DCE, 55 bytes, compiled for size.
// Identity (best evidence, one source): the clear() 0x00579ECC calls it; landed 0x0057846F binds this tree's destructor 0x00579FC1; CTCInventoryExperience::UndoableAbilityBuys (Ego_r.pdb).
//   No PDB name set lists STLport instances. Was the stand-in ?BuildTreeArray@LTextTreeWalkThrough@@QAEXPAUCTextTreeNode@@@Z.
// The body is stlport/fable_map.h's; the explicit instantiation emits it as its own COMDAT.
#include "stlport/fable_map.h"
#define FABLE_RETAIL_SEXPSPENDUNDO_ONLY
#include "engine/EHeroAbility.h"
#include "engine/CTCInventoryExperience.h"
// The size pragma follows the includes, as in the landed siblings: a template member takes the state at the end of the file.
#pragma optimize("s", on)
template void std::_Rb_tree<EHeroAbility, std::pair<EHeroAbility const, SExpSpendUndo>, std::_Select1st<std::pair<EHeroAbility const, SExpSpendUndo> >, std::less<EHeroAbility>, std::allocator<std::pair<EHeroAbility const, SExpSpendUndo> > >::_M_erase(std::_Rb_tree_node<std::pair<EHeroAbility const, SExpSpendUndo> >*);
