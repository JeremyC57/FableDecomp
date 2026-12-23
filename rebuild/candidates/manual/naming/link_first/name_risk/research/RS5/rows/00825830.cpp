// __thiscall std::_Rb_tree<unsigned __int64, unsigned __int64, struct std::_Identity<unsigned __int64>, struct std::less<unsigned __int64>, class std::allocator<unsigned __int64>>::~_Rb_tree<unsigned __int64, unsigned __int64, struct std::_Identity<unsigned __int64>, struct std::less<unsigned __int64>, class std::allocator<unsigned __int64>>(void)
// Leaf: ??1?$_Rb_tree@_K_KU?$_Identity@_K@std@@U?$less@_K@2@V?$allocator@_K@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00825830
// Name: calls the landed _M_erase of this tree at 00824830.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x00824830 + pair order. Was ??1CRetailTree_erase00824830@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x00824830 has its own row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_compiler.h"
#include "stlport/fable_map.h"

template std::_Rb_tree<unsigned __int64, unsigned __int64, std::_Identity<unsigned __int64 >, std::less<unsigned __int64 >, std::allocator<unsigned __int64 > >::~_Rb_tree();
