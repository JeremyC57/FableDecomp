// NCameraModes::CScriptedControl::CScriptedControl(CGameCameraManager& manager, const CDefPointer<const CCameraModeDef>& def, CCountedPointer<CScriptModuleBase>& module) -- scripted camera mode: base camera mode, take a reference on the script module, mesh-height-on-init 1.0, an unlocked initial camera
// Leaf: ??0CScriptedControl
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0069DFE0, length 83 bytes, `ret 0Ch`. FableWin.pdb
// ??0CScriptedControl@NCameraModes@@QAE@AAVCGameCameraManager@@ABV?$CDefPointer@$$CBVCCameraModeDef@@@@AAV?$CCountedPointer@VCScriptModuleBase@NCameraModes@@@@@Z.
// Vtable 0x0125C58C = NCameraModes::CScriptedControl (rtti-vtables.tsv); callers 0x00699B4E, 0x00699FA1, 0x0069A2DD, 0x0069E407.
// The catalog's CActionParamCCountedPointer<NUISystem::CComponent> label is propagated.
// Callees: NCameraModes::CBase::CBase(CGameCameraManager&, const CDefPointer<const CCameraModeDef>&) @ 0x0084E420.
// Layout: Ego_r.pdb CScriptedControl PScriptModule +0xc8 / ObservedThingMeshHeightOnInit +0xd0 / InitCamera +0xd4 sit 0x24 lower in
// retail (+0xa4 / +0xac / +0xb0; the retail CBase is 0xa4 bytes); CCamera HeightLocked / ViewVecZLocked +0x24 / +0x25.
// Shape: the counted pointer's inline copy constructor (Data, Info, then `if (Info) ++Info->RefCount` against the shared
// zero register), the float initialiser, then the camera member's inline constructor clearing its two lock flags.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_MODE_VIRTUAL_MODEL
#define FABLE_RETAIL_CGAMEPLAYERINTERFACE_CTOR
#include "engine/NCameraModes_CScriptedControl.h"

NCameraModes::CScriptedControl::CScriptedControl(CGameCameraManager& cam_man, const CDefPointer<const CCameraModeDef>& cam_mode_def,
                                                 CCountedPointer<CScriptModuleBase>& pbase)
    : CBase(cam_man, cam_mode_def), PScriptModule(pbase), ObservedThingMeshHeightOnInit(1.0f)
{
}
