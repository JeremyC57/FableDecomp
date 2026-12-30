// std::_Rb_tree::clear of the map from a file name to entry indices -- the nodes go through _M_erase, then the header points to itself
// Leaf: ?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@V?$CArray@K@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@V?$CArray@K@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@V?$CArray@K@@@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D4070.
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#include "engine/CArray.h"
#include "fable_string.h"
#include "stlport/fable_map.h"
typedef std::pair<const CCharString, CArray<unsigned long> > TEntry;
typedef std::_Rb_tree<CCharString, TEntry, std::_Select1st<TEntry>, std::less<CCharString >, std::allocator<TEntry> > TTree;
template void TTree::clear();
