// CTCCreatureModeManager::OnCreate() -- SetupDefaultMode()
// Leaf: ?OnCreate@CTCCreatureModeManager@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0073B110, 5 bytes (`jmp 0x0073AF60`), slot 4 of the class table 0x01268854 (RTTI .?AVCTCCreatureModeManager@@).
// Name: Ego_r.pdb and FableWin.pdb; so is the callee's, ?SetupDefaultMode@CTCCreatureModeManager@@AAEXXZ 0x0073AF60.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_CREATE_SLOTS
#include "engine/CTCCreatureModeManager.h"

void CTCCreatureModeManager::OnCreate()
{
    SetupDefaultMode();
}
