// std::_Rb_tree<signed char, signed char, std::_Identity<signed char>, std::less<signed char>, std::allocator<signed char> >::insert_unique(signed char const&) -- STLport 4.6 insert_unique (stlport/fable_map.h)
// Leaf: ?insert_unique@?$_Rb_tree@CCU?$_Identity@C@std@@U?$less@C@2@V?$allocator@C@2@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@CU?$_Nonconst_traits@C@std@@@std@@_N@2@ABC@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00514B50, oracle length 180 bytes.
// Identity: (1) the landed caller 0x004FE7F0 (CWorldMap::GetSoundThemesUsedInCurrentRegion) inserts CGameMapCell::GetSoundTheme(), a signed char, and binds this spelling; (2) FableWin.pdb lists the constructor and destructor of set<signed char> in the same object, world_map.obj.
// Model: the shared stlport/fable_map.h (STLport 4.6 _tree.h / _tree.c; FABLE_RETAIL_STLP_MAP); the explicit instantiation emits the member as
//   its own COMDAT. Replaces the generated stand-in (was _unattributed, a descriptive placeholder class).
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"

template std::pair<std::_Rb_tree_iterator<signed char, std::_Nonconst_traits<signed char> >, bool> std::_Rb_tree<signed char, signed char, std::_Identity<signed char>, std::less<signed char>, std::allocator<signed char> >::insert_unique(signed char const&);
