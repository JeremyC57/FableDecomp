// std::map<long, CNavigatorAStar::CAStarState>::~map() -- STLport 4.6 _map.h: the implicit destructor, ~_Rb_tree expanded (clear, free the header node)
// Leaf: ??1?$map@JVCAStarState@CNavigatorAStar@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCAStarState@CNavigatorAStar@@@std@@@4@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A223A0; unreferenced in retail (no call, no data).
// Identity: it calls 0x00A21640, the _M_erase of the tree of std::map<long, CNavigatorAStar::CAStarState> (landed 0x00A21640 and insert_unique 0x00A221B0).
// Order (ruling RC1): the twin 0x00A22130 has the same body and the same callee; the lower one is the tree's destructor, the higher one the container's. FableWin.pdb has the name.
// Was a shared stand-in name (~CRetailTree_erase00a21640).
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
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#include "engine/CNavigatorAStar.h"

template <class K, class V, class Compare, class A>
std::map<K, V, Compare, A>::~map()
{
}

template std::map<long, CNavigatorAStar::CAStarState>::~map();
