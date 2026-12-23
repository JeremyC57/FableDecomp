// __thiscall std::_Rb_tree<long, struct std::pair<long const, class CCountedPointer<class CTexture>>, struct std::_Select1st<struct std::pair<long const, class CCountedPointer<class CTexture>>>, struct std::less<long>, class std::allocator<struct std::pair<long const, class CCountedPointer<class CTexture>>>>::~_Rb_tree<long, struct std::pair<long const, class CCountedPointer<class CTexture>>, struct std::_Select1st<struct std::pair<long const, class CCountedPointer<class CTexture>>>, struct std::less<long>, class std::allocator<struct std::pair<long const, class CCountedPointer<class CTexture>>>>(void)
// Leaf: ??1?$_Rb_tree@JU?$pair@$$CBJV?$CCountedPointer@VCTexture@@@@@std@@U?$_Select1st@U?$pair@$$CBJV?$CCountedPointer@VCTexture@@@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCTexture@@@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005689C0
// Name: calls the landed _M_erase of this tree at 00567980.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x00567980 + pair order. Was ??1CRetailTree_erase00567980@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x00567980 has its own row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE
#include "stlport/fable_map.h"
#include "engine/CCountedPointer.h"
class CTexture;

template std::_Rb_tree<long, std::pair<long const, CCountedPointer<CTexture > >, std::_Select1st<std::pair<long const, CCountedPointer<CTexture > > >, std::less<long >, std::allocator<std::pair<long const, CCountedPointer<CTexture > > > >::~_Rb_tree();
