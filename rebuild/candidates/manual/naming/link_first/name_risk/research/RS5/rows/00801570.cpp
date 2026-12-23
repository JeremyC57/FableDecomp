// void __thiscall std::map<enum EIdleStateGroup, class CAIStateGroupBase *, struct std::less<enum EIdleStateGroup>, class std::allocator<struct std::pair<enum EIdleStateGroup const, class CAIStateGroupBase *>>>::clear(void)
// Leaf: ?clear@?$map@W4EIdleStateGroup@@PAVCAIStateGroupBase@@U?$less@W4EIdleStateGroup@@@std@@V?$allocator@U?$pair@$$CBW4EIdleStateGroup@@PAVCAIStateGroupBase@@@std@@@4@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00801570
// Name: calls the landed _M_erase of this tree at 004da468; the other clear of this tree is 004dbc3a (map/set clear lies lower in 21 of 24 landed pairs).
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x004DA468 + pair order. Was ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x004DA468 has its own row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "stlport/fable_map.h"
enum EIdleStateGroup;
class CAIStateGroupBase;

template void std::map<EIdleStateGroup, CAIStateGroupBase*, std::less<EIdleStateGroup >, std::allocator<std::pair<EIdleStateGroup const, CAIStateGroupBase* > > >::clear();
