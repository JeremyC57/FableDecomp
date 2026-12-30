// std::map::operator[](const unsigned long& k) -- map<unsigned long, CVertexGroupBlockOptimiser::CGroupInfo>::operator[]: find a bone group's block-assignment record, inserting a default one (Count 0, BlockIndex -1) when absent
// Leaf: ??A?$map@KVCGroupInfo@CVertexGroupBlockOptimiser@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCGroupInfo@CVertexGroupBlockOptimiser@@@std@@@4@@std@@QAEAAVCGroupInfo@CVertexGroupBlockOptimiser@@ABK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ADBFF0, 0x78 bytes, thiscall, `ret 4`, returns &(*i).second.
// Identity: node key at +0x10 compared unsigned (`jb`), mapped value at +0x14; the callee 0x00ADBA40 is the landed
//   _Rb_tree::insert_unique(iterator, const value_type&) of pair<unsigned, CVertexGroupBlockOptimiser::CGroupInfo>
//   (CGroupInfo() = {Count 0, BlockIndex -1}); Ego_r.pdb has map<unsigned long, CVertexGroupBlockOptimiser::CGroupInfo>
//   ::operator[]. Catalog "BinTree_SearchOrInsert" is descriptive.
// Shape: STLport `i = lower_bound(k); if (i == end() || key_comp()(k, (*i).first)) i = insert(i, value_type(k, _Tp()));
//   return (*i).second;`.
// Model: the shared headers with the switches of the insert_unique row 0x00ADBA40; the whole insert chain is
// visible (FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY), VC7.1 keeps the call.
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_TREE_INC_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DEC_OUTOFLINE
#define FABLE_RETAIL_CVERTEXGROUPBLOCKOPTIMISER_PASS30
#define FABLE_RETAIL_CVERTEXGROUPBLOCKOPTIMISER_CGROUPINFO
#define FABLE_RETAIL_CVERTEXGROUPBLOCKOPTIMISER_CGROUPINFO_BODY
#include "engine/CVertexGroupBlockOptimiser.h"
#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
template class std::map<unsigned long, CVertexGroupBlockOptimiser::CGroupInfo>;
