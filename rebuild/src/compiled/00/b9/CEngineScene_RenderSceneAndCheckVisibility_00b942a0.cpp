// CEngineScene::RenderSceneAndCheckVisibility(EEngineRenderLayer layer, const CEngineCamera& camera, EEngineOcclusionLayer occlusion, bool flag) -- render one layer with occlusion queries: set the occlusion-layer bit for this pass, let every scene map's top grid level render its clipped cells and check their visibility, then render the two loose primitive lists
// Leaf: ?RenderSceneAndCheckVisibility@CEngineScene@@QAEXW4EEngineRenderLayer@@ABVCEngineCamera@@W4EEngineOcclusionLayer@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B942A0, length 336 bytes (with int3 padding; body 0x14d), `ret 10h`.
// PDB: ?RenderSceneAndCheckVisibility@CEngineScene@@QAEXW4EEngineRenderLayer@@ABVCEngineCamera@@W4EEngineOcclusionLayer@@_N@Z
//   (catalogued "CEngineScene::RenderLayered", descriptive).
// Callees: map<long, CEngineSceneRenderStats>::operator[](const long&) @ 0x00B97B60, CEngineSceneGrid::
//   RenderCellClippedAndCheckVisibility(ulong, ulong, EEngineRenderLayer, ulong, const CEngineCamera&, bool,
//   CEngineSceneRenderStats&, EEngineOcclusionLayer, bool, bool&) @ 0x00B92950 (manifest signature), CEngineScene::
//   RenderPrimitiveList(CEngineInternalPrimitiveBase*, EEngineRenderLayer, const CEngineCamera&, CEngineSceneRenderStats&)
//   @ 0x00B91760 (landed).
// Layout: engine/CEngineScene.h and engine/CEngineSceneMap.h (CurrentOcclusionMask is set to `1 << (occlusion + 1)`).
// Shape: operator[] is the shared STLport map's (called out of line); the occlusion mask is re-read for every cell.
// RenderCellAndCheck is a helper of this file (static; the row expands it): no home in Fable.exe, name descriptive and in none of the three PDB
//   files. FableWin.pdb has no function between the two either: 0x02E1E7E0 (this function) calls RenderCellClippedAndCheckVisibility itself at
//   0x02E1EA8D, with a `bool` of the loop body set to false before GetGridLevel. Written like that here, 12 of the 321 bytes (0x77 to 0x82) stand
//   in another order: Fable.exe stores the zero behind all ten pushes.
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

static inline void RenderCellAndCheck(CEngineSceneGrid* grid, EEngineRenderLayer layer, unsigned long occlusionMask, const CEngineCamera& camera,
                                      CEngineSceneRenderStats& stats, EEngineOcclusionLayer occlusion, bool flag)
{
    bool visible = false;
    grid->RenderCellClippedAndCheckVisibility(0, 0, layer, occlusionMask, camera, false, stats, occlusion, flag, visible);
}

void CEngineScene::RenderSceneAndCheckVisibility(EEngineRenderLayer layer, const CEngineCamera& camera, EEngineOcclusionLayer occlusion, bool flag)
{
    CEngineSceneRenderStats& stats = RenderStats[layer];
    CurrentOcclusionMask = 1 << (occlusion + 1);
    if (MapsRenderLayerMask & layer) {
        for (CMapList::iterator outer = MapList.begin(); outer != MapList.end(); ++outer)
            for (CMapRow::iterator inner = outer->second.begin(); inner != outer->second.end(); ++inner)
                RenderCellAndCheck(inner->second->GetGridLevel(0), layer, CurrentOcclusionMask, camera, stats, occlusion, flag);
    }
    RenderPrimitiveList(FirstMovingPrimitive, layer, camera, stats);
    RenderPrimitiveList(FirstNonPersistentPrimitive, layer, camera, stats);
}
