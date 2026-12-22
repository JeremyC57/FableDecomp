// std::map<unsigned long, CVertexGroupBlockOptimiser::CGroupInfo> tree: insert_unique(iterator hint, const value_type&) -- insert next to the hint when the key fits there, else by a search from the root
// Leaf: ?insert_unique@?$_Rb_tree@KU?$pair@$$CBKVCGroupInfo@CVertexGroupBlockOptimiser@@@std@@U?$_Select1st@U?$pair@$$CBKVCGroupInfo@CVertexGroupBlockOptimiser@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKVCGroupInfo@CVertexGroupBlockOptimiser@@@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBKVCGroupInfo@CVertexGroupBlockOptimiser@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKVCGroupInfo@CVertexGroupBlockOptimiser@@@std@@@2@@2@U32@ABU?$pair@$$CBKVCGroupInfo@CVertexGroupBlockOptimiser@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ADBA40.
// Model: the shared engine headers with their opt-ins.
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_TREE_INC_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DEC_OUTOFLINE
#define FABLE_RETAIL_CVERTEXGROUPBLOCKOPTIMISER_PASS30
#define FABLE_RETAIL_CVERTEXGROUPBLOCKOPTIMISER_CGROUPINFO
#define FABLE_RETAIL_CVERTEXGROUPBLOCKOPTIMISER_CGROUPINFO_BODY
#include "engine/CVertexGroupBlockOptimiser.h"
#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
typedef std::pair<const unsigned long, CVertexGroupBlockOptimiser::CGroupInfo> CGroupPair;
typedef std::_Rb_tree<unsigned long, CGroupPair, std::_Select1st<CGroupPair>, std::less<unsigned long>, std::allocator<CGroupPair> > CGroupTree;
template CGroupTree::iterator CGroupTree::insert_unique(CGroupTree::iterator, const CGroupPair&);
