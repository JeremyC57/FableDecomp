// std::set<signed char>: _M_erase(_Rb_tree_node<signed char>* x) -- frees a subtree without rebalancing
// Leaf: ?_M_erase@?$_Rb_tree@CCU?$_Identity@C@std@@U?$less@C@2@V?$allocator@C@2@@std@@AAEXPAU?$_Rb_tree_node@C@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00510DA0, 51 bytes.
// Name: STLport 4.6; the set is the local variable of CWorldMap::GetSoundThemesUsedInCurrentRegion 0x004FE7F0. FableWin.pdb and Ego_d.pdb list ?GetSoundTheme@CGameMapCell@@QBECXZ (a signed char) and std::set<signed char>.
// Model: the shared stlport/fable_map.h; the explicit instantiation makes the compiler write this one member.
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"

template void std::_Rb_tree<signed char, signed char, std::_Identity<signed char>, std::less<signed char>, std::allocator<signed char> >::_M_erase(std::_Rb_tree_node<signed char>* x);
