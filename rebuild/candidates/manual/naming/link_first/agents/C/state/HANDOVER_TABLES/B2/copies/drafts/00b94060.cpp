// CEngineScene::RenderSceneShadowBuffer(EEngineRenderLayer layer, const CShadowClipVolume& volume) -- the shadow-buffer twin of RenderLayerCells 0x00B93F40: when any primitive of the layer lives in the grid, every scene map's top grid level renders its cells clipped to the shadow volume; then the two loose primitive lists are rendered against the volume; all into the layer's render-stats record
// Leaf: ?RenderSceneShadowBuffer@CEngineScene@@QAEXW4EEngineRenderLayer@@ABVCShadowClipVolume@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B94060, length 283 bytes (`ret 8`).
// Callees: map<long, CEngineSceneRenderStats>::operator[](const long&) @ 0x00B97B60 (on +0x2c), CEngineSceneGrid::
// RenderCellClippedShadowBuffer(unsigned long, unsigned long, EEngineRenderLayer, const CShadowClipVolume&, bool,
// CEngineSceneRenderStats&) @ 0x00B92660 (landed), the shadow overload of CEngineScene::RenderPrimitiveList @ 0x00B917E0 (landed).
// Layout: as the landed CEngineScene::ForEachUpdate 0x00B948E0 (MapList tree header at +0x04; outer node value = an inner
// tree whose nodes hold the CEngineSceneMap at +0x14; VC6-era node colour/parent/left/right/key/value) and the landed
// CEngineSceneMap models (GridLevels.first at +0x18, counted pointer object first). Scene fields (descriptive): the layer
// mask of grid-held primitives +0x1c, the two loose primitive lists +0x20/+0x24, the per-layer stats map +0x2c, the
// current-cell marker +0x44 (reset to -1).
// Shape: the map operator[] is visible as an instance of the shared header (without a body `layer` is re-read from its slot
// after every call instead of living in ebp, and the volume is not cached in edi); VC7.1 keeps the call. The stats reference is taken first (the key's address = the `layer` argument slot), the marker reset follows the
// call; `this` is parked in the `push ecx` frame slot while esi walks the inner trees; both ends are re-read every step.
class CShadowClipVolume;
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
    void RenderCellClippedShadowBuffer(unsigned long x, unsigned long y, EEngineRenderLayer layer, const CShadowClipVolume& volume,
                                       bool clipped, CEngineSceneRenderStats& stats);   // 0x00B92660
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
    long                          CurrentCell;    // +0x44
private:
    void RenderPrimitiveListToShadowBuffer(CEngineInternalPrimitiveBase* list, EEngineRenderLayer layer, const CShadowClipVolume& volume,
                             CEngineSceneRenderStats& stats);   // 0x00B917E0
public:
    void RenderSceneShadowBuffer(EEngineRenderLayer layer, const CShadowClipVolume& volume);
};

void CEngineScene::RenderSceneShadowBuffer(EEngineRenderLayer layer, const CShadowClipVolume& volume)
{
    CEngineSceneRenderStats& stats = LayerStats[layer];
    CurrentCell = -1;
    if (GridLayerMask & layer) {
        for (COuterNode* outer = MapListHead->Left; outer != MapListHead; outer = Next(outer))
            for (CMapNode* inner = outer->Maps.Head->Left; inner != outer->Maps.Head; inner = Next(inner))
                inner->Data->GridLevelsFirst->m_pObject->RenderCellClippedShadowBuffer(0, 0, layer, volume, false, stats);
    }
    RenderPrimitiveListToShadowBuffer(PrimitiveListA, layer, volume, stats);
    RenderPrimitiveListToShadowBuffer(PrimitiveListB, layer, volume, stats);
}
