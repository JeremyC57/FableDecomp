// __thiscall std::map<class CThing *, float, struct std::less<class CThing *>, class std::allocator<struct std::pair<class CThing *const, float>>>::~map<class CThing *, float, struct std::less<class CThing *>, class std::allocator<struct std::pair<class CThing *const, float>>>(void)
// Leaf: ??1?$map@PAVCThing@@MU?$less@PAVCThing@@@std@@V?$allocator@U?$pair@QAVCThing@@M@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007E9D00
// Name: calls the landed _M_erase of this tree at 007e8fe0.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x007E8FE0 + pair order. Was ??1CRetailTree_erase007e8fe0@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x007E8FE0 has its own row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
class CThing;

template std::map<CThing*, float, std::less<CThing* >, std::allocator<std::pair<CThing* const, float > > >::~map();
