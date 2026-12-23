// void __thiscall std::_Rb_tree<enum NUISystem::EEvent, enum NUISystem::EEvent, struct std::_Identity<enum NUISystem::EEvent>, struct std::less<enum NUISystem::EEvent>, class std::allocator<enum NUISystem::EEvent>>::clear(void)
// Leaf: ?clear@?$_Rb_tree@W4EEvent@NUISystem@@W412@U?$_Identity@W4EEvent@NUISystem@@@std@@U?$less@W4EEvent@NUISystem@@@4@V?$allocator@W4EEvent@NUISystem@@@4@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0052DFD0
// Name: calls the landed _M_erase of this tree at 0052dca0; the other clear of this tree is 0052dfd0 (map/set clear lies lower in 21 of 24 landed pairs).
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x0052DCA0 + pair order. Was ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x0052DCA0 has its own row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY
#include "stlport/fable_map.h"
#include "engine/NUISystem_enums.h"

template void std::_Rb_tree<NUISystem::EEvent, NUISystem::EEvent, std::_Identity<NUISystem::EEvent >, std::less<NUISystem::EEvent >, std::allocator<NUISystem::EEvent > >::clear();
