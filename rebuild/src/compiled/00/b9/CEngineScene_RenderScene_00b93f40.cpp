// CEngineScene::RenderScene(EEngineRenderLayer layer, const CEngineCamera& camera) -- render one layer: when any primitive of the layer lives in the grid, every scene map's top grid level renders its cells clipped to the camera; then the two loose primitive lists are rendered; all into the layer's render-stats record
// Leaf: ?RenderScene@CEngineScene@@QAEXW4EEngineRenderLayer@@ABVCEngineCamera@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B93F40, length 283 bytes (`ret 8`).
// Callees: map<EEngineRenderLayer, CEngineSceneRenderStats>::operator[] @ 0x00B97B60 (on +0x2c), CEngineSceneGrid::RenderCellClipped
// (unsigned long, unsigned long, EEngineRenderLayer, const CEngineCamera&, bool, CEngineSceneRenderStats&) @ 0x00B92500,
// CEngineScene::RenderPrimitiveList(CEngineInternalPrimitiveBase*, EEngineRenderLayer, const CEngineCamera&,
// CEngineSceneRenderStats&) @ 0x00B91760 (landed).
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

void CEngineScene::RenderScene(EEngineRenderLayer layer, const CEngineCamera& camera)
{
    CEngineSceneRenderStats& stats = RenderStats[layer];
    CurrentOcclusionMask = -1;
    if (MapsRenderLayerMask & layer) {
        for (CMapList::iterator outer = MapList.begin(); outer != MapList.end(); ++outer)
            for (CMapRow::iterator inner = outer->second.begin(); inner != outer->second.end(); ++inner)
                inner->second->GetGridLevel(0)->RenderCellClipped(0, 0, layer, camera, false, stats);
    }
    RenderPrimitiveList(FirstMovingPrimitive, layer, camera, stats);
    RenderPrimitiveList(FirstNonPersistentPrimitive, layer, camera, stats);
}
