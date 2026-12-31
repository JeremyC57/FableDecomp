// CEngineScene::CheckVisibility(EEngineOcclusionLayer layer, bool force) -- for every scene map, collect the occlusion results of its top grid level (cell 0,0) with the scene's group delay and minimum group size
// Leaf: ?CheckVisibility@CEngineScene@@QAEXW4EEngineOcclusionLayer@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B93CC0, 198 bytes, thiscall, `ret 8`.
// Identity: Ego_r.pdb ?CheckVisibility@CEngineScene@@QAEXW4EEngineOcclusionLayer@@_N@Z; no direct callers in retail
//   (kept by the linker). Catalog "CEngineScene_CheckVisibilityAllCells" is descriptive.
// Callees: CEngineSceneGrid::CheckVisibilityResults(layer, 0, 0, delay, min size, force) 0x00B939E0 (result unused).
// Layout: as the landed CEngineScene::RenderLayerCells 0x00B93F40 / ForEachUpdate 0x00B948E0 (MapList tree header at +0x04,
//   STLport node colour/parent/left/right/key/value; inner tree header at outer node +0x14; the CEngineSceneMap at inner
//   node +0x14; GridLevels.first at +0x18, counted pointer object first). Ego_r.pdb CEngineScene less 4 bytes after the
//   12-byte STLport MapList: FirstMovingPrimitive +0x20, OcclusionGroupDelay +0x48, OcclusionMinGroupSize +0x4c.
//   No engine header exists for CEngineScene, so `this` is a local model.
// Shape: two nested in-order tree walks with the STLport `_M_increment` inlined (the landed `Next` template); both
//   ends are re-read every step; the grid is the map's first (finest-level) counted grid pointer.
#include "engine/EEngineOcclusionLayer.h"
class CEngineInternalPrimitiveBase;
class CEngineSceneEnumerator;

class CEngineSceneGrid { public:
    void EnumeratePrimitives(unsigned long x, unsigned long y, CEngineSceneEnumerator& enumerator);   // 0x00B92250
    void InvalidateBoundingBoxAndDrawDistance(unsigned long x, unsigned long y, bool all);           // 0x00B91CA0
    bool CheckVisibilityResults(EEngineOcclusionLayer layer, unsigned long x, unsigned long y, unsigned long groupDelay,
                                unsigned long minGroupSize, bool force);                           // 0x00B939E0
};
struct CGridPointer { CEngineSceneGrid* m_pObject; long* m_pCount; };   // CCountedPointer<CEngineSceneGrid>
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

class CEngineScene { public:
    unsigned long Base;                           // +0x00
    COuterNode*   MapListHead;                    // +0x04
    unsigned long MapListCount;                   // +0x08
    unsigned char _pad0c[0x3c];
    unsigned long OcclusionGroupDelay;            // +0x48
    unsigned long OcclusionMinGroupSize;          // +0x4c
    void CheckVisibility(EEngineOcclusionLayer layer, bool force);
};

void CEngineScene::CheckVisibility(EEngineOcclusionLayer layer, bool force)
{
    for (COuterNode* outer = MapListHead->Left; outer != MapListHead; outer = Next(outer))
        for (CMapNode* inner = outer->Maps.Head->Left; inner != outer->Maps.Head; inner = Next(inner))
            inner->Data->GridLevelsFirst->m_pObject->CheckVisibilityResults(layer, 0, 0, OcclusionGroupDelay, OcclusionMinGroupSize, force);
}