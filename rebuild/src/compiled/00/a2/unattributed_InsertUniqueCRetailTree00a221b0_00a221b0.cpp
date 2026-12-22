// std map<long, CNavigatorAStar::CAStarState> tree -- STLport 4.6 _tree.c insert_unique(const value_type&)
// Leaf: ?insert_unique@?$_Rb_tree@JU?$pair@$$CBJVCAStarState@CNavigatorAStar@@@std@@U?$_Select1st@U?$pair@$$CBJVCAStarState@CNavigatorAStar@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCAStarState@CNavigatorAStar@@@std@@@2@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@$$CBJVCAStarState@CNavigatorAStar@@@std@@U?$_Nonconst_traits@U?$pair@$$CBJVCAStarState@CNavigatorAStar@@@std@@@2@@std@@_N@2@ABU?$pair@$$CBJVCAStarState@CNavigatorAStar@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A221B0.
// Identity: calls the iterator operator-- 0x00A20FE0; type as in the row of that iterator
// Model: the shared stlport/fable_map.h and the element type's shared header; the explicit instantiation emits the member as its own COMDAT.
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_NAV_NODETYPE_ORIGINAL_POLYMORPHISM_PASS23
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REMOVE_IF_OUTOFLINE
#define FABLE_RETAIL_STLP_DECAL_HEAP
#define FABLE_RETAIL_CNAVIGATORBASE
#define FABLE_RETAIL_CNAVIGATORBASE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE
#define FABLE_RETAIL_CANAVQUADTREENODE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CNAVIGATORMANAGER
#define FABLE_RETAIL_CNAVIGATORMANAGER_QUEUE_PASS23
#define FABLE_RETAIL_CPRIORITYQUEUE_API_PASS23
#define FABLE_RETAIL_CNAVIGATORASTAR_SEARCH_PASS23
#include "engine/CNavigatorAStar.h"
template std::pair<std::_Rb_tree_iterator<std::pair<long const, CNavigatorAStar::CAStarState >, std::_Nonconst_traits<std::pair<long const, CNavigatorAStar::CAStarState > > >, bool> std::_Rb_tree<long, std::pair<long const, CNavigatorAStar::CAStarState >, std::_Select1st<std::pair<long const, CNavigatorAStar::CAStarState > >, std::less<long >, std::allocator<std::pair<long const, CNavigatorAStar::CAStarState > > >::insert_unique(const std::pair<long const, CNavigatorAStar::CAStarState >&);
