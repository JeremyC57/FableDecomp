// __thiscall std::_Rb_tree<long, struct std::pair<long const, class std::vector<class NUISystem::CMenuEntry *, class std::allocator<class NUISystem::CMenuEntry *>>>, struct std::_Select1st<struct std::pair<long const, class std::vector<class NUISystem::CMenuEntry *, class std::allocator<class NUISystem::CMenuEntry *>>>>, struct std::less<long>, class std::allocator<struct std::pair<long const, class std::vector<class NUISystem::CMenuEntry *, class std::allocator<class NUISystem::CMenuEntry *>>>>>::~_Rb_tree<long, struct std::pair<long const, class std::vector<class NUISystem::CMenuEntry *, class std::allocator<class NUISystem::CMenuEntry *>>>, struct std::_Select1st<struct std::pair<long const, class std::vector<class NUISystem::CMenuEntry *, class std::allocator<class NUISystem::CMenuEntry *>>>>, struct std::less<long>, class std::allocator<struct std::pair<long const, class std::vector<class NUISystem::CMenuEntry *, class std::allocator<class NUISystem::CMenuEntry *>>>>>(void)
// Leaf: ??1?$_Rb_tree@JU?$pair@$$CBJV?$vector@PAVCMenuEntry@NUISystem@@V?$allocator@PAVCMenuEntry@NUISystem@@@std@@@std@@@std@@U?$_Select1st@U?$pair@$$CBJV?$vector@PAVCMenuEntry@NUISystem@@V?$allocator@PAVCMenuEntry@NUISystem@@@std@@@std@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJV?$vector@PAVCMenuEntry@NUISystem@@V?$allocator@PAVCMenuEntry@NUISystem@@@std@@@std@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0056E450
// Name: the landed map<long,vector<CMenuEntry*>> constructor 0056e4a0 lies between its rows.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x0056DE50 + pair order. Was ??1CRetailTree_erase0056de50@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x0056DE50 has its own row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
namespace NUISystem { class CMenuEntry; }

template std::_Rb_tree<long, std::pair<long const, std::vector<NUISystem::CMenuEntry*, std::allocator<NUISystem::CMenuEntry* > > >, std::_Select1st<std::pair<long const, std::vector<NUISystem::CMenuEntry*, std::allocator<NUISystem::CMenuEntry* > > > >, std::less<long >, std::allocator<std::pair<long const, std::vector<NUISystem::CMenuEntry*, std::allocator<NUISystem::CMenuEntry* > > > > >::~_Rb_tree();
