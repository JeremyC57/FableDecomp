// CSpawnedFuncBase::SetFuncAsPaused(bool paused) -- stores whether the thread is paused
// Leaf: ?SetFuncAsPaused@CSpawnedFuncBase@@QAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F359F0, 10 bytes, `ret 4`.
// Name: Ego_r.pdb, Ego_d.pdb and FableWin.pdb; +0x28 is FuncPaused. Callers: CScriptBase::OnRegionLoaded 0x00CB7B00, OnRegionUnloaded 0x00CB7B60, OnScriptedEntityActivated 0x00CB8960 and OnScriptedEntityDeactivated 0x00CB88B0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CSpawnedFuncBase.h"

void CSpawnedFuncBase::SetFuncAsPaused(bool paused)
{
    FuncPaused = paused;
}
