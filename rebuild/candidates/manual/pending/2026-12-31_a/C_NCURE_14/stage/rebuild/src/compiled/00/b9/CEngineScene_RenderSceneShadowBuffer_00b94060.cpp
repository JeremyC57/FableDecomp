// CEngineScene::RenderSceneShadowBuffer(EEngineRenderLayer layer, const CShadowClipVolume& volume) -- the shadow-buffer twin of RenderLayerCells 0x00B93F40: when any primitive of the layer lives in the grid, every scene map's top grid level renders its cells clipped to the shadow volume; then the two loose primitive lists are rendered against the volume; all into the layer's render-stats record
// Leaf: ?RenderSceneShadowBuffer@CEngineScene@@QAEXW4EEngineRenderLayer@@ABVCShadowClipVolume@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B94060, length 283 bytes (`ret 8`).
// Callees: map<long, CEngineSceneRenderStats>::operator[](const long&) @ 0x00B97B60 (on +0x2c), CEngineSceneGrid::
// RenderCellClippedShadowBuffer(unsigned long, unsigned long, EEngineRenderLayer, const CShadowClipVolume&, bool,
// CEngineSceneRenderStats&) @ 0x00B92660 (landed), the shadow overload of CEngineScene::RenderPrimitiveList @ 0x00B917E0 (landed).
// Layout: engine/CEngineScene.h (MapList, MapsRenderLayerMask, the two primitive lists, RenderStats, CurrentOcclusionMask reset to -1)
// and engine/CEngineSceneMap.h (GridLevels). Ego_r.pdb / FableWin.pdb classes; the trees are walked with the map iterators.
// Shape: the map operator[] is visible as an instance of the shared header (without a body `layer` is re-read from its slot
// after every call instead of living in ebp, and the volume is not cached in edi); VC7.1 keeps the call. The stats reference is taken first (the key's address = the `layer` argument slot), the marker reset follows the
// call; `this` is parked in the `push ecx` frame slot while esi walks the inner trees; both ends are re-read every step.
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CENGINESCENERENDERSTATS_CTOR
#define FABLE_RETAIL_CENGINESCENE_GETMAPAT
#define FABLE_RETAIL_CENGINESCENE_RENDERSCENE
#define FABLE_RETAIL_CENGINESCENE_RENDERSTATS
#define FABLE_RETAIL_CARRAY_ORIGINAL_AT_VECTOR_INDEX_PASS22
#define FABLE_RETAIL_CENGINESCENEMAP_SCENE_RENDER
#include "engine/CEngineScene.h"
#include "engine/CEngineSceneMap.h"
typedef std::map<long, CCountedPointer<CEngineSceneMap> > CMapRow;
typedef std::map<long, CMapRow> CMapList;

void CEngineScene::RenderSceneShadowBuffer(EEngineRenderLayer layer, const CShadowClipVolume& volume)
{
    CEngineSceneRenderStats& stats = RenderStats[layer];
    CurrentOcclusionMask = -1;
    if (MapsRenderLayerMask & layer) {
        for (CMapList::iterator outer = MapList.begin(); outer != MapList.end(); ++outer)
            for (CMapRow::iterator inner = outer->second.begin(); inner != outer->second.end(); ++inner)
                inner->second->GetGridLevel(0)->RenderCellClippedShadowBuffer(0, 0, layer, volume, false, stats);
    }
    RenderPrimitiveListToShadowBuffer(FirstMovingPrimitive, layer, volume, stats);
    RenderPrimitiveListToShadowBuffer(FirstNonPersistentPrimitive, layer, volume, stats);
}
