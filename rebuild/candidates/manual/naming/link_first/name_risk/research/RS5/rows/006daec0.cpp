// void __thiscall std::map<long, class CDefString, struct std::less<long>, class std::allocator<struct std::pair<long const, class CDefString>>>::clear(void)
// Leaf: ?clear@?$map@JVCDefString@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCDefString@@@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006DAEC0
// Name: calls the landed _M_erase of this tree at 004da27f; the other clear of this tree is 004db88a (map/set clear lies lower in 21 of 24 landed pairs).
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x004DA27F + pair order. Was ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x004DA27F has its own row.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CDefString.h"

template void std::map<long, CDefString, std::less<long >, std::allocator<std::pair<long const, CDefString > > >::clear();
