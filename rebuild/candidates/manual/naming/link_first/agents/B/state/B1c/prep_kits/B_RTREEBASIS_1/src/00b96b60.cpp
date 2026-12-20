// std::_Rb_tree<...>::~_Rb_tree() of the map<EEngineRenderLayer, CEngineSceneRenderStats> tree -- STLport 4.6 _tree.h destructor: clear() inline (when the tree holds nodes,
//   _M_erase 0x00B95EE0 on the root, then the header's left / parent / right reset and the count zeroed), then the inline _Rb_tree_base destructor
//   frees the header node (free 0x00BFEA14)
// Leaf: ??1?$_Rb_tree@W4EEngineRenderLayer@@U?$pair@$$CBW4EEngineRenderLayer@@VCEngineSceneRenderStats@@@std@@U?$_Select1st@U?$pair@$$CBW4EEngineRenderLayer@@VCEngineSceneRenderStats@@@std@@@3@U?$less@W4EEngineRenderLayer@@@3@V?$allocator@U?$pair@$$CBW4EEngineRenderLayer@@VCEngineSceneRenderStats@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B96B60, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1, B_RTREEDTOR_11, ruling R-B1-2): the tree type is the proven callee's: 0x00B95EE0 is STLport _M_erase of map<EEngineRenderLayer, CEngineSceneRenderStats> (CEngineScene::RenderStats, Ego_r.pdb; see that
//   row). Retail holds two byte-identical bodies over that callee, 0x00B96B60 and 0x00B97170 (no identical-code folding): the tree's destructor and the
//   container's (which holds the tree as its member _M_t and inlines this whole body).
// Order (R-B1-2 step 2): (a) none of the three PDB name sets holds a ??1?$_Rb_tree@ name (FableWin.pdb, a Dinkumware build where ~_Rb_tree is always inlined, holds the container's destructor spelling instead); (b) $MAP has no name at either address; (c) retail neighbours decide:
//   0x00B97170 directly follows map::map() 0x00B97130 (agree_pdb): VC7.1 emitted the container's constructor and destructor together
//   (likewise 0x009AC1C0 / 0x009AC200, 0x00B442E0 / 0x00B44320); this body directly follows the same tree's _Rb_tree constructor 0x00B96B20 (agree_std). Descriptive-by-library (descriptive_names.tsv line).
// Was the stand-in ??1CRetailTree_erase00b95ee0@@QAE@XZ over a local node model, shared with 0x00B97170 (group-1 collision).
#define FABLE_RETAIL_STLP_MAP
#include "engine/CEnginePrimitiveEnums.h"
#include "engine/CEngineSceneRenderStats.h"
#include "stlport/fable_map.h"

template std::_Rb_tree<EEngineRenderLayer, std::pair<EEngineRenderLayer const, CEngineSceneRenderStats>, std::_Select1st<std::pair<EEngineRenderLayer const, CEngineSceneRenderStats> >, std::less<EEngineRenderLayer>, std::allocator<std::pair<EEngineRenderLayer const, CEngineSceneRenderStats> > >::~_Rb_tree();

