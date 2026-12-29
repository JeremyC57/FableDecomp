// public: void __thiscall std::_Rb_tree< std::pair<void *const, float>, std::_Select1st<std::pair<void *const, float>>, std::less<void *>, std::allocator<std::pair<void *const, float>>>::erase(std::_Rb_tree_iterator<std::pair<void *const, float>, std::_Nonconst_traits<std::pair<void *const, float>>>)
// Leaf: ?erase@?$_Rb_tree@PAXU?$pair@QAXM@std@@U?$_Select1st@U?$pair@QAXM@std@@@2@U?$less@PAX@2@V?$allocator@U?$pair@QAXM@std@@@2@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@QAXM@std@@U?$_Nonconst_traits@U?$pair@QAXM@std@@@2@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0057FE82.
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
template void std::_Rb_tree<void *, std::pair<void *const, float>, std::_Select1st<std::pair<void *const, float> >, std::less<void *>, std::allocator<std::pair<void *const, float> > >::erase(std::_Rb_tree_iterator<std::pair<void *const, float>, std::_Nonconst_traits<std::pair<void *const, float> > >);
