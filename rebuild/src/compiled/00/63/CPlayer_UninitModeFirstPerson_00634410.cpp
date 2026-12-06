// CPlayer::UninitModeFirstPerson(EPlayerMode mode, CProcessedInput* input) -- leaving first-person mode: take the first-person and the two
//   camera input processes off the interface, push the camera manager's current manual mode, then leave the mode
// Leaf: ?UninitModeFirstPerson@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00634410, 88 bytes, thiscall `ret 8`: RemoveFromInterface 0x00A0D2D0 on InputProcessFirstPerson (+0x13C),
//   InputProcessRightStickLookAround (+0x170) and InputProcessCycleSpecialCameraModes (+0x174); the out pointer (the `push ecx` slot) nulled;
//   World (+0x1C) ->PCurrentGameCamera (+0x34) ->GetCameraManager(CGameCameraManager**) (CAIGameCameraBase vtable slot 9, `call [edx+24h]`);
//   when it returns true, CGameCameraManager::PushCurrentManualMode 0x006988B0; then RemoveMode(0x10) 0x00634190.
// Identity: Ego_r.pdb + FableWin.pdb ?UninitModeFirstPerson@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z; the CPlayer mode-table
//   initialiser 0x0121AF20 binds it (reloc_bindings.tsv). 0x10 = PLAYER_MODE_FIRST_PERSON. Same camera tail as the landed
//   UninitModeFirstPersonTargeting 0x00635B30 (`World->CameraSource->GetCameraManager(&camera)` there, a local model).
// Model: engine/CPlayer.h (input-process scoped_ptrs, World), engine/CWorld.h GetGameCamera (inline: PCurrentGameCamera +0x34),
//   engine/CAIGameCameraBase.h (GetCameraManager, slot 9), engine/CGameCameraManager.h PushCurrentManualMode (new declaration-only opt-in FABLE_RETAIL_CGAMECAMERAMANAGER_PUSHCURRENTMANUALMODE).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_INPUTPROCESSES
#define FABLE_RETAIL_PLAYER_REMOVEMODE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_CAINPUTPROCESS_REMOVEFROMINTERFACE
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CGAMECAMERAMANAGER
#define FABLE_RETAIL_CGAMECAMERAMANAGER_PUSHCURRENTMANUALMODE
#define FABLE_RETAIL_CWORLD
#include "engine/EPlayerMode.h"
#include "engine/CPlayer.h"
#include "engine/CInputProcessFirstPerson.h"
#include "engine/CInputProcessCameraLookAround.h"
#include "engine/CInputProcessCycleSpecialCameraModes.h"
#include "engine/CAIGameCameraBase.h"
#include "engine/CGameCameraManager.h"
#include "engine/CWorld.h"

void CPlayer::UninitModeFirstPerson(EPlayerMode mode, CProcessedInput* input)
{
    InputProcessFirstPerson->RemoveFromInterface();
    InputProcessRightStickLookAround->RemoveFromInterface();
    InputProcessCycleSpecialCameraModes->RemoveFromInterface();
    CGameCameraManager* camera = 0;
    if (World->GetGameCamera()->GetCameraManager(&camera))
        camera->PushCurrentManualMode();
    RemoveMode(PLAYER_MODE_FIRST_PERSON);
}