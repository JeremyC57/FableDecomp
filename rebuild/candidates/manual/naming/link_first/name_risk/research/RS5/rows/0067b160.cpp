// void __thiscall std::map<enum EOpinionReactionType, bool, struct std::less<enum EOpinionReactionType>, class std::allocator<struct std::pair<enum EOpinionReactionType const, bool>>>::clear(void)
// Leaf: ?clear@?$map@W4EOpinionReactionType@@_NU?$less@W4EOpinionReactionType@@@std@@V?$allocator@U?$pair@$$CBW4EOpinionReactionType@@_N@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0067B160
// Name: calls the landed _M_erase of this tree at 004507fb; the other clear of this tree is 0045110c (map/set clear lies lower in 21 of 24 landed pairs).
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x004507FB + pair order. Was ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x004507FB has its own row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_ASSIGN_BODY
#include "stlport/fable_map.h"
#define FABLE_RETAIL_OPINION_FILTER_PASS27
#include "engine/EOpinionReactionType.h"

template void std::map<EOpinionReactionType, bool, std::less<EOpinionReactionType >, std::allocator<std::pair<EOpinionReactionType const, bool > > >::clear();
