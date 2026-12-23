// std::_Rb_tree of std::map<long, CNavigatorAStar::CAStarState>::clear() -- STLport 4.6 _tree.h clear(): erase the tree, reset the header, zero the count
// Leaf: ?clear@?$_Rb_tree@JU?$pair@$$CBJVCAStarState@CNavigatorAStar@@@std@@U?$_Select1st@U?$pair@$$CBJVCAStarState@CNavigatorAStar@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCAStarState@CNavigatorAStar@@@std@@@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A21B20; unreferenced in retail (no call, no data).
// Identity: it calls 0x00A21640, the _M_erase of the tree of std::map<long, CNavigatorAStar::CAStarState> (landed 0x00A21640 and insert_unique 0x00A221B0).
// Order (ORIG_OPEN/CLEAR_ORDER.md): the twin 0x00A22060 has the same body and the same callee. VC7.1 writes the callee first, and the two lie in
//   one unit: the lower one is the tree's clear, the higher one the container's. Best-guess name (descriptive_names.tsv line, basis
//   one-source:callee-tree).
// Was a shared stand-in name (CTCCarryable_OnKill).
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
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY                  // 0x00A21640
#include "engine/CNavigatorAStar.h"

typedef std::pair<const long, CNavigatorAStar::CAStarState> Value;
template void std::_Rb_tree<long, Value, std::_Select1st<Value>, std::less<long>, std::allocator<Value> >::clear();
