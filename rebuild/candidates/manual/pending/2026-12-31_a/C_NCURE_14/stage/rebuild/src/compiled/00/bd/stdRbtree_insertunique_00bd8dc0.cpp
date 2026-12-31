// std::_Rb_tree::insert_unique(iterator position, const value_type& v) -- (_Rb_tree<unsigned long, pair<unsigned long const, CArray<C3DVector> >, ...>) STLport 4.6 hinted unique insert: the begin / end / interior hint cases, falling back on the unhinted insert_unique when the hint does not bracket v
// Leaf: ?insert_unique@?$_Rb_tree@KU?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@U?$_Select1st@U?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@@2@@2@U32@ABU?$pair@$$CBKV?$CArray@VC3DVector@@@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BD8DC0, 518 bytes (+ int3 padding), thiscall `ret 0Ch` (hidden iterator result,
//   position, v).
// Identity: _Rb_tree<unsigned long, pair<unsigned long const, CArray<C3DVector> >, ...> -- proven; evidence: the landed map<unsigned long, CArray<C3DVector> >::operator[] 0x00BD9110 (the mesh bone-scaling cache) calls it; its _M_insert 0x00BD8A60 mallocs 0x20-byte nodes (key + the 12-byte CArray).
// Label: the manifest's "std_set_insert_uint_call_helper" is propagated across byte-identical bodies (the eight rows differ only in their call
//   displacements); this is STLport 4.6 `_Rb_tree::insert_unique(iterator, const value_type&)` with an unsigned
//   (pointer / unsigned long) key at node +0x10.
// Callees (this instantiation): insert_unique(v) @ 0x00BD8C00 (pair result through a hidden pointer), _M_insert @ 0x00BD8A60,
//   iterator operator++ @ 0x00BD7DF0 / operator-- @ 0x00BD7E30 (out of line, thiscall on the iterator).
// Shape: the shared stlport/fable_map.h tree (insert_unique with the hint, the _Nonconst_traits iterator, whose operator++ / operator-- are
//   called and hold the _Rb_global<bool> steps expanded, 0x00BD7DF0 / 0x00BD7E30) over engine/CArray.h, explicitly instantiated.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_TREE_ITERATOR_TRAITS
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#include "engine/C3DVector.h"
#include "engine/CArray.h"
#include "stlport/fable_map.h"

typedef std::pair<unsigned long const, CArray<C3DVector> > TValue;
typedef std::_Rb_tree<unsigned long, TValue, std::_Select1st<TValue>, std::less<unsigned long >, std::allocator<TValue> > TTree;
template TTree::iterator TTree::insert_unique(TTree::iterator, const TValue&);