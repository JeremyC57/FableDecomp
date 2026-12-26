// CEnginePrimitiveRenderer::ResetVisibilityRatios() -- run a CEngineSceneEnumeratorResetVisibilityRatio for the primary view over every scene of the list
// Leaf: ?ResetVisibilityRatios@CEnginePrimitiveRenderer@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B320A0, 88 bytes. It expands the enumerator's constructor (0x00B36C00), so this file holds that one too; the row
//   0x00B36C00 only includes it.
// Class table 0x012A12F4 (CEngineSceneEnumeratorResetVisibilityRatio, 2 slots). The enumerator's destructor is made by the compiler: only ~CBaseClassNonCopyable runs.
#define FABLE_RETAIL_VT_CENGINESCENEENUMERATORRESETVISIBILITYRATIO
#define FABLE_RETAIL_CENGINESCENEENUMERATOR_CTOR_BODY
#define FABLE_RETAIL_CENGINESCENE_ENUMERATESCENE
#include "engine/CEngineSceneEnumeratorResetVisibilityRatio.h"
#include "engine/CEngineScene.h"

class CEnginePrimitiveRenderer { public:
    unsigned char   _pad[0x338];
    CEngineScene**  FirstScene;                    // +0x338 SceneList (Ego_r.pdb: CArray<CEngineScene*>)
    CEngineScene**  LastScene;                     // +0x33c
private:
    void ResetVisibilityRatios();
};

CEngineSceneEnumeratorResetVisibilityRatio::CEngineSceneEnumeratorResetVisibilityRatio(EEngineOcclusionLayer layer)   // 0x00B36C00
    : OcclusionLayer(layer)
{
}

void CEnginePrimitiveRenderer::ResetVisibilityRatios()
{
    CEngineSceneEnumeratorResetVisibilityRatio enumerator(OCCLUSION_LAYER_PRIMARY_VIEW);
    for (CEngineScene** scene = FirstScene; scene != LastScene; ++scene)
        (*scene)->EnumerateScene(enumerator);
}
