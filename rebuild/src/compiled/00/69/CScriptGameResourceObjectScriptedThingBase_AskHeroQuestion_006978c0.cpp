// CGameCameraManager::RecentreCamera() -- recentre the camera mode in use: CurrentMode (+0x98)->Recentre(), NCameraModes::CBase vtable
//   slot 16, when a mode is set
// Leaf: ?RecentreCamera@CGameCameraManager@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006978C0, 16 bytes: `mov ecx,[ecx+98h] ; test ecx,ecx ; je ; mov eax,[ecx] ; jmp dword ptr [eax+40h]`,
//   then `ret` (a sibling call through the counted pointer's inline operator-> under the null test).
// Identity: Ego_r.pdb 0x006BE4C0 + FableWin.pdb 0x021FD460 ?RecentreCamera@CGameCameraManager@@QAEXXZ (public). Ego_r's donor order
//   TellEngineThatCameraHasMoved 0x006BE440 / RecentreCamera 0x006BE4C0 / GetInterpolatedCamera 0x006BE4E0 = retail 0x00697860 (landed;
//   reloc_bindings.tsv binds ?TellEngineThatCameraHasMoved@CGameCameraManager@@QAEX_N@Z there) / 0x006978C0 / 0x006978D0 (landed,
//   // Leaf: ?GetInterpolatedCamera@CGameCameraManager@@ABE?AVCCamera@@MABV2@0@Z). Caller: CWorld::EACentreCamera 0x006295A0 (on
//   GetCameraManager()'s result). Slot 16 of NCameraModes::CBase is Recentre (engine/NCameraModes_CBase.h; FableWin.pdb
//   ?Recentre@CPCMouseLook@NCameraModes@@UAEXXZ overrides it). Was the propagated free function AskHeroQuestion on a stand-in struct S
//   (catalog label CScriptGameResourceObjectScriptedThingBase::AskHeroQuestion, wrong).
// Header: engine/CGameCameraManager.h FABLE_RETAIL_CGAMECAMERAMANAGER (CurrentMode as the real CCountedPointer, as the landed sibling
//   GetCameraModeType 0x00697AB0) with FABLE_RETAIL_CGAMECAMERAMANAGER_RECENTRECAMERA (the declaration), engine/NCameraModes_CBase.h with
//   FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER (the include set of the landed 0x0084CDE0; the branch that declares the retail vtable in full: Recentre is slot 16, `jmp [eax+40h]`;
//   the default branch's VSLOTS block omits slots 5 / 7 / 8 / 12 / 15 and would put it at slot 11).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#include "engine/NCameraModes_CBase.h"
#define FABLE_RETAIL_CGAMECAMERAMANAGER
#define FABLE_RETAIL_CGAMECAMERAMANAGER_RECENTRECAMERA
#include "engine/CGameCameraManager.h"

void CGameCameraManager::RecentreCamera()
{
    if (CurrentMode.Get())
        CurrentMode->Recentre();
}
