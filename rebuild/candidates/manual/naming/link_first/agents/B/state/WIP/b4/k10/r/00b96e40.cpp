// std map<EEngineRenderLayer, CEngineSceneRenderStats> tree -- STLport 4.6 _tree.c insert_unique(const value_type&)
// Leaf: ?insert_unique@?$_Rb_tree@W4EEngineRenderLayer@@U?$pair@$$CBW4EEngineRenderLayer@@VCEngineSceneRenderStats@@@std@@U?$_Select1st@U?$pair@$$CBW4EEngineRenderLayer@@VCEngineSceneRenderStats@@@std@@@3@U?$less@W4EEngineRenderLayer@@@3@V?$allocator@U?$pair@$$CBW4EEngineRenderLayer@@VCEngineSceneRenderStats@@@std@@@3@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@$$CBW4EEngineRenderLayer@@VCEngineSceneRenderStats@@@std@@U?$_Nonconst_traits@U?$pair@$$CBW4EEngineRenderLayer@@VCEngineSceneRenderStats@@@std@@@2@@std@@_N@2@ABU?$pair@$$CBW4EEngineRenderLayer@@VCEngineSceneRenderStats@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B96E40.
// Identity: the landed row 0x00B97370 calls this address under exactly this spelling (reloc_bindings). STLport spelling, in no PDB name set (the PDB builds use another STL); the element type is proven by the owner class layout.
// Model: the shared stlport/fable_map.h and the element type's shared header; the explicit instantiation emits the member as its own COMDAT.
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "engine/CEnginePrimitiveEnums.h"
#include "engine/CEngineSceneRenderStats.h"
template std::pair<std::_Rb_tree_iterator<std::pair<EEngineRenderLayer const, CEngineSceneRenderStats >, std::_Nonconst_traits<std::pair<EEngineRenderLayer const, CEngineSceneRenderStats > > >, bool> std::_Rb_tree<EEngineRenderLayer, std::pair<EEngineRenderLayer const, CEngineSceneRenderStats >, std::_Select1st<std::pair<EEngineRenderLayer const, CEngineSceneRenderStats > >, std::less<EEngineRenderLayer >, std::allocator<std::pair<EEngineRenderLayer const, CEngineSceneRenderStats > > >::insert_unique(const std::pair<EEngineRenderLayer const, CEngineSceneRenderStats >&);
