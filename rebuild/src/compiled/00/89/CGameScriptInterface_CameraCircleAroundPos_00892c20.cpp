// CGameScriptInterface::CameraCircleAroundPos(const C3DVector&, const C3DVector&, float) const -- hand the camera manager a scripted dolly mode circling a position at an offset
// Leaf: ?CameraCircleAroundPos@CGameScriptInterface@@UBEXABVC3DVector@@0M@Z
// Naming (NF157, 2026-11-20; PRIORITY q11649): in place in the row's own local CCountedPointer model: the count block's deleter 0x005ECF50 is
//   FableWin.pdb ?DeleteData@?$CCountedPointer@VCScriptModuleBase@NCameraModes@@@@SIXPAX@Z (the self row 0x005ECF50's leaf; was the stand-in
//   ?DeleteObject@?$CCountedPointer@VCScriptModuleBase@NCameraModes@@@@SIXPAX@Z). Declaration only.
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe @ 0x00892C20, 204 bytes, `ret 0xc`; Ego_r.pdb same symbol.
// Body: World (+0x04)->PCurrentGameCamera (+0x34)->GetCameraManager(&manager) (slot 9); manager->SetScriptedCameraMode(
// CCountedPointer<CScriptModuleBase>(new CScriptModuleDolly(pos, offset, time))) -- operator new 0x00BFEA1A (0x68 bytes);
// inline ctor: base CScriptModuleBase() 0x005ED070, vptr 0x01278160 (RTTI NCameraModes::CScriptModuleDolly), PosAround,
// DollyVector, TimeFor360Turn. Twin of the matched 0x00892B50.
// Layout: Ego_r.pdb CScriptModuleDolly (0x68): PosAround +0x4c, DollyVector +0x58, TimeFor360Turn +0x64.
// Shape: /O2 (16-aligned entry); __forceinline CCountedPointer(T*) handing Object to the info block; C3DVector user copy
// ctor (direct-offset member copies).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CGAMECAMERAMANAGER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NCAMERAMODES_CSCRIPTMODULE_CONSTRUCTORS
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_JACKDRAGON_HOT_CTORS_PASS27
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CThing.h"
#include "engine/CWorld.h"
#include "engine/CAIGameCameraBase.h"
#include "engine/CGameCameraManager.h"
#include "engine/CCountedPointer.h"
#include "engine/NCameraModes_CScriptModuleDolly.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CScriptThing.h"

void CGameScriptInterface::CameraCircleAroundPos(const C3DVector& pos, const C3DVector& offset, float timeFor360Turn) const
{
    CGameCameraManager* manager;
    World->GetGameCamera()->GetCameraManager(&manager);
    manager->SetScriptedCameraMode(CCountedPointer<NCameraModes::CScriptModuleBase>(
        new NCameraModes::CScriptModuleDolly(pos, offset, timeFor360Turn)));
}
