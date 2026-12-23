// void __thiscall std::set<unsigned __int64, struct std::less<unsigned __int64>, class std::allocator<unsigned __int64>>::clear(void)
// Leaf: ?clear@?$set@_KU?$less@_K@std@@V?$allocator@_K@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0082F310
// Name: calls the landed _M_erase of this tree at 00824830; the other clear of this tree is 00824e40 (map/set clear lies lower in 21 of 24 landed pairs).
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x00824830 + pair order. Was ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x00824830 has its own row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_NOINLINE
#include "fable_compiler.h"
#include "stlport/fable_map.h"

template void std::set<unsigned __int64, std::less<unsigned __int64 >, std::allocator<unsigned __int64 > >::clear();
