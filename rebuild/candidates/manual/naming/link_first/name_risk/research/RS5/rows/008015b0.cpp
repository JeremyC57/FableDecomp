// void __thiscall std::map<enum EIdleStateGroup, long, struct std::less<enum EIdleStateGroup>, class std::allocator<struct std::pair<enum EIdleStateGroup const, long>>>::clear(void)
// Leaf: ?clear@?$map@W4EIdleStateGroup@@JU?$less@W4EIdleStateGroup@@@std@@V?$allocator@U?$pair@$$CBW4EIdleStateGroup@@J@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008015B0
// Name: calls the landed _M_erase of this tree at 004da43b; the other clear of this tree is 004dbbed (map/set clear lies lower in 21 of 24 landed pairs).
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x004DA43B + pair order. Was ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x004DA43B has its own row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "stlport/fable_map.h"
enum EIdleStateGroup;

template void std::map<EIdleStateGroup, long, std::less<EIdleStateGroup >, std::allocator<std::pair<EIdleStateGroup const, long > > >::clear();
