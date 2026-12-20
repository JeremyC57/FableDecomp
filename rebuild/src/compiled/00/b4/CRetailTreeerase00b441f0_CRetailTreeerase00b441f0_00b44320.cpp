// std::map<long, CEngineStaticMapFileBlockManager::CFileBlock>::~map() -- STLport 4.6 container destructor: the member tree's ~_Rb_tree
//   inline (clear(): _M_erase 0x00B441F0 on the root when the tree holds nodes, header reset, count zeroed; then the header node freed,
//   free 0x00BFEA14)
// Leaf: ??1?$map@JUCFileBlock@CEngineStaticMapFileBlockManager@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJUCFileBlock@CEngineStaticMapFileBlockManager@@@std@@@4@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B44320, 66 bytes, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1, B_RTREEDTOR_1, ruling R-B1-2): the container is CEngineStaticMapFileBlockManager::Blocks, map<long, CFileBlock> (Ego_r.pdb;
//   engine/CEngineStaticMapFileBlockManager.h), whose tree's _M_erase is the proven callee 0x00B441F0. Byte-identical twin of 0x00B44290 (the
//   tree destructor); see that row for the order checks: this body directly follows the map's
//   constructor 0x00B442E0 (VC7.1 emits a container's constructor and destructor together), so it is the map destructor (descriptive_names.tsv).
// Form: STLport's map has no user-declared destructor; the header's FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY declares it and this row supplies the
//   same empty body (the member tree's destructor does the work), explicitly instantiated so VC7.1 emits the out-of-line copy retail keeps.
// Was the stand-in ??1CRetailTree_erase00b441f0@@QAE@XZ over a local node model, shared with 0x00B44290 (group-1 collision).
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#include "engine/CEngineStaticMapFileBlockManager.h"

template <class K, class V, class Compare, class A>
std::map<K, V, Compare, A>::~map()
{
}

template std::map<long, CEngineStaticMapFileBlockManager::CFileBlock>::~map();
