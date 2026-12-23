// std map<long, CNavigatorAStar::CAStarState> tree -- STLport 4.6 _tree.h iterator pre-decrement (_Rb_global::_M_decrement expanded)
// Leaf: ??F?$_Rb_tree_iterator@U?$pair@$$CBJVCAStarState@CNavigatorAStar@@@std@@U?$_Nonconst_traits@U?$pair@$$CBJVCAStarState@CNavigatorAStar@@@std@@@2@@std@@QAEAAU01@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A20FE0, 79 bytes.
// Identity: only caller insert_unique 00a221b0; Ego_r layout CNavigatorAStar.States = map<long,CAStarState>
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
template std::_Rb_tree_iterator<std::pair<long const, CNavigatorAStar::CAStarState >, std::_Nonconst_traits<std::pair<long const, CNavigatorAStar::CAStarState > > >& std::_Rb_tree_iterator<std::pair<long const, CNavigatorAStar::CAStarState >, std::_Nonconst_traits<std::pair<long const, CNavigatorAStar::CAStarState > > >::operator--();
