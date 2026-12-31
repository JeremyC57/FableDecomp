// std::_Rb_tree<CCharString, std::pair<const CCharString, std::vector<unsigned long>>, ...>::_M_insert(_Rb_tree_node_base* x, _Rb_tree_node_base* y, const value_type& v, _Rb_tree_node_base* w) -- link a new node for v under y (left or right by key order) and rebalance; returns the new node's iterator
// Leaf: ?_M_insert@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@V?$CArray@K@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@V?$CArray@K@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@V?$CArray@K@@@std@@@3@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@V?$CArray@K@@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@V?$CArray@K@@@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBVCCharString@@V?$CArray@K@@@2@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009d40b0, 250 bytes, thiscall, iterator result through the hidden pointer, `ret 14h`.
// Identity (proven): bound (reloc_bindings) ?_M_insert@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@V?$vector@KV?$allocator@K@std@@@std@@@std@@...; callers the landed insert_unique 0x009D41B0 / 0x009D4380 (CStringMap).
// Callees: malloc 0x00BFEA0E, CCharString::CCharString(const CCharString&) 0x0099EC30, std::vector<unsigned long>::vector(const vector&) 0x00535470 (bound),
//   CBasicString<char>::operator< 0x00429950, _Rb_global<bool>::_Rebalance 0x0042971D.
// Shape (family L064): the landed _M_insert 0x00756150 verbatim (STLport, _M_create_node inlined in both arms: malloc,
//   then the pair's user copy constructor -- the key's copy, then the mapped value's out-of-line copy).
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS
#define FABLE_RETAIL_STLP_LESS_CCHARSTRING_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CArray.h"
#include "fable_string.h"
#include "stlport/fable_map.h"
typedef std::pair<const CCharString, CArray<unsigned long> > TEntry;
typedef std::_Rb_tree<CCharString, TEntry, std::_Select1st<TEntry>, std::less<CCharString >, std::allocator<TEntry> > TTree;
template TTree::iterator TTree::_M_insert(std::_Rb_tree_node_base*, std::_Rb_tree_node_base*, const TEntry&, std::_Rb_tree_node_base*);
