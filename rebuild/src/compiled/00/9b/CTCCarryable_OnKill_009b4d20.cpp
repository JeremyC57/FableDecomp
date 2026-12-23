// std::_Rb_tree of std::map<unsigned long, CDefPointer<CDefClassBase> >::clear() -- STLport 4.6 _tree.h clear(): erase the tree, reset the header, zero the count
// Leaf: ?clear@?$_Rb_tree@KU?$pair@$$CBKV?$CDefPointer@VCDefClassBase@@@@@std@@U?$_Select1st@U?$pair@$$CBKV?$CDefPointer@VCDefClassBase@@@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKV?$CDefPointer@VCDefClassBase@@@@@std@@@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009B4D20; unreferenced in retail (no call, no data).
// Identity: it calls 0x009B40F0, the _M_erase of the tree of std::map<unsigned long, CDefPointer<CDefClassBase> > (landed 0x009B40F0 and map::operator[] 0x009B7BC0).
//   It is the only out-of-line clear of this tree, so it takes the tree's own clear, which the destructors and operator= use (descriptive_names.tsv
//   line, basis one-source:callee-tree).
// Was a shared stand-in name (CTCCarryable_OnKill).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY                  // 0x009B40F0
#include "engine/CDefPointer.h"
#include "stlport/fable_map.h"
class CDefClassBase;

typedef std::pair<const unsigned long, CDefPointer<CDefClassBase> > Value;
template void std::_Rb_tree<unsigned long, Value, std::_Select1st<Value>, std::less<unsigned long>, std::allocator<Value> >::clear();
