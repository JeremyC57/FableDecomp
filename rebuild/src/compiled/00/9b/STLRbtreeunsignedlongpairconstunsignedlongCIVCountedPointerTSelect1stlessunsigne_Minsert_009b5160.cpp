// Leaf: ?_M_insert@?$_Rb_tree@KU?$pair@$$CBKV?$CDefPointer@VCDefClassBase@@@@@std@@U?$_Select1st@U?$pair@$$CBKV?$CDefPointer@VCDefClassBase@@@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKV?$CDefPointer@VCDefClassBase@@@@@std@@@2@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBKV?$CDefPointer@VCDefClassBase@@@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKV?$CDefPointer@VCDefClassBase@@@@@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBKV?$CDefPointer@VCDefClassBase@@@@@2@0@Z
// std::_Rb_tree<unsigned long, pair<const unsigned long, CDefPointer<CDefClassBase> >, _Select1st<...>, less<unsigned long> >::_M_insert(_Rb_tree_node_base* x, _Rb_tree_node_base* y, const value_type& v, _Rb_tree_node_base* w) -- map<unsigned long, CIVCountedPointer> node insert: create a node for v (taking a reference), link it left or right of y, fix root/leftmost/rightmost, rebalance, count, return the iterator
// Retail: Fable.exe (TLC, VC7.1) @ 0x009B5160, 205 bytes, thiscall `ret 14h` (the hidden iterator result pointer first).
// Catalog name "RBTree_Insert" (descriptive). Callers: insert_unique 0x009B5230 (0x009B5283 / 0x009B52BB) and the hinted
// insert_unique sites 0x009B65DB..0x009B6711.
// Callees: malloc @ 0x00BFEA0E (_M_create_node inlined: malloc(0x18), placement pair copy with VC7.1's null check; the
// CDefPointer copy bumps the pointee's IVRefCount at +4 when non-null), _Rb_global<bool>::_Rebalance @ 0x0042971D.
// Element: pair<const unsigned long, CDefPointer<CDefClassBase> > (node 0x18): its only callers are the insert functions of CDefinitionManager::RecompiledDefs (Ego_r.pdb).
// Shape: STLport 4.6 `_M_insert` verbatim (same source as 0x009AA900, this chunk): the key compare is unsigned (`jb`).
// Model: engine/CDefPointer.h and stlport/fable_map.h. _CDEFCLASSBASE_RELEASE_SIZE_BODY makes this object's unused copies of CDefPointer<CDefClassBase>::Release
//   and ~CDefPointer equal to their homes 0x00485033 and 0x0048550C.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "stlport/fable_map.h"
typedef std::pair<const unsigned long, CDefPointer<CDefClassBase> > TValue;
typedef std::_Rb_tree<unsigned long, TValue, std::_Select1st<TValue>, std::less<unsigned long>, std::allocator<TValue> > TTree;
template TTree::iterator TTree::_M_insert(std::_Rb_tree_node_base*, std::_Rb_tree_node_base*, const TValue&, std::_Rb_tree_node_base*);
