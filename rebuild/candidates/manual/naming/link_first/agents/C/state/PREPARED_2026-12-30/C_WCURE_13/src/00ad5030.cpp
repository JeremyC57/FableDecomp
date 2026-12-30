// std::_Rb_tree<unsigned long, pair<const unsigned long,float>, _Select1st<..>, less<unsigned long>, allocator<..> >::
// insert_unique(iterator position, const value_type& v) -- STLport 4.6 hinted unique insert for the
// map<unsigned long,float> COptimisedVertex::Groups: begin / end / interior hint cases, falling back on the unhinted
// insert_unique when the hint does not bracket v.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AD5030, 518 bytes, thiscall `ret 0Ch` (hidden iterator result,
//   position, v).
// Identity: its only callers are map<unsigned long,float>::operator[] 0x00AD6420 (agent425) and 0x00AD5E00; the node
//   value is pair<const unsigned long,float> (two dwords at node +0x10/+0x14); Ego_r.pdb COptimisedVertex::Groups is
//   map<unsigned long,float>. Callees (all this instantiation): iterator operator++ 0x00AD0C90 / operator-- 0x00AD1850
//   (out of line, thiscall on the iterator), _M_insert 0x00AD3440, insert_unique(v) 0x00AD3EF0.
// Model: STLport 4.6 _Rb_tree / _Rb_tree_iterator<_Value,_Nonconst_traits<_Value> > as the landed 0x00AD4720;
//   operator++ / operator-- are the STLport bodies over the static _Rb_global<bool> steps; VC7.1 keeps both calls itself.
// Leaf: ?insert_unique@?$_Rb_tree@KU?$pair@$$CBKM@std@@U?$_Select1st@U?$pair@$$CBKM@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKM@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBKM@std@@U?$_Nonconst_traits@U?$pair@$$CBKM@std@@@2@@2@U32@ABU?$pair@$$CBKM@2@@Z
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#include "stlport/fable_map.h"

typedef std::pair<const unsigned long, float> TGroupValue;
typedef std::_Rb_tree<unsigned long, TGroupValue, std::_Select1st<TGroupValue>, std::less<unsigned long>,
                      std::allocator<TGroupValue> > TGroupMapTree;
template TGroupMapTree::iterator TGroupMapTree::insert_unique(TGroupMapTree::iterator, const TGroupValue&);
