// std::_Rb_tree::clear of the map from two names to a count -- the nodes go through _M_erase, then the header points to itself
// Leaf: ?clear@?$_Rb_tree@U?$pair@VCCharString@@V1@@std@@U?$pair@$$CBU?$pair@VCCharString@@V1@@std@@V?$CInitialisedValue@K$0A@@?A0x62dac66a@@@2@U?$_Select1st@U?$pair@$$CBU?$pair@VCCharString@@V1@@std@@V?$CInitialisedValue@K$0A@@?A0x62dac66a@@@std@@@2@U?$less@U?$pair@VCCharString@@V1@@std@@@2@V?$allocator@U?$pair@$$CBU?$pair@VCCharString@@V1@@std@@V?$CInitialisedValue@K$0A@@?A0x62dac66a@@@std@@@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0098D320.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CInitialisedValue.h"
typedef std::pair<const std::pair<CCharString, CCharString>, CInitialisedValue<unsigned long, 0> > TEntry;
typedef std::_Rb_tree<std::pair<CCharString, CCharString>, TEntry, std::_Select1st<TEntry>, std::less<std::pair<CCharString, CCharString> >, std::allocator<TEntry> > TTree;
template void TTree::clear();
