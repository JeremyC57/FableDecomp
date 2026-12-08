// std::_Rb_tree<long, long, _Identity<long>, less<long>, allocator<long> >::_M_erase(_Rb_tree_node<long>* x) -- STLport 4.6 recursive subtree release of the set<long> tree: for each node erase its right subtree, free the node (the long is trivial) and continue with its left child
// Leaf: ?_M_erase@?$_Rb_tree@JJU?$_Identity@J@std@@U?$less@J@2@V?$allocator@J@2@@std@@AAEXPAU?$_Rb_tree_node@J@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004A9CB0, 51 bytes, thiscall `ret 4`, recursive (calls itself at 0x004A9CC6), /O2.
// Identity: the set<long> tree's _M_erase. Every landed caller that compiles the shared STLport set<long> / _Rb_tree<long> emits or calls
//   this spelling at 0x004A9CB0 (the table binds it here, witness 0x00519100; the mapdesc family 0x00512CE0 / 0x00517850 / 0x0051AC70 /
//   0x0051D240, the CTCInventoryMap / CTCInventoryQuests set<long> users and 0x00834530 / 0x00ACA830 emit it EQ here), and the J tree
//   destructor 0x004AC140 calls it. Ego_r / FableWin carry set<long> members (CTCVillage::PlayersCrimes, CTCWife, CThingMapManager::
//   ActiveGameMaps, CTCCameraPointScriptedSpline::ValidAnimList). 51 bytes is the /O2 body (the /Os copy is 45, row 0x004507A1's note).
// Name: STLport 4.6.2 `_Rb_tree::_M_erase` (`_tree.c`), private (AAE) as in stlport/fable_map.h; std:: names are in no PDB name set (no
//   _Rb_tree spelling in Ego_r / FableWin / Ego_d), so it takes the repo's STLport spelling (EXTRA_RULES 2026-11-20; tracks agree_std).
//   Was the made-up ?FreeTree_CTreeOwner_004a9cb0@CTreeOwner_004a9cb0@@QAEXPAUSNode@@@Z (manifest "LTextTreeWalkThrough::BuildTreeArray",
//   propagated).
// Callees: free 0x00BFEA14 (allocator<_Node>::deallocate).
// Model: the shared stlport/fable_map.h tree, its STLport _M_erase body (explicit instantiation).
#include "stlport/fable_map.h"
template void std::_Rb_tree<long, long, std::_Identity<long>, std::less<long>, std::allocator<long> >::_M_erase(std::_Rb_tree_node<long>*);
