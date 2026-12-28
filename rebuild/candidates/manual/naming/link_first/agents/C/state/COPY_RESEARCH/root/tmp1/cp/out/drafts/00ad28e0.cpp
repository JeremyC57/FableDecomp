// std::_Rb_tree::insert_unique(iterator position, const value_type& v) -- (_Rb_tree<unsigned long, unsigned long, _Identity<unsigned long >, less<unsigned long >, allocator<unsigned long > >) STLport 4.6 hinted unique insert: the begin / end / interior hint cases, falling back on the unhinted insert_unique when the hint does not bracket v
// Leaf: ?insert_unique@?$_Rb_tree@KKU?$_Identity@K@std@@U?$less@K@2@V?$allocator@K@2@@std@@QAE?AU?$_Rb_tree_iterator@KU?$_Nonconst_traits@K@std@@@2@U32@ABK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AD28E0, 518 bytes (+ int3 padding to 528), thiscall `ret 0Ch` (hidden iterator result,
//   position, v).
// Identity (proven): _Rb_tree<unsigned long, unsigned long, _Identity<unsigned long >, less<unsigned long >, allocator<unsigned long > >; evidence: its callers are the landed insert_iterator<set<unsigned long> >::operator= 0x00AD4810 (the quadric optimiser's CIndexList set algorithms) and set<unsigned long>::insert(iterator, v) 0x00AD36F0; its insert_unique(v) 0x00514C10 is set<unsigned long>'s (agent951 G006) and its _M_insert 0x00513940 is catalog-bound as _Rb_tree<unsigned long, unsigned long, _Identity<unsigned long> >::_M_insert.
// Label: the manifest's "RedBlackTree_LowerBoundInsert" is propagated across byte-identical bodies (family H003: seven rows that differ only in
//   their call displacements; retail has no identical-code folding, so each address is one instantiation); this is STLport
//   4.6 `_Rb_tree::insert_unique(iterator, const value_type&)` with an unsigned (pointer / unsigned long) key at node +0x10.
// Callees (this instantiation): insert_unique(v) @ 0x00514C10 (pair result through a hidden pointer), _M_insert @ 0x00513940,
//   iterator operator++ @ 0x00AD07F0 / operator-- @ 0x0050E130 (out of line, thiscall on the iterator).
// Model: the shared stlport/fable_map.h (FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY), explicitly instantiated, as in the map twin 0x00801EC0. The two iterator steps
//   0x00AD07F0 / 0x0050E130 are visible; VC7.1 calls both here by itself, as retail (the noinline of the former local model is not needed).
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY          // 0x004294E2
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27   // 0x004292C0
#include "stlport/fable_map.h"
namespace std {
// Declared only: retail calls insert_unique(const value_type&) at its own function 0x00514C10.
template<> pair<_Rb_tree<unsigned long, unsigned long, _Identity<unsigned long>, less<unsigned long>, allocator<unsigned long> >::iterator, bool> _Rb_tree<unsigned long, unsigned long, _Identity<unsigned long>, less<unsigned long>, allocator<unsigned long> >::insert_unique(const unsigned long&);  // 0x00514C10
template _Rb_tree<unsigned long, unsigned long, _Identity<unsigned long>, less<unsigned long>, allocator<unsigned long> >::iterator _Rb_tree<unsigned long, unsigned long, _Identity<unsigned long>, less<unsigned long>, allocator<unsigned long> >::insert_unique(iterator, const unsigned long&);
}
