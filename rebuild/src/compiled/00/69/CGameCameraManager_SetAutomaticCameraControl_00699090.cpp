// CGameCameraManager::SetAutomaticCameraControl() -- hand the camera back to the game: play the matching sound, push the current manual mode if the player had the camera, and clear both flags
// Leaf: ?SetAutomaticCameraControl@CGameCameraManager@@QAEXXZ
// Name: Ego_r.pdb and FableWin.pdb, public.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00699090.
// Callees: CCharString(const char*, long) 0x0099EBF0, CBaseIntelligentPointer::GetPItem 0x00A01B50 (the observed thing),
//   `anonymous namespace'::PlayCameraSoundThroughObservedThing 0x00698A30 (/Gr: thing in ecx, definition in edx), ~CCharString 0x0099EAE0,
//   PushCurrentManualMode 0x006988B0.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CGAMECAMERAMANAGER_FULL
#define FABLE_RETAIL_CGAMECAMERAMANAGER_HEIGHTLIMITS_PASS24
#define FABLE_RETAIL_CGAMECAMERAMANAGER_UPDATETRANSITIONS
#define FABLE_RETAIL_CGAMECAMERAMANAGER_SETAUTOMATICCAMERACONTROL
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingGameObject.h"
#include "engine/CWorld.h"
#include "engine/CCameraManagerDef.h"
#include "engine/CGameCameraManager.h"

namespace { void __fastcall PlayCameraSoundThroughObservedThing(const CThing* thing, const CCameraManagerDef& def, const CCharString& sound); }   // 0x00698A30

void CGameCameraManager::SetAutomaticCameraControl()
{
    if (!UsingCameraManually) {
        UsingCameraManually = false;
        PlayCameraSoundThroughObservedThing(PObservedThing.Get(), *PDef, "CAMERA_LIST_PUSH_ERROR");
    } else {
        PlayCameraSoundThroughObservedThing(PObservedThing.Get(), *PDef, "SET_AUTO_CONTROL");
        PushCurrentManualMode();
        BlockModeChange = false;
        UsingCameraManually = false;
    }
}
