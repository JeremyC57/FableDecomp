// CWorld::EACentreCamera(const CGameEvent* event) -- game-event action: recentre the camera of the current game camera's manager
// Leaf: ?EACentreCamera@CWorld@@QAEXPBVCGameEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006295A0, 25 bytes, `ret 4`: `push ecx ; mov ecx,[ecx+34h] ; mov eax,[ecx] ; lea edx,[esp] ; push edx ;
//   call [eax+24h] ; mov ecx,[esp] ; call 0x006978C0 ; pop ecx` -- PCurrentGameCamera (+0x34)'s GetCameraManager(CGameCameraManager**) (slot 9)
//   into a local, then the manager's RecentreCamera.
// Identity: Ego_r.pdb + FableWin.pdb ?EACentreCamera@CWorld@@QAEXPBVCGameEvent@@@Z; the landed CMainGameComponent::EventDispatch initialiser
//   0x0121B9B0 binds this spelling (reloc_bindings.tsv).
// Callees: CAIGameCameraBase::GetCameraManager(CGameCameraManager**) (virtual slot 9, engine/CAIGameCameraBase.h), CGameCameraManager::RecentreCamera()
//   0x006978C0 (Ego_r.pdb + FableWin.pdb ?RecentreCamera@CGameCameraManager@@QAEXXZ; Ego_r donor order puts it between TellEngineThatCameraHasMoved
//   and GetInterpolatedCamera = retail 0x00697860 / 0x006978D0). The landed row 0x006978C0 defines it as the propagated free function
//   AskHeroQuestion (NAME_FIXES.tsv): until that row is respelt this relocation names a symbol no landed row defines.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CGAMECAMERAMANAGER
#define FABLE_RETAIL_CGAMECAMERAMANAGER_RECENTRECAMERA
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_EVENTACTIONS
#define FABLE_RETAIL_CWORLD_EVENTDISPATCH
#include "engine/CAIGameCameraBase.h"
#include "engine/CGameCameraManager.h"
#include "engine/CGameEvent.h"
#include "engine/CWorld.h"

void CWorld::EACentreCamera(const CGameEvent* event)
{
    CGameCameraManager* manager;
    PCurrentGameCamera->GetCameraManager(&manager);
    manager->RecentreCamera();
}