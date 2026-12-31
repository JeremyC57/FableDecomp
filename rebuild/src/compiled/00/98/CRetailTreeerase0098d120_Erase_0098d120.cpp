// std::_Rb_tree::_M_erase of the map from two names to a count -- frees a subtree without rebalancing
// Leaf: ?_M_erase@?$_Rb_tree@U?$pair@VCCharString@@V1@@std@@U?$pair@$$CBU?$pair@VCCharString@@V1@@std@@V?$CInitialisedValue@K$0A@@?A0x681af334@@@2@U?$_Select1st@U?$pair@$$CBU?$pair@VCCharString@@V1@@std@@V?$CInitialisedValue@K$0A@@?A0x681af334@@@std@@@2@U?$less@U?$pair@VCCharString@@V1@@std@@@2@V?$allocator@U?$pair@$$CBU?$pair@VCCharString@@V1@@std@@V?$CInitialisedValue@K$0A@@?A0x681af334@@@std@@@2@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBU?$pair@VCCharString@@V1@@std@@V?$CInitialisedValue@K$0A@@?A0x681af334@@@std@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0098D120, 70 bytes, `__fastcall`, `ret 4`, self-recursive.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CInitialisedValue.h"
typedef std::pair<const std::pair<CCharString, CCharString>, CInitialisedValue<unsigned long, 0> > TEntry;
typedef std::_Rb_tree<std::pair<CCharString, CCharString>, TEntry, std::_Select1st<TEntry>, std::less<std::pair<CCharString, CCharString> >, std::allocator<TEntry> > TTree;
template void TTree::_M_erase(std::_Rb_tree_node<TEntry>*);
