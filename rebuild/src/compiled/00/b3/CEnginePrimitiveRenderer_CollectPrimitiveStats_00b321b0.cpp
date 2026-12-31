// Leaf: ?CollectPrimitiveStatsForArea@CEnginePrimitiveRenderer@@QBEXAAV?$map@KKU?$less@K@std@@V?$allocator@U?$pair@$$CBKK@std@@@2@@std@@ABVC2DBoxF@@W4EEnginePrimitiveStatIndex@@K@Z
// CEnginePrimitiveRenderer::CollectPrimitiveStats(map* destination, const C2DBoxF& area, EEnginePrimitiveStatIndex statIndex, unsigned long statFlags) -- build a primitive-stats enumerator on the stack and run it over every scene in SceneList
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B321B0, length 120 bytes (+ int3 padding).
// Callees: CEngineScenePrimitiveStatsEnumerator::CEngineScenePrimitiveStatsEnumerator(map*, const C2DBoxF&, EEnginePrimitiveStatIndex, unsigned long)
// @ 0x00BACA20 (out of line; vtable 0x012A534C), CEngineScene::Enumerate(CBase& enumerator) @ 0x00B93290 (the same callee as the landed
// CEnginePrimitiveRenderer::ResetVisibilityRatios @ 0x00B320A0), CBaseClassNonCopyable::~CBaseClassNonCopyable() @ 0x0099A300 (the enumerator has no destructor of its own).
// Label correction: the manifest's "CEngine::CollectPrimitiveStats" belongs to CEnginePrimitiveRenderer: the vector at +0x338 is the PDB
// SceneList (CArray<CEngineScene*> at PDB +0x33c, retail 4 bytes lower as in ResetVisibilityRatios); CEngine is only 0x188 bytes.
// Shape: the 0x20-byte enumerator in the frame, its four constructor arguments forwarded in order; an index loop bounded by the
// re-computed unsigned size (`jbe` entry, `jb` back edge), each scene read through STLport `*(begin() + i)`; the base destructor last.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_VT_CENGINESCENEENUMERATOR
#define FABLE_RETAIL_CENGINESCENE_ENUMERATESCENE
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER_SCENELIST
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER_COLLECTPRIMITIVESTATSFORAREA_ONE
#include "engine/CArray.h"
#include "stlport/fable_map.h"
#include "engine/CEnginePrimitiveRenderer.h"
#include "engine/CEngineScene.h"
#include "engine/CEngineSceneEnumerator.h"
class C2DBoxF { public:
    float TLX, TLY, BRX, BRY;
};
class CEngineScenePrimitiveStatsEnumerator : public CEngineSceneEnumerator {   // 0x20 bytes, vtable 0x012A534C
    std::map<unsigned long, unsigned long>* Destination;          // +0x04
    C2DBoxF                                 Area;                 // +0x08
    EEnginePrimitiveStatIndex               StatIndex;            // +0x18
    unsigned long                           StatFlags;            // +0x1c
public:
    CEngineScenePrimitiveStatsEnumerator(std::map<unsigned long, unsigned long>& destination, const C2DBoxF& area, EEnginePrimitiveStatIndex statIndex, unsigned long statFlags);   // 0x00BACA20
    virtual void ProcessPrimitive(CEngineInternalPrimitiveBase& primitive);
};

void CEnginePrimitiveRenderer::CollectPrimitiveStatsForArea(std::map<unsigned long, unsigned long>& stats, const C2DBoxF& area, EEnginePrimitiveStatIndex index, unsigned long flags) const
{
    CEngineScenePrimitiveStatsEnumerator enumerator(stats, area, index, flags);
    for (unsigned long i = 0; i < SceneList.size(); ++i)
        SceneList[i]->EnumerateScene(enumerator);
}
