// CEngineScene::RenderEntireScene(EEngineRenderLayer layer) -- render one layer without culling: every scene map's top grid level renders all its cells into the layer's stats, then each moving primitive of the layer is rendered through its type's primitive manager and stamped with the frame number when it drew
// Leaf: ?RenderEntireScene@CEngineScene@@QAEXW4EEngineRenderLayer@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B943F0, length 336 bytes (with int3 padding; body 0x14a), `ret 4`.
// PDB: ?RenderEntireScene@CEngineScene@@QAEXW4EEngineRenderLayer@@@Z (catalogued "CEngineSceneGrid::RenderAll", propagated).
// Callees: map<long, CEngineSceneRenderStats>::operator[](const long&) @ 0x00B97B60 (on +0x2c), CEngineSceneGrid::
//   RenderCellAll(unsigned long, unsigned long, EEngineRenderLayer, CEngineSceneRenderStats&) @ 0x00B92C20, the primitive
//   manager's virtual RenderPrimitive(CEngineInternalPrimitiveBase&, EEngineRenderLayer, CEngineSubPrimitiveChain&)
//   (slot 7, +0x1c; see 0x00BC6340) on the type table @ 0x01436E84 (PrimitiveManagers +0x10); the engine frame counter
//   @ 0x0143B8D8.
// Layout: the shared headers of CEngineScene, CEngineSceneMap, CEngineInternalPrimitiveBase and CEngineSubPrimitiveChain.
// Shape: as 0x00B93F40, with operator[] of the shared STLport map, called out of line (its visible body keeps `layer` in ebp); the chain
//   local reuses the dead stats slot and is zeroed per primitive.
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CENGINESCENERENDERSTATS_CTOR
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_NEXT_PASS23
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_RENDERLIST
#define FABLE_RETAIL_CENGINESCENE_GETMAPAT
#define FABLE_RETAIL_CENGINESCENE_RENDERSTATS
#define FABLE_RETAIL_CARRAY_ORIGINAL_AT_VECTOR_INDEX_PASS22
#define FABLE_RETAIL_CENGINESCENEMAP_SCENE_RENDER
#include "engine/CEngineScene.h"
#include "engine/CEngineSceneMap.h"
#include "engine/CEngineInternalPrimitiveBase.h"
#include "engine/CEngineSubPrimitiveChain.h"
#include "engine/CEnginePrimitiveManager.h"
#include "engine/CEnginePrimitiveTypeInfo.h"
namespace NEngineInternal { extern CEnginePrimitiveTypeInfo* GPPrimitiveTypeInfo; }   // 0x01436E84
typedef std::map<long, CCountedPointer<CEngineSceneMap> > CMapRow;
typedef std::map<long, CMapRow> CMapList;

void CEngineScene::RenderEntireScene(EEngineRenderLayer layer)
{
    CEngineSceneRenderStats& stats = RenderStats[layer];
    CurrentOcclusionMask = -1;
    if (MapsRenderLayerMask & layer) {
        for (CMapList::iterator outer = MapList.begin(); outer != MapList.end(); ++outer)
            for (CMapRow::iterator inner = outer->second.begin(); inner != outer->second.end(); ++inner)
                inner->second->GetGridLevel(0)->RenderCellAll(0, 0, layer, stats);
    }
    CEngineInternalPrimitiveBase* primitive = FirstMovingPrimitive;
    while (primitive) {
        if (primitive->GetRenderLayerMask() & layer) {
            CEnginePrimitiveManager* manager = NEngineInternal::GPPrimitiveTypeInfo->PrimitiveManagers[primitive->GetType()];
            CEngineSubPrimitiveChain chain;
            if (manager->RenderPrimitive(*primitive, layer, chain) == 2)
                primitive->SetAsRendered();
            primitive = primitive->GetNextPrimitive();
        }
        else
            primitive = primitive->GetNextLayerMask();
    }
}
