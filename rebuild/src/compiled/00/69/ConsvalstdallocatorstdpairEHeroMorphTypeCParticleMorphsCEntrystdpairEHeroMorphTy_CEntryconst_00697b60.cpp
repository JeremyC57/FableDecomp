// CGameCameraManager::SetLeftStickLookAroundVector(const C2DVector&) -- forward to the current camera mode (CurrentMode +0x98)
// Leaf: ?SetLeftStickLookAroundVector@CGameCameraManager@@QAEXABVC2DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00697B60, 11 bytes (`mov ecx,[ecx+98h] ; jmp 0x0084CF60`).
// Names: Ego_r.pdb / FableWin.pdb, next to SetRightStickLookAroundVector (landed 0x00697B10); callee landed as SetLeftStickLookAround@CBase@NCameraModes.
// Layout: engine/CGameCameraManager.h (CurrentMode +0x98, a CCountedPointer<NCameraModes::CBase>).
// B_SH_VECOVF_POD (2026-12-22): the row leaves the shared stand-in T::Run for its PDB name, on the shared headers. Bytes unchanged.
#define FABLE_RETAIL_CGAMECAMERAMANAGER_FULL
#define FABLE_RETAIL_CGAMECAMERAMANAGER_SETLEFTSTICKLOOKAROUND
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#include "engine/CGameCameraManager.h"
#include "engine/NCameraModes_CBase.h"

void CGameCameraManager::SetLeftStickLookAroundVector(const C2DVector& vector)
{
    CurrentMode->SetLeftStickLookAround(vector);
}
