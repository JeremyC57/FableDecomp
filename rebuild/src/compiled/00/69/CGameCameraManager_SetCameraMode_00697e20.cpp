// CGameCameraManager::SetCameraMode(CCountedPointer<NCameraModes::CBase> mode) -- take the new mode by value: kill the current mode and hand its
//   persistent data on, initialise and adopt the new mode, drop the pending mode, cut the engine camera on a single cut, and tell the engine
//   the camera moved when preloading
// Leaf: ?SetCameraMode@CGameCameraManager@@QAEXV?$CCountedPointer@VCBase@NCameraModes@@@@@Z
// Name (NFB12 run cam, 2026-12-08; acctB_b12b14, NAME_FIXES_QUEUE): Ego_r.pdb 0x006BEB80 + FableWin.pdb 0x022026D0
//   ?SetCameraMode@CGameCameraManager@@QAEXV?$CCountedPointer@VCBase@NCameraModes@@@@@Z (the spelling the landed 0x006987A0 / 0x0069A2A0 /
//   0x00699E60 bind); was ?SetCameraMode@CGameCameraManager@@QAEXU?$CModePointer@VCBase@NCameraModes@@@@@Z. The row-local CModePointer /
//   CModeOwner models are replaced by the shared engine/CCountedPointer.h (already in this TU through engine/CGameCameraManager.h; its
//   default members: copy, ShareData assignment, Reset, destructor); the other row-local models stay.
// Native SetCameraMode: counted-pointer by-value ownership and pending reset.
// Actual donor manager/World headers retained under aliases: CurrentMode9C->98,
// PendingA4->A0, SingleCutBC->B0, CameraPreloadF4->E8; World script38->2C.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY   // the stored deleter is 0x0056C0F0's (no copy here)
#define CGameCameraManager CGameCameraManagerDonor
#define CWorld CWorldDonor
#include "engine/CGameCameraManager.h"
#include "engine/CWorld.h"
#undef CWorld
#undef CGameCameraManager
#include "engine/CGameScriptInterface.h"
#include "engine/CCountedPointer.h"
#include <string.h>
namespace NCameraModes {class CBase { public:void Die();void TransferPersistantBaseData(const CBase&);void Init();};}
// NF47 (round 7): 0x013B86A0 is ?PMainGameComponent@CMainGameComponent@@1PAV1@A (protected static, read through the inline
//   CMainGameComponent::Get(), engine/CMainGameComponent.h), its display engine (PDisplayEngine +0x28, GetDisplayEngine()) and that engine's Engine3D +0x2C
//   (Get3DEngine()), whose slot 58 is CIEngine::ChangeCameraAngle() (engine/CIEngine.h); was read as a CGameScriptInterface* at +0x2C
//   with a member-function pointer copied out of its vtable; was the stand-in CModeGlobalRoot* gModeGlobalRoot with its CModeWorld stand-in.
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_DISPLAYENGINE
#define FABLE_RETAIL_CDISPLAYENGINE_GET3DENGINE
#define FABLE_RETAIL_CIENGINE
#include "engine/CIEngine.h"
#include "engine/CDisplayEngine.h"
#include "engine/CMainGameComponent.h"
class CGameCameraManager { public:
 unsigned char Prefix[0x98];CCountedPointer<NCameraModes::CBase> CurrentMode,PendingMode;
 unsigned char BetweenModesAndCut[8];bool SingleCut;unsigned char BetweenCutAndPreload[0x37];bool CameraPreload,FastMode;
 void TellEngineThatCameraHasMoved(bool); //00697860
 void SetCameraMode(CCountedPointer<NCameraModes::CBase>);
};
#ifdef _MSC_VER
typedef char Mode98[offsetof(CGameCameraManager,CurrentMode)==0x98?1:-1];
typedef char CutB0[offsetof(CGameCameraManager,SingleCut)==0xb0?1:-1];
typedef char PreloadE8[offsetof(CGameCameraManager,CameraPreload)==0xe8?1:-1];
#endif
void CGameCameraManager::SetCameraMode(CCountedPointer<NCameraModes::CBase> mode){
 if(mode.Data){if(CurrentMode.Data){CurrentMode.Data->Die();mode.Data->TransferPersistantBaseData(*CurrentMode.Data);}mode.Data->Init();CurrentMode=mode;}
 PendingMode.Reset(0);
 if(SingleCut)CMainGameComponent::Get()->GetDisplayEngine().Get3DEngine().ChangeCameraAngle();
 if(CameraPreload)TellEngineThatCameraHasMoved(FastMode);
}