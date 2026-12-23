// std::_Rb_tree::clear() -- STLport 4.6: when the tree holds nodes _M_erase 0x0056DE50 on the root, then the header reset and the count zeroed
// Leaf: ?clear@?$_Rb_tree@JU?$pair@$$CBJV?$vector@PAVCMenuEntry@NUISystem@@V?$allocator@PAVCMenuEntry@NUISystem@@@std@@@std@@@std@@U?$_Select1st@U?$pair@$$CBJV?$vector@PAVCMenuEntry@NUISystem@@V?$allocator@PAVCMenuEntry@NUISystem@@@std@@@std@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJV?$vector@PAVCMenuEntry@NUISystem@@V?$allocator@PAVCMenuEntry@NUISystem@@@std@@@std@@@std@@@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0056DFE0, 51 bytes.
// Type: that of the callee 0x0056DE50 (_M_erase, named in the same kit). No other clear() in Fable.exe calls this _M_erase; one clear alone is the tree's. STLport instances are
//   in no PDB name set: descriptive_names.tsv.
// Was the shared stand-in ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
namespace NUISystem { class CMenuEntry; }

template void std::_Rb_tree<long, std::pair<long const, std::vector<NUISystem::CMenuEntry*, std::allocator<NUISystem::CMenuEntry* > > >, std::_Select1st<std::pair<long const, std::vector<NUISystem::CMenuEntry*, std::allocator<NUISystem::CMenuEntry* > > > >, std::less<long >, std::allocator<std::pair<long const, std::vector<NUISystem::CMenuEntry*, std::allocator<NUISystem::CMenuEntry* > > > > >::clear();
