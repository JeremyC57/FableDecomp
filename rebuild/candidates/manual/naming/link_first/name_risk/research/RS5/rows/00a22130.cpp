// __thiscall std::_Rb_tree<long, struct std::pair<long const, class CNavigatorAStar::CAStarState>, struct std::_Select1st<struct std::pair<long const, class CNavigatorAStar::CAStarState>>, struct std::less<long>, class std::allocator<struct std::pair<long const, class CNavigatorAStar::CAStarState>>>::~_Rb_tree<long, struct std::pair<long const, class CNavigatorAStar::CAStarState>, struct std::_Select1st<struct std::pair<long const, class CNavigatorAStar::CAStarState>>, struct std::less<long>, class std::allocator<struct std::pair<long const, class CNavigatorAStar::CAStarState>>>(void)
// Leaf: ??1?$_Rb_tree@JU?$pair@$$CBJVCAStarState@CNavigatorAStar@@@std@@U?$_Select1st@U?$pair@$$CBJVCAStarState@CNavigatorAStar@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCAStarState@CNavigatorAStar@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A22130
// Name: calls the landed _M_erase of this tree at 00a21640.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x00A21640 + pair order. Was ??1CRetailTree_erase00a21640@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x00A21640 has its own row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_compiler.h"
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

template std::_Rb_tree<long, std::pair<long const, CNavigatorAStar::CAStarState >, std::_Select1st<std::pair<long const, CNavigatorAStar::CAStarState > >, std::less<long >, std::allocator<std::pair<long const, CNavigatorAStar::CAStarState > > >::~_Rb_tree();
