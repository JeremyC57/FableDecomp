// std::_Rb_tree<long, pair<const long, CCharString>, ...>::_M_erase(node) -- STLport 4.6: free the subtree under node without rebalancing
// Leaf: ?_M_erase@?$_Rb_tree@JU?$pair@$$CBJVCCharString@@@std@@U?$_Select1st@U?$pair@$$CBJVCCharString@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCCharString@@@std@@@2@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBJVCCharString@@@std@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00451B4B, 55 bytes, size TU.
// Identity: ~CProfileManager 0x009F9020 (IDToProfileName) and ~CCreatureActionBase 0x00693EF0 (CutSceneEvents) call it on a map<long, CCharString> (Ego_r.pdb members), and so does
//   the tree's clear 0x00453607. The map<int, CCharString> tree of RunCutsceneMacro 0x00CBFB7D has its own instance, 0x00CD29F0.
// Callees: itself (right subtree), the pair's scalar deleting destructor 0x004509D9 with 0, free 0x00BFEA14.
// Form: explicit instantiation of the shared stlport/fable_map.h template.
#include "stlport/fable_map.h"
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
// the size pragma follows the includes (GOTCHAS 624, sheet TREE_ITER_NE): template members take the state at end of file, inline members of the headers stay speed
#pragma optimize("s", on)
template void std::_Rb_tree<long, std::pair<long const, CCharString>, std::_Select1st<std::pair<long const, CCharString> >, std::less<long>, std::allocator<std::pair<long const, CCharString> > >::_M_erase(std::_Rb_tree_node<std::pair<long const, CCharString> >*);
