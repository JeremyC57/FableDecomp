// __thiscall std::_Rb_tree<class CThing *, struct std::pair<class CThing *const, float>, struct std::_Select1st<struct std::pair<class CThing *const, float>>, struct std::less<class CThing *>, class std::allocator<struct std::pair<class CThing *const, float>>>::~_Rb_tree<class CThing *, struct std::pair<class CThing *const, float>, struct std::_Select1st<struct std::pair<class CThing *const, float>>, struct std::less<class CThing *>, class std::allocator<struct std::pair<class CThing *const, float>>>(void)
// Leaf: ??1?$_Rb_tree@PAVCThing@@U?$pair@QAVCThing@@M@std@@U?$_Select1st@U?$pair@QAVCThing@@M@std@@@3@U?$less@PAVCThing@@@3@V?$allocator@U?$pair@QAVCThing@@M@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007E99A0
// Name: calls the landed _M_erase of this tree at 007e8fe0.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x007E8FE0 + pair order. Was ??1CRetailTree_erase007e8fe0@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x007E8FE0 has its own row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
class CThing;

template std::_Rb_tree<CThing*, std::pair<CThing* const, float >, std::_Select1st<std::pair<CThing* const, float > >, std::less<CThing* >, std::allocator<std::pair<CThing* const, float > > >::~_Rb_tree();
