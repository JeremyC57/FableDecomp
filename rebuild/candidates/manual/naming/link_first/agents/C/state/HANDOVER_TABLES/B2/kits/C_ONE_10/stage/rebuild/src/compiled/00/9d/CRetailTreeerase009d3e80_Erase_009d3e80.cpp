// std::_Rb_tree::_M_erase of the map from a file name to entry indices -- frees a subtree without rebalancing
// Leaf: ?_M_erase@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@V?$CArray@K@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@V?$CArray@K@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@V?$CArray@K@@@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@V?$CArray@K@@@std@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009D3E80, 78 bytes, `__fastcall`, `ret 4`, self-recursive.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#include "engine/CArray.h"
#include "fable_string.h"
#include "stlport/fable_map.h"
typedef std::pair<const CCharString, CArray<unsigned long> > TEntry;
typedef std::_Rb_tree<CCharString, TEntry, std::_Select1st<TEntry>, std::less<CCharString >, std::allocator<TEntry> > TTree;
template void TTree::_M_erase(std::_Rb_tree_node<TEntry>*);
