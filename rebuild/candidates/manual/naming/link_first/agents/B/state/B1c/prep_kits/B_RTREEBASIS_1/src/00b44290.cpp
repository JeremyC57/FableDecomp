// std::_Rb_tree<long, std::pair<long const, CEngineStaticMapFileBlockManager::CFileBlock>, ...>::~_Rb_tree() -- STLport 4.6 _tree.h destructor:
//   clear() inline (when the tree holds nodes, _M_erase 0x00B441F0 on the root, then the header's left / parent / right reset and the count
//   zeroed), then the inline _Rb_tree_base destructor frees the header node (free 0x00BFEA14)
// Leaf: ??1?$_Rb_tree@JU?$pair@$$CBJUCFileBlock@CEngineStaticMapFileBlockManager@@@std@@U?$_Select1st@U?$pair@$$CBJUCFileBlock@CEngineStaticMapFileBlockManager@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJUCFileBlock@CEngineStaticMapFileBlockManager@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B44290, 66 bytes, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1, B_RTREEDTOR_1, ruling R-B1-2): the tree type is the proven callee's: 0x00B441F0 is _M_erase of
//   map<long, CEngineStaticMapFileBlockManager::CFileBlock> (CEngineStaticMapFileBlockManager::Blocks, Ego_r.pdb; the landed manager
//   destructor 0x00B443B0 calls it). Retail holds two byte-identical bodies over that callee, 0x00B44290 and 0x00B44320 (no identical-code
//   folding): STLport's ~_Rb_tree and the map's destructor (map holds the tree as its member _M_t, so ~map inlines this whole body).
// Order (B_RTREEDTOR_1; reworded by B1c, kit B_RTREEBASIS_1, under A's batch-3 ruling (2)): this body was placed by ELIMINATION and stays
//   landed. The container side is decided: 0x00B44320 directly follows map<long, CFileBlock>::map() 0x00B442E0 (agree_pdb), VC7.1 emitting the container's constructor
//   and destructor together. This body has no positive witness of its own: it does not follow the tree's constructor, and neither retail
//   neighbour is a non-stand-in member of this _Rb_tree instantiation (below: 0x00B44250 (this tree's clear, itself a one-source descriptive name, so not a witness); above: 0x00B442E0 (the container's constructor)).
//   It is the ~_Rb_tree because it is the pair's other body and the PDB name sets, the census and the Ego_r layouts show no other container
//   over this tree (no ~multimap / ~set / ~map besides the one above, no sole-member class). Under EXTRA_RULES "Tree-dtor twin placed by the
//   tree's own member run" a new pair of this kind would be held. None of the three PDB name sets holds a ??1?$_Rb_tree@ name (FableWin.pdb, a Dinkumware build where ~_Rb_tree is always inlined, holds the container's destructor spelling instead); $MAP has no name at either address.
//   Descriptive-by-library (descriptive_names.tsv line).
// Was the stand-in ??1CRetailTree_erase00b441f0@@QAE@XZ over a local node model, shared with 0x00B44320 (group-1 collision).
#include "engine/CEngineStaticMapFileBlockManager.h"

template std::_Rb_tree<long, std::pair<long const, CEngineStaticMapFileBlockManager::CFileBlock>, std::_Select1st<std::pair<long const, CEngineStaticMapFileBlockManager::CFileBlock> >, std::less<long>, std::allocator<std::pair<long const, CEngineStaticMapFileBlockManager::CFileBlock> > >::~_Rb_tree();
