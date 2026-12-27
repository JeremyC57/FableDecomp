// std::set<char>: _M_copy(_Rb_tree_node<char>* x, _Rb_tree_node<char>* p) -- copies a subtree
// Leaf: ?_M_copy@?$_Rb_tree@DDU?$_Identity@D@std@@U?$less@D@2@V?$allocator@D@2@@std@@AAEPAU?$_Rb_tree_node@D@2@PAU32@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0099A140, 169 bytes.
// Name: STLport 4.6; the set is CAFile::DebugReadOnlyDrives 0x013BCA04 (Ego_r.pdb and FableWin.pdb name the variable; Ego_r.pdb and FableWin.pdb and Ego_d.pdb ?SetDebugUseReadOnlyDrives@CAFile@@SIXPBV?$set@DU?$less@D@std@@V?$allocator@D@2@@std@@@Z gives the type).
// Evidence: called by operator= 0x0099A1F0.
// Model: the shared stlport/fable_map.h; the explicit instantiation makes the compiler write this one member.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MCOPY_BODY
#include "stlport/fable_map.h"

template std::_Rb_tree_node<char>* std::_Rb_tree<char, char, std::_Identity<char>, std::less<char>, std::allocator<char> >::_M_copy(std::_Rb_tree_node<char>* x, std::_Rb_tree_node<char>* p);
