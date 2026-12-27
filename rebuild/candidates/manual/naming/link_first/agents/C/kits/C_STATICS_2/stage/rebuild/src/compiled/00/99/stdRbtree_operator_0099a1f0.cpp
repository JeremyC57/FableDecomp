// std::set<char>: operator=(const _Rb_tree& other) -- replaces the content by a copy
// Leaf: ??4?$_Rb_tree@DDU?$_Identity@D@std@@U?$less@D@2@V?$allocator@D@2@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0099A1F0, 178 bytes.
// Name: STLport 4.6; the set is CAFile::DebugReadOnlyDrives 0x013BCA04 (Ego_r.pdb and FableWin.pdb name the variable; Ego_r.pdb and FableWin.pdb and Ego_d.pdb ?SetDebugUseReadOnlyDrives@CAFile@@SIXPBV?$set@DU?$less@D@std@@V?$allocator@D@2@@std@@@Z gives the type).
// Evidence: called at 0x00999968, where 0x013BCA04 is the target.
// Model: the shared stlport/fable_map.h; the explicit instantiation makes the compiler write this one member.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_ASSIGN_BODY
#include "stlport/fable_map.h"

template std::_Rb_tree<char, char, std::_Identity<char>, std::less<char>, std::allocator<char> >& std::_Rb_tree<char, char, std::_Identity<char>, std::less<char>, std::allocator<char> >::operator=(const std::_Rb_tree<char, char, std::_Identity<char>, std::less<char>, std::allocator<char> >& other);
