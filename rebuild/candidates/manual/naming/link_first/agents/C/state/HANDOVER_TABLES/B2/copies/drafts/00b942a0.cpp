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
// Layout: as the landed sibling CEngineScene::RenderLayerCells 0x00B93F40 (the +0x44 word is the current occlusion mask,
//   PDB CurrentOcclusionMask, here set to `1 << (occlusion + 1)`).
// Shape: operator[] is the shared STLport map's (called out of line); the per-cell visibility bool is a block
//   local of an inline grid wrapper (its zero store then lands after all ten pushes, as in retail; a loop-body local is
//   stored between the pushes); the occlusion mask is re-read for every cell.
class CEngineCamera;
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#include <new>
#include "stlport/fable_map.h"
class CEngineSceneRenderStats {                 // 28 bytes (Ego_r.pdb)
public:
    unsigned long StaticPrimitivesRendered;     // +0x00
    unsigned long MovingPrimitivesRendered;     // +0x04
    unsigned long StaticPrimitivesTouched;      // +0x08
    unsigned long MovingPrimitivesTouched;      // +0x0c
    unsigned long VisibleCells;                 // +0x10
    unsigned long BoundingBoxTests;             // +0x14
    unsigned long BoundingSphereTests;          // +0x18
    CEngineSceneRenderStats()
        : StaticPrimitivesRendered(0), MovingPrimitivesRendered(0), StaticPrimitivesTouched(0),
          MovingPrimitivesTouched(0), VisibleCells(0), BoundingBoxTests(0), BoundingSphereTests(0) { }
};
enum EEngineRenderLayer { };
enum EEngineOcclusionLayer { };
class CEngineInternalPrimitiveBase;

class CEngineSceneGrid { public:
    bool RenderCellClippedAndCheckVisibility(unsigned long x, unsigned long y, EEngineRenderLayer layer, unsigned long occlusionMask,
                                             const CEngineCamera& camera, bool clipped, CEngineSceneRenderStats& stats,
                                             EEngineOcclusionLayer occlusion, bool flag, bool& visible);   // 0x00B92950
    void RenderCellAndCheck(EEngineRenderLayer layer, unsigned long occlusionMask, const CEngineCamera& camera, CEngineSceneRenderStats& stats,
                            EEngineOcclusionLayer occlusion, bool flag)
    {
        bool visible = false;
        RenderCellClippedAndCheckVisibility(0, 0, layer, occlusionMask, camera, false, stats, occlusion, flag, visible);
    }
};
struct CGridPointer { CEngineSceneGrid* m_pObject; long* m_pCount; };
class CEngineSceneMap { public:
    unsigned char  _pad[0x18];
    CGridPointer*  GridLevelsFirst;               // +0x18 (GridLevels.first)
};

struct CMapNode { unsigned long Colour; CMapNode *Parent, *Left, *Right; long Key; CEngineSceneMap* Data; void* Info; };
struct CMapTree { CMapNode* Head; unsigned long Count; };
struct COuterNode { unsigned long Colour; COuterNode *Parent, *Left, *Right; long Key; CMapTree Maps; };
template <class T> static T* Next(T* node)
{
    if (node->Right) { node = node->Right; while (node->Left) node = node->Left; }
    else { T* parent = node->Parent; while (node == parent->Right) { node = parent; parent = parent->Parent; } if (node->Right != parent) node = parent; }
    return node;
}

// The map's operator[] 0x00B97B60 is an instance of stlport/fable_map.h (as in its own row), out of line in retail.
typedef std::map<EEngineRenderLayer, CEngineSceneRenderStats> CRenderStatsMap;

class CEngineScene { public:
    unsigned long                 Base;           // +0x00
    COuterNode*                   MapListHead;    // +0x04
    unsigned long                 MapListCount;   // +0x08
    unsigned char                 _pad0c[0x10];
    unsigned long                 GridLayerMask;  // +0x1c
    CEngineInternalPrimitiveBase* PrimitiveListA; // +0x20
    CEngineInternalPrimitiveBase* PrimitiveListB; // +0x24
    unsigned char                 _pad28[4];
    CRenderStatsMap               LayerStats;     // +0x2c
    unsigned char                 _pad38[0x0c];
    unsigned long                 CurrentOcclusionMask;   // +0x44
private:
    void RenderPrimitiveList(CEngineInternalPrimitiveBase* list, EEngineRenderLayer layer, const CEngineCamera& camera,
                             CEngineSceneRenderStats& stats);   // 0x00B91760
public:
    void RenderSceneAndCheckVisibility(EEngineRenderLayer layer, const CEngineCamera& camera, EEngineOcclusionLayer occlusion, bool flag);
};

void CEngineScene::RenderSceneAndCheckVisibility(EEngineRenderLayer layer, const CEngineCamera& camera, EEngineOcclusionLayer occlusion, bool flag)
{
    CEngineSceneRenderStats& stats = LayerStats[layer];
    CurrentOcclusionMask = 1 << (occlusion + 1);
    if (GridLayerMask & layer) {
        for (COuterNode* outer = MapListHead->Left; outer != MapListHead; outer = Next(outer)) {
            for (CMapNode* inner = outer->Maps.Head->Left; inner != outer->Maps.Head; inner = Next(inner)) {
                inner->Data->GridLevelsFirst->m_pObject->RenderCellAndCheck(layer, CurrentOcclusionMask, camera, stats, occlusion, flag);
            }
        }
    }
    RenderPrimitiveList(PrimitiveListA, layer, camera, stats);
    RenderPrimitiveList(PrimitiveListB, layer, camera, stats);
}