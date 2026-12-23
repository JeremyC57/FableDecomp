// std::_Rb_tree::insert_unique(const value_type& v) -- (map<CThingBuilding*, list<CThingAICreature*> >) STLport 4.6 unique insert: descend comparing keys (unsigned), step back once through the out-of-line operator-- unless at begin(), insert through _M_insert when the key is new; {iterator, inserted} through the hidden pointer
// Leaf: ?insert_unique@?$_Rb_tree@PAVCThingBuilding@@U?$pair@QAVCThingBuilding@@V?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@@std@@U?$_Select1st@U?$pair@QAVCThingBuilding@@V?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@@std@@@3@U?$less@PAVCThingBuilding@@@3@V?$allocator@U?$pair@QAVCThingBuilding@@V?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@@std@@@3@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@QAVCThingBuilding@@V?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@@std@@U?$_Nonconst_traits@U?$pair@QAVCThingBuilding@@V?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@@std@@@2@@std@@_N@2@ABU?$pair@QAVCThingBuilding@@V?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0051AAC0, 180 bytes, speed TU, thiscall `ret 8` (hidden pair result + value reference).
// Identity: map<CThingBuilding*, list<CThingAICreature*> >; evidence: its only caller is the hinted insert_unique 0x0051B1E0, called by the landed map<CThingBuilding*, list<CThingAICreature*> >::operator[] 0x0051BF90
//   Family G006 (11 byte-identical bodies, one COMDAT per container: retail has no identical-code folding). The manifest label
//   "RBTree::FindInsertPositionOrEqual" is propagated/behavioural. Model: the landed twin 0x00AD3EF0 (map<unsigned long, float>) verbatim.
// Callees: _Rb_tree_iterator::operator-- 0x0050E0B0 (the per-instantiation out-of-line copy, defined here under
//   auto_inline(off) as in the landed twin), _M_insert(x, y, v, w) 0x0051AA00.
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DEC_OUTOFLINE
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE
#include "stlport/fable_map.h"
class CThingBuilding;
class CThingAICreature;
typedef std::pair<CThingBuilding* const, std::list<CThingAICreature*> > TValue;
typedef std::_Rb_tree<CThingBuilding*, TValue, std::_Select1st<TValue>, std::less<CThingBuilding*>, std::allocator<TValue> > TTree;
template std::pair<TTree::iterator, bool> TTree::insert_unique(const TValue&);
