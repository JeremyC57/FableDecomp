// std::_Rb_tree<unsigned __int64, unsigned __int64, _Identity<unsigned __int64>, ..>::_M_erase(node*) -- STLport 4.6 _tree.c: free a subtree without rebalancing
// Leaf: ?_M_erase@?$_Rb_tree@_K_KU?$_Identity@_K@std@@U?$less@_K@2@V?$allocator@_K@2@@std@@AAEXPAU?$_Rb_tree_node@_K@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00824830.
// Identity: the tree of CScriptedMapBrush's ThingsToDelete / ThingsToAdd, set<unsigned __int64> (Ego_r.pdb); clear 0x00824E40 calls it.
// Was a stand-in on a local node struct (its "sibling" list is the left link, its "child" list the right one).
#include "stlport/fable_map.h"
template void std::_Rb_tree<unsigned __int64, unsigned __int64, std::_Identity<unsigned __int64>, std::less<unsigned __int64>, std::allocator<unsigned __int64> >::_M_erase(std::_Rb_tree_node<unsigned __int64>*);
