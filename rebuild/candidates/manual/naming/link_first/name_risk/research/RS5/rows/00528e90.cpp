// __thiscall std::_Rb_tree<unsigned __int64, struct std::pair<unsigned __int64 const, unsigned __int64>, struct std::_Select1st<struct std::pair<unsigned __int64 const, unsigned __int64>>, struct std::less<unsigned __int64>, class std::allocator<struct std::pair<unsigned __int64 const, unsigned __int64>>>::~_Rb_tree<unsigned __int64, struct std::pair<unsigned __int64 const, unsigned __int64>, struct std::_Select1st<struct std::pair<unsigned __int64 const, unsigned __int64>>, struct std::less<unsigned __int64>, class std::allocator<struct std::pair<unsigned __int64 const, unsigned __int64>>>(void)
// Leaf: ??1?$_Rb_tree@_KU?$pair@$$CB_K_K@std@@U?$_Select1st@U?$pair@$$CB_K_K@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_K_K@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00528E90
// Name: calls the landed _M_erase of this tree at 00527950.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x00527950 + pair order. Was ??1CRetailTree_erase00527950@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x00527950 has its own row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "stlport/fable_map.h"

template std::_Rb_tree<unsigned __int64, std::pair<unsigned __int64 const, unsigned __int64 >, std::_Select1st<std::pair<unsigned __int64 const, unsigned __int64 > >, std::less<unsigned __int64 >, std::allocator<std::pair<unsigned __int64 const, unsigned __int64 > > >::~_Rb_tree();
