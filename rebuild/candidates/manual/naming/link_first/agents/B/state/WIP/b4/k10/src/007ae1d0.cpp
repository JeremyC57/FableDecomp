// std::_Rb_tree<CCharString, std::pair<const CCharString, std::vector<CCharString>>, ...>::_M_insert(_Rb_tree_node_base* x, _Rb_tree_node_base* y, const value_type& v, _Rb_tree_node_base* w) -- link a new node for v under y (left or right by key order) and rebalance; returns the new node's iterator
// Leaf: ?_M_insert@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@V?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@V?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@V?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@std@@@3@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@V?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@V?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBVCCharString@@V?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@2@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007ae1d0, 250 bytes, thiscall, iterator result through the hidden pointer, `ret 14h`.
// Identity (proven): its callers are the tree's insert_unique 0x007AE2D0 (landed) and the hinted insert_unique 0x007AE870 (family L056) of map<CCharString, vector<CCharString> > (the CGameScriptInterface gossip table); its value copy calls vector<CCharString>'s bound copy constructor.
// Callees: malloc 0x00BFEA0E, CCharString::CCharString(const CCharString&) 0x0099EC30, std::vector<CCharString>::vector(const vector&) 0x007ACEA0 (bound),
//   CBasicString<char>::operator< 0x00429950, _Rb_global<bool>::_Rebalance 0x0042971D.
// Shape (family L064): the landed _M_insert 0x00756150 verbatim (STLport, _M_create_node inlined in both arms: malloc,
//   then the pair's user copy constructor -- the key's copy, then the mapped value's out-of-line copy).
// Form: explicit instantiation of the shared stlport/fable_map.h tree on the shared string and vector headers.
// Pick-any: ??MCCharString@@QBE_NABV0@@Z (home 0x009E6530) is emitted here but not referenced; the copy is the one the landed 0x007AD060 emits (PK_DEBT).
// Pick-any: ??R?$less@VCCharString@@@std@@QBE_NABVCCharString@@0@Z (home 0x0042AAB3) is emitted here but not referenced; the copy is the one the landed 0x007AD060 emits (PK_DEBT).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_VECTOR
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "stlport/fable_map.h"
typedef std::pair<const CCharString, std::vector<CCharString> > TValue;
typedef std::_Rb_tree<CCharString, TValue, std::_Select1st<TValue>, std::less<CCharString>, std::allocator<TValue> > TTree;
template TTree::iterator TTree::_M_insert(std::_Rb_tree_node_base*, std::_Rb_tree_node_base*, const TValue&, std::_Rb_tree_node_base*);
