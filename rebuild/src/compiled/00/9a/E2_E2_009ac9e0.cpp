// CDefinitionManager::ScrambleDefs(bool) -- does nothing in Fable.exe
// Leaf: ?ScrambleDefs@CDefinitionManager@@QAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009AC9E0, 3 bytes, `ret 4`. CMainGameComponent::Run 0x004189C2 calls it at the end of each frame.
// Name: Ego_r.pdb and FableWin.pdb; the call stands at the same place of Run in FableWin.exe.
#define FABLE_RETAIL_CDEFINITIONMANAGER_SCRAMBLEDEFS_DECL
#include "engine/CDefinitionManager.h"

void CDefinitionManager::ScrambleDefs(bool)
{
}
