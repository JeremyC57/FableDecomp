// __thiscall std::_Rb_tree<long, struct std::pair<long const, class CRegion>, struct std::_Select1st<struct std::pair<long const, class CRegion>>, struct std::less<long>, class std::allocator<struct std::pair<long const, class CRegion>>>::~_Rb_tree<long, struct std::pair<long const, class CRegion>, struct std::_Select1st<struct std::pair<long const, class CRegion>>, struct std::less<long>, class std::allocator<struct std::pair<long const, class CRegion>>>(void)
// Leaf: ??1?$_Rb_tree@JU?$pair@$$CBJVCRegion@@@std@@U?$_Select1st@U?$pair@$$CBJVCRegion@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCRegion@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00619D00
// Name: calls the landed _M_erase of this tree at 006196d0.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x006196D0 + pair order. Was ??1CRetailTree_erase006196d0@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x006196D0 has its own row.
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE
#include "stlport/fable_map.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CREGION
#include "engine/CRegion.h"

template std::_Rb_tree<long, std::pair<long const, CRegion >, std::_Select1st<std::pair<long const, CRegion > >, std::less<long >, std::allocator<std::pair<long const, CRegion > > >::~_Rb_tree();
