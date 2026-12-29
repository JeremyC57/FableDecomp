// CProfileManager::Update() -- does nothing in Fable.exe
// Leaf: ?Update@CProfileManager@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009F8C10, 1 byte. CMainGameComponent::Run 0x004189C2 calls it for the profile manager of the system manager.
// Name: Ego_r.pdb and FableWin.pdb; the call stands at the same place of Run in FableWin.exe.
#include "engine/CProfileManager.h"

void CProfileManager::Update()
{
}
