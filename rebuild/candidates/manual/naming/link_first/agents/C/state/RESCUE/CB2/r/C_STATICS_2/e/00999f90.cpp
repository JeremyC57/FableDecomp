// std::set<char>: _Rb_tree_base(const allocator<char>&) -- allocates the header node
// Leaf: ??0?$_Rb_tree_base@DV?$allocator@D@std@@@std@@QAE@ABV?$allocator@D@1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00999F90, 27 bytes.
// Name: STLport 4.6; the set is CAFile::DebugReadOnlyDrives 0x013BCA04 (Ego_r.pdb and FableWin.pdb name the variable; Ego_r.pdb and FableWin.pdb and Ego_d.pdb ?SetDebugUseReadOnlyDrives@CAFile@@SIXPBV?$set@DU?$less@D@std@@V?$allocator@D@2@@std@@@Z gives the type).
// Model: the shared stlport/fable_map.h; the explicit instantiation makes the compiler write this one member.
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"

template class std::_Rb_tree_base<char, std::allocator<char> >;
