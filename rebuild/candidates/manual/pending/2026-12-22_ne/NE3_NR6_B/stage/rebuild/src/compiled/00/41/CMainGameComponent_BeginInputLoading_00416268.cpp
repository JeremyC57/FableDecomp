// CMainGameComponent::BeginInputSaving(const CWideString& file_name) -- hand the game version and the file name to the input manager
// Leaf: ?BeginInputSaving@CMainGameComponent@@IAEXABVCWideString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00416268, 23 bytes, `ret 4`; size-optimised TU. `this` is not read.
// Identity: calls CInputManager::StreamInputsToFile 0x009F4CF0; Ego_r.pdb has BeginInputSaving and BeginInputLoading back to back in this order, 23 bytes each,
//   as retail has 0x00416268 and 0x0041627F. Called only by CMainGameComponent::Run 0x004189C2.
#define FABLE_RETAIL_CMAINGAMECOMPONENT_INPUTRECORDING
#define FABLE_RETAIL_CINPUTMANAGER_STREAMINPUTS
#include "engine/CMainGameComponent.h"
#include "engine/CInputManager.h"
#pragma optimize("s", on)

extern CInputManager* GPInputManager;                      // 0x013B8388
extern CVersion GVersion;                                  // 0x013B85E4

void CMainGameComponent::BeginInputSaving(const CWideString& file_name)
{
    GPInputManager->StreamInputsToFile(GVersion, file_name);
}
