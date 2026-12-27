// std::set<signed char>: _M_erase(_Rb_tree_node<signed char>* x) -- frees a subtree without rebalancing
// Leaf: ?_M_erase@?$_Rb_tree@DDU?$_Identity@D@std@@U?$less@D@2@V?$allocator@D@2@@std@@AAEXPAU?$_Rb_tree_node@D@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00510DA0, 51 bytes.
// Name: STLport 4.6; the set is CAFile::DebugReadOnlyDrives 0x013BCA04 (Ego_r.pdb and FableWin.pdb name the variable; Ego_r.pdb and FableWin.pdb and Ego_d.pdb ?SetDebugUseReadOnlyDrives@CAFile@@SIXPBV?$set@DU?$less@D@std@@V?$allocator@D@2@@std@@@Z gives the type).
// Model: the shared stlport/fable_map.h; the explicit instantiation makes the compiler write this one member.
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"

template void std::_Rb_tree<signed char, signed char, std::_Identity<signed char>, std::less<signed char>, std::allocator<signed char> >::_M_erase(std::_Rb_tree_node<signed char>* x);
