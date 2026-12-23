// void __thiscall std::_Rb_tree<long, long, struct std::_Identity<long>, struct std::less<long>, class std::allocator<long>>::clear(void)
// Leaf: ?clear@?$_Rb_tree@JJU?$_Identity@J@std@@U?$less@J@2@V?$allocator@J@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00638E50
// Name: calls the landed _M_erase of this tree at 004a9cb0.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x004A9CB0 + pair order. Was ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x004A9CB0 has its own row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "stlport/fable_map.h"

template void std::_Rb_tree<long, long, std::_Identity<long >, std::less<long >, std::allocator<long > >::clear();
