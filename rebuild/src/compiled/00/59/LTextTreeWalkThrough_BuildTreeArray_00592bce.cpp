// std::_Rb_tree<long, pair<const long, NUISystem::CComponent*>, ...>::_M_erase(_Rb_tree_node<value_type>* x) -- STLport 4.6 recursive subtree release of the map<long, NUISystem::CComponent*> tree: for each node erase its right subtree, free the node (the pair is trivial) and continue with its left child
// Leaf: ?_M_erase@?$_Rb_tree@JU?$pair@$$CBJPAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBJPAVCComponent@NUISystem@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJPAVCComponent@NUISystem@@@std@@@2@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBJPAVCComponent@NUISystem@@@std@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00592BCE, 45 bytes, thiscall `ret 4`, recursive (calls itself at 0x00592BE0), /Os.
// Identity: the instantiation the landed CTCQuickAccessMenu::Activate 0x00628000 emits for CTCInventory::ItemsMenuEntries /
//   AssignedIcons (Ego_r.pdb map<long,NUISystem::CComponent *,...>, retail +0x1FC / +0x208): pk_all of that object reports this
//   spelling EQ at 0x00592BCE (pick-any, 45 = 45 bytes, relocations included); the landed CTCQuickAccessMenu::GlobalUpdate 0x00625ED0
//   clears the same two maps through it. Retail calls the tree's clear 0x00593235 into it too (STLport _tree.h clear()).
// Name: STLport 4.6.2 `_Rb_tree::_M_erase` (`_tree.c`), in no PDB name set (std:: names are not carved): descriptive_names line
//   (basis: the spelling VC7.1 gives the instantiation, the leaf relocation of 0x00628000). Was the made-up free function
//   ?BuildTreeArray@@YIXPAUAutoTinyTreeWalker@@UAutoTinyTreeNodeArgument@@@Z (catalog "LTextTreeWalkThrough::BuildTreeArray", propagated).
// Callees: free 0x00BFEA14 (allocator<_Node>::deallocate).
// Model: the shared stlport/fable_map.h tree (FABLE_RETAIL_STLP_MAP), its STLport _M_erase body; the TU is /Os as retail.
#pragma optimize("s", on)
#include "stlport/fable_map.h"
namespace NUISystem { class CComponent; }
template void std::_Rb_tree<long, std::pair<const long, NUISystem::CComponent*>,
                            std::_Select1st<std::pair<const long, NUISystem::CComponent*> >, std::less<long>,
                            std::allocator<std::pair<const long, NUISystem::CComponent*> > >::_M_erase(
    std::_Rb_tree_node<std::pair<const long, NUISystem::CComponent*> >*);
