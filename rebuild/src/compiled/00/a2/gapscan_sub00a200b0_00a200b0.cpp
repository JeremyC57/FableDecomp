// std::_Rb_tree<long, pair<const long, CNavigatorAStar::CAStarState>, ..>::_M_leftmost() const -- the header node's left link
// Leaf: ?_M_leftmost@?$_Rb_tree@JU?$pair@$$CBJVCAStarState@CNavigatorAStar@@@std@@U?$_Select1st@U?$pair@$$CBJVCAStarState@CNavigatorAStar@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCAStarState@CNavigatorAStar@@@std@@@2@@std@@IBEAAPAU?$_Rb_tree_node@U?$pair@$$CBJVCAStarState@CNavigatorAStar@@@std@@@2@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A200B0.
// Name (descriptive): the middle of the run 0x00A200A0 (+4), 0x00A200B0 (+8), 0x00A200C0 (+0xC) = STLport 4.6 _M_root, _M_leftmost,
//   _M_rightmost; the run sits in lib_navigator_a_star.obj before this tree's node allocator 0x00A20190. No caller in retail.
#define FABLE_RETAIL_CNAVIGATORASTAR_INTERSECTIONS_PASS23
#define FABLE_RETAIL_CANAVQUADTREENODE_GETSIZE_OUTOFLINE
#define FABLE_RETAIL_CNAVIGATORBASE_RADIUS
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_NAV_NODETYPE_ORIGINAL_POLYMORPHISM_PASS23
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REMOVE_IF_OUTOFLINE
#define FABLE_RETAIL_CNAVIGATORBASE
#define FABLE_RETAIL_CNAVIGATORBASE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE
#define FABLE_RETAIL_CANAVQUADTREENODE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CNAVIGATORMANAGER
#define FABLE_RETAIL_CNAVIGATORMANAGER_QUEUE_PASS23
#define FABLE_RETAIL_CPRIORITYQUEUE_API_PASS23
#define FABLE_RETAIL_CNAVIGATORASTAR_SEARCH_PASS23
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXF_CENTRE
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_ASTAR_PUSHHEAP_PASS23
#define FABLE_RETAIL_STLP_ASTAR_REAL_PUSH_HEAP_PASS23
#define FABLE_RETAIL_CANAVQUADTREENODE_ISNAVIGABLE
#define FABLE_RETAIL_CPRIORITYQUEUE_POP_HELPER_PASS23
#define FABLE_RETAIL_CPRIORITYQUEUE_PUSH_RANGE_PASS23
#define FABLE_RETAIL_CPRIORITYQUEUE_ELEMENT_FIRST_PASS23
#define FABLE_RETAIL_CPRIORITYQUEUE_PUSH_CALL_PASS23
#define FABLE_RETAIL_STLP_TREE_ASTAR_FIND_CALL_PASS23
#define FABLE_RETAIL_CNAVIGATORASTAR_LOOKUP_REFERENCE_PASS23
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE
#define FABLE_RETAIL_CSMALLVECTOR_ITERATORS_PASS23
#define FABLE_RETAIL_CNAVIGATORASTAR_PRECALC_ROUTE
#define FABLE_RETAIL_C2DVECTOR_FROM3D
#define FABLE_RETAIL_C2DVECTOR_ASSIGN3D
#define FABLE_RETAIL_CNAVIGATORBASE_LEVEL_PASS27
#define FABLE_RETAIL_CNAVIGATORMANAGER_GETNODEAT
#define FABLE_RETAIL_NAV_RANDOM_POS_PASS30
#define FABLE_RETAIL_CNAVIGATORBASE_HEIGHTTHEMES
#include "engine/C3DVector.h"
#include "engine/C2DBoxF.h"
#include "engine/CNavigatorExternalInterface.h"
#include "engine/CNavigatorAStar.h"
#include "stlport/fable_map.h"

template std::_Rb_tree<long, std::pair<const long, CNavigatorAStar::CAStarState>, std::_Select1st<std::pair<const long, CNavigatorAStar::CAStarState> >, std::less<long>, std::allocator<std::pair<const long, CNavigatorAStar::CAStarState> > >::_Link_type& std::_Rb_tree<long, std::pair<const long, CNavigatorAStar::CAStarState>, std::_Select1st<std::pair<const long, CNavigatorAStar::CAStarState> >, std::less<long>, std::allocator<std::pair<const long, CNavigatorAStar::CAStarState> > >::_M_leftmost() const;
