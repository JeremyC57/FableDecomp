// std::_Rb_tree<...>::~_Rb_tree() of the map<std::pair<long, long>, CEngineTextureMorph> tree -- STLport 4.6 _tree.h destructor: clear() inline (when the tree holds nodes,
//   _M_erase 0x00B2EF20 on the root, then the header's left / parent / right reset and the count zeroed), then the inline _Rb_tree_base destructor
//   frees the header node (free 0x00BFEA14)
// Leaf: ??1?$_Rb_tree@U?$pair@JJ@std@@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@2@U?$_Select1st@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@std@@@2@U?$less@U?$pair@JJ@std@@@2@V?$allocator@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B2F1F0, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1, B_RTREEDTOR_10, ruling R-B1-2): the tree type is the proven callee's: 0x00B2EF20 is STLport _M_erase of map<std::pair<long, long>, CEngineTextureMorph> (CEngineSurfaceCompositionManager::GeneratedMorphs, Ego_r.pdb; see that
//   row). Retail holds two byte-identical bodies over that callee, 0x00B2F1F0 and 0x00B2F520 (no identical-code folding): the tree's destructor and the
//   container's (which holds the tree as its member _M_t and inlines this whole body).
// Order (B_RTREEDTOR_10; reworded by B1c, kit B_RTREEBASIS_1, under A's batch-3 ruling (2)): this body was placed by ELIMINATION and stays
//   landed. The container side is decided: 0x00B2F520 directly follows map<pair<long, long>, CEngineTextureMorph>::map() 0x00B2F4E0 (agree_pdb), VC7.1 emitting the container's constructor
//   and destructor together. This body has no positive witness of its own: it does not follow the tree's constructor, and neither retail
//   neighbour is a non-stand-in member of this _Rb_tree instantiation (below: 0x00B2F1E0 (unrowed); above: 0x00B2F240 (this tree's insert_unique, but split_unknown, not a member-run witness)).
//   It is the ~_Rb_tree because it is the pair's other body and the PDB name sets, the census and the Ego_r layouts show no other container
//   over this tree (no ~multimap / ~set / ~map besides the one above, no sole-member class). Under EXTRA_RULES "Tree-dtor twin placed by the
//   tree's own member run" a new pair of this kind would be held. None of the three PDB name sets holds a ??1?$_Rb_tree@ name (FableWin.pdb, a Dinkumware build where ~_Rb_tree is always inlined, holds the container's destructor spelling instead); $MAP has no name at either address.
//   Descriptive-by-library (descriptive_names.tsv line).
// Was the stand-in ??1CRetailTree_erase00b2ef20@@QAE@XZ over a local node model, shared with 0x00B2F520 (group-1 collision).
#define FABLE_RETAIL_STLP_MAP
#include "engine/CEngineTextureMorph.h"
#include "stlport/fable_map.h"

template std::_Rb_tree<std::pair<long, long>, std::pair<std::pair<long, long> const, CEngineTextureMorph>, std::_Select1st<std::pair<std::pair<long, long> const, CEngineTextureMorph> >, std::less<std::pair<long, long> >, std::allocator<std::pair<std::pair<long, long> const, CEngineTextureMorph> > >::~_Rb_tree();

