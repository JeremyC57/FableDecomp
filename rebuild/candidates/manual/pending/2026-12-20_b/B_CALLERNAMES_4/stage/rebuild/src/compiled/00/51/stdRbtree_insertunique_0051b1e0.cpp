// std::_Rb_tree::insert_unique(iterator position, const value_type& v) -- (_Rb_tree<CThingBuilding*, pair<CThingBuilding* const, std::list<CThingAICreature*> >, ...>) STLport 4.6 hinted unique insert: the begin / end / interior hint cases, falling back on the unhinted insert_unique when the hint does not bracket v
// Leaf: ?insert_unique@?$_Rb_tree@PAVCThingBuilding@@U?$pair@QAVCThingBuilding@@V?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@@std@@U?$_Select1st@U?$pair@QAVCThingBuilding@@V?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@@std@@@3@U?$less@PAVCThingBuilding@@@3@V?$allocator@U?$pair@QAVCThingBuilding@@V?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@@std@@@3@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@QAVCThingBuilding@@V?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@@std@@U?$_Nonconst_traits@U?$pair@QAVCThingBuilding@@V?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@@std@@@2@@2@U32@ABU?$pair@QAVCThingBuilding@@V?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0051B1E0, 518 bytes (+ int3 padding), thiscall `ret 0Ch` (hidden iterator result,
//   position, v).
// Identity: _Rb_tree<CThingBuilding*, pair<CThingBuilding* const, std::list<CThingAICreature*> >, ...> -- proven; evidence: the landed map<CThingBuilding*, list<CThingAICreature*> >::operator[] 0x0051BF90 calls it (its comment names 0x0051B1E0); its _M_insert 0x0051AA00 mallocs 0x18-byte nodes (key + the 4-byte list); also called from vector<CTCInventoryMap::CUIMiniMapMarker>::resize 0x0051B770's TU.
// Label: the manifest's "RBTree_MapInsertOrFind" is propagated across byte-identical bodies (the eight rows differ only in their call
//   displacements); this is STLport 4.6 `_Rb_tree::insert_unique(iterator, const value_type&)` with an unsigned
//   (pointer / unsigned long) key at node +0x10.
// Callees (this instantiation): insert_unique(v) @ 0x0051AAC0 (pair result through a hidden pointer), _M_insert @ 0x0051AA00,
//   iterator operator++ @ 0x0050F850 / operator-- @ 0x0050E0B0 (out of line, thiscall on the iterator).
// Model: the landed /O2 twin 0x00AD5030 (map<unsigned long, float>) verbatim, retyped: STLport 4.6 _Rb_tree /
//   _Rb_tree_iterator<_Value, _Nonconst_traits<_Value> >; operator++ / operator-- carry same-TU `__declspec(noinline)`
//   bodies standing in for the out-of-line retail copies; _S_key reads `.first` directly (the _Select1st temporary makes
//   VC7.1 load the node key first).
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_TREE_DEC_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_INC_OUTOFLINE
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE
#include "stlport/fable_map.h"
class CThingBuilding;
class CThingAICreature;
typedef std::pair<CThingBuilding* const, std::list<CThingAICreature*> > TValue;
typedef std::_Rb_tree<CThingBuilding*, TValue, std::_Select1st<TValue>, std::less<CThingBuilding*>, std::allocator<TValue> > TTree;
template TTree::iterator TTree::insert_unique(TTree::iterator, const TValue&);
