// std::map<EEngineRenderLayer, CEngineSceneRenderStats>::clear() -- STLport 4.6 map.h clear(): _M_t.clear() inline (when the tree holds nodes, _M_erase 0x00B95EE0 on the root,
//   then the header's left / parent / right reset and the count zeroed)
// Leaf: ?clear@?$map@W4EEngineRenderLayer@@VCEngineSceneRenderStats@@U?$less@W4EEngineRenderLayer@@@std@@V?$allocator@U?$pair@$$CBW4EEngineRenderLayer@@VCEngineSceneRenderStats@@@std@@@4@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B964C0, 51-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1b, B_RTREECLEAR_6, ruling R-B1-4): the tree type is the proven callee's: 0x00B95EE0 is STLport _M_erase of map<EEngineRenderLayer, CEngineSceneRenderStats> (CEngineScene::RenderStats, Ego_r.pdb; see that
//   row). Retail holds two byte-identical clear bodies over that callee, 0x00B964C0 and 0x00B96A10 (no identical-code folding): the container's
//   clear (STLport's inline forwarder to _M_t.clear(), emitted out of line with the tree's body) and the tree's own _Rb_tree::clear.
// Order (R-B1-4): nothing orders the pair (no binding, $MAP OPEN, no PDB set holds STLport clears, no constructor adjacency); pair order is a best guess from the one bound clear pair (0x009AACE0 map::clear < 0x009EF320 _Rb_tree::clear); bytes identical; correct if a binding appears:
//   lower = map::clear, higher = _Rb_tree::clear. Best-guess name (descriptive_names.tsv line).
// Was the stand-in free function CTCCarryable_OnKill over a local model (group-1 collision, 38 bodies on B_LIST).
#define FABLE_RETAIL_STLP_MAP
#include "engine/CEnginePrimitiveEnums.h"
#include "engine/CEngineSceneRenderStats.h"
#include "stlport/fable_map.h"

template void std::map<EEngineRenderLayer, CEngineSceneRenderStats>::clear();

