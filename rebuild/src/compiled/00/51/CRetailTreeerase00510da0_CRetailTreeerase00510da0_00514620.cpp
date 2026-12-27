// std::set<signed char>: the destructor of the tree -- frees all nodes and the header
// Leaf: ??1?$_Rb_tree@CCU?$_Identity@C@std@@U?$less@C@2@V?$allocator@C@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00514620, 66 bytes.
// Name: STLport 4.6; the set is the local variable of CWorldMap::GetSoundThemesUsedInCurrentRegion 0x004FE7F0. FableWin.pdb and Ego_d.pdb list ?GetSoundTheme@CGameMapCell@@QBECXZ (a signed char) and std::set<signed char>.
// Tree or set: 0x005159E0 has the same bytes. 0x005145E0, directly in front of this function, returns with `ret 8`: the constructor _Rb_tree(const less&, const allocator&).
// Model: the shared stlport/fable_map.h; the explicit instantiation makes the compiler write this one member.
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"

template std::_Rb_tree<signed char, signed char, std::_Identity<signed char>, std::less<signed char>, std::allocator<signed char> >::~_Rb_tree();
