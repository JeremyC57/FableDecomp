// CMainGameComponent::BeginInputLoading(const CWideString& file_name) -- hand the game version and the file name to the input manager
// Leaf: ?BeginInputLoading@CMainGameComponent@@IAEXABVCWideString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0041627F, 23 bytes, `ret 4`; size-optimised TU. `this` is not read.
// Identity: calls CInputManager::StreamInputsFromFile 0x009F5E10; Ego_r.pdb has BeginInputSaving and BeginInputLoading back to back in this order, 23 bytes each,
//   as retail has 0x00416268 and 0x0041627F. Called only by CMainGameComponent::Run 0x004189C2.
#define FABLE_RETAIL_CMAINGAMECOMPONENT_INPUTRECORDING
#define FABLE_RETAIL_CINPUTMANAGER_STREAMINPUTS
#include "engine/CMainGameComponent.h"
#include "engine/CInputManager.h"
#pragma optimize("s", on)

extern CInputManager* GPInputManager;                      // 0x013B8388
extern CVersion GVersion;                                  // 0x013B85E4

void CMainGameComponent::BeginInputLoading(const CWideString& file_name)
{
    GPInputManager->StreamInputsFromFile(GVersion, file_name);
}
