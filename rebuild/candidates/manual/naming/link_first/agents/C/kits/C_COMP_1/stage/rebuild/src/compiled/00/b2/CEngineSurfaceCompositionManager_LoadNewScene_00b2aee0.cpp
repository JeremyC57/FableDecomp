// CEngineSurfaceCompositionManager::LoadNewScene(const CEngineComponentLoadNewSceneParams&) -- tells the bank of completed surfaces that the scene changes
// Leaf: ?LoadNewScene@CEngineSurfaceCompositionManager@@UAE_NABVCEngineComponentLoadNewSceneParams@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B2AEE0, 16 bytes; `this` is the CEngineComponent subobject (+0x7C). Slot 3 of vftable 0x012A1200; Ego_r.pdb and FableWin.pdb.
//   Was ?LoadNewScene@CEngineSurfaceCompositionManager_Methods@@QAEDH@Z.
#define FABLE_RETAIL_VT_CENGINESURFACECOMPOSITIONMANAGER
#define FABLE_RETAIL_CENGINESURFACECOMPOSITIONMANAGER_BANKS
#include "engine/CEngineSurfaceCompositionManager.h"
bool CEngineSurfaceCompositionManager::LoadNewScene(const CEngineComponentLoadNewSceneParams&)
{
    CompletedBankFile.ChangeScene();
    return false;
}
