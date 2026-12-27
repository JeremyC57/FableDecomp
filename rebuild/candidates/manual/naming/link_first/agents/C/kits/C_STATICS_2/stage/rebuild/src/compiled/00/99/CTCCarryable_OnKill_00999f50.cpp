// std::set<char>: clear() -- frees all nodes and resets the header
// Leaf: ?clear@?$_Rb_tree@DDU?$_Identity@D@std@@U?$less@D@2@V?$allocator@D@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00999F50, 51 bytes.
// Name: STLport 4.6; the set is CAFile::DebugReadOnlyDrives 0x013BCA04 (Ego_r.pdb and FableWin.pdb name the variable; Ego_r.pdb and FableWin.pdb and Ego_d.pdb ?SetDebugUseReadOnlyDrives@CAFile@@SIXPBV?$set@DU?$less@D@std@@V?$allocator@D@2@@std@@@Z gives the type).
// Model: the shared stlport/fable_map.h; the explicit instantiation makes the compiler write this one member.
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"

template void std::_Rb_tree<char, char, std::_Identity<char>, std::less<char>, std::allocator<char> >::clear();
