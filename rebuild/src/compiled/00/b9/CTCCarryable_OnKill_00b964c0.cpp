// std::_Rb_tree of std::map<EEngineRenderLayer, CEngineSceneRenderStats>::clear() -- STLport 4.6 _tree.h clear(): erase the tree, reset the header, zero the count
// Leaf: ?clear@?$_Rb_tree@W4EEngineRenderLayer@@U?$pair@$$CBW4EEngineRenderLayer@@VCEngineSceneRenderStats@@@std@@U?$_Select1st@U?$pair@$$CBW4EEngineRenderLayer@@VCEngineSceneRenderStats@@@std@@@3@U?$less@W4EEngineRenderLayer@@@3@V?$allocator@U?$pair@$$CBW4EEngineRenderLayer@@VCEngineSceneRenderStats@@@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B964C0; unreferenced in retail (no call, no data).
// Identity: it calls 0x00B95EE0, the _M_erase of the tree of std::map<EEngineRenderLayer, CEngineSceneRenderStats> (landed ~_Rb_tree 0x00B96B60, ~map 0x00B97170 and map::operator[] 0x00B97B60).
// Order (ORIG_OPEN/CLEAR_ORDER.md): the twin 0x00B96A10 has the same body and the same callee. VC7.1 writes the callee first, and the two lie in
//   one unit: the lower one is the tree's clear, the higher one the container's. Best-guess name (descriptive_names.tsv line, basis
//   one-source:callee-tree).
// Was a shared stand-in name (CTCCarryable_OnKill).
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY                  // 0x00B95EE0
#include "engine/CEnginePrimitiveEnums.h"
#include "engine/CEngineSceneRenderStats.h"
#include "stlport/fable_map.h"

typedef std::pair<const EEngineRenderLayer, CEngineSceneRenderStats> Value;
template void std::_Rb_tree<EEngineRenderLayer, Value, std::_Select1st<Value>, std::less<EEngineRenderLayer>, std::allocator<Value> >::clear();
