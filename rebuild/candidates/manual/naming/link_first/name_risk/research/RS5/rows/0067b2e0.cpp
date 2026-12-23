// void __thiscall std::map<enum EOpinionAttitudeType, float, struct std::less<enum EOpinionAttitudeType>, class std::allocator<struct std::pair<enum EOpinionAttitudeType const, float>>>::clear(void)
// Leaf: ?clear@?$map@W4EOpinionAttitudeType@@MU?$less@W4EOpinionAttitudeType@@@std@@V?$allocator@U?$pair@$$CBW4EOpinionAttitudeType@@M@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0067B2E0
// Name: calls the landed _M_erase of this tree at 004da360; the other clear of this tree is 004dba86 (map/set clear lies lower in 21 of 24 landed pairs).
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x004DA360 + pair order. Was ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x004DA360 has its own row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "stlport/fable_map.h"
#include "engine/EOpinionAttitudeType.h"

template void std::map<EOpinionAttitudeType, float, std::less<EOpinionAttitudeType >, std::allocator<std::pair<EOpinionAttitudeType const, float > > >::clear();
