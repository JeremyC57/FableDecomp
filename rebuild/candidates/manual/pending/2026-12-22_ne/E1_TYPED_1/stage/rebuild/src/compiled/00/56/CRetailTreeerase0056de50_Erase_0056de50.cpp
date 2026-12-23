// std::_Rb_tree::_M_erase(node) -- STLport 4.6: erase a subtree without rebalancing: recurse right, destroy the value, free the node, continue left
// Leaf: ?_M_erase@?$_Rb_tree@JU?$pair@$$CBJV?$vector@PAVCMenuEntry@NUISystem@@V?$allocator@PAVCMenuEntry@NUISystem@@@std@@@std@@@std@@U?$_Select1st@U?$pair@$$CBJV?$vector@PAVCMenuEntry@NUISystem@@V?$allocator@PAVCMenuEntry@NUISystem@@@std@@@std@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJV?$vector@PAVCMenuEntry@NUISystem@@V?$allocator@PAVCMenuEntry@NUISystem@@@std@@@std@@@std@@@2@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBJV?$vector@PAVCMenuEntry@NUISystem@@V?$allocator@PAVCMenuEntry@NUISystem@@@std@@@std@@@std@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0056DE50, 67 bytes, recursive.
// Type: CTCBoastUI::Activate 0x0056AD40 has a local map<long, vector<CMenuEntry*> >: its constructor is the landed 0x0056E4A0, its destructor
//   0x0056E4E0 calls this address. FableWin.pdb has that destructor in tc_boast_ui.obj. _Rb_tree instances are in no PDB name set:
//   descriptive_names.tsv.
// Was the stand-in ?Erase@CRetailTree_erase0056de50@@QAEXPAUnode@1@@Z.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
namespace NUISystem { class CMenuEntry; }

template void std::_Rb_tree<long, std::pair<long const, std::vector<NUISystem::CMenuEntry*, std::allocator<NUISystem::CMenuEntry* > > >, std::_Select1st<std::pair<long const, std::vector<NUISystem::CMenuEntry*, std::allocator<NUISystem::CMenuEntry* > > > >, std::less<long >, std::allocator<std::pair<long const, std::vector<NUISystem::CMenuEntry*, std::allocator<NUISystem::CMenuEntry* > > > > >::_M_erase(std::_Rb_tree_node<std::pair<long const, std::vector<NUISystem::CMenuEntry*, std::allocator<NUISystem::CMenuEntry* > > > >*);
