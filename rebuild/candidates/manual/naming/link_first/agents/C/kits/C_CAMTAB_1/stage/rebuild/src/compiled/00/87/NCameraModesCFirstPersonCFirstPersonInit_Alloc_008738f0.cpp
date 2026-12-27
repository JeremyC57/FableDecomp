// NCameraModes::CFirstPerson::CFirstPersonInit::Alloc(CGameCameraManager&, const CDefPointer<const CCameraModeDef>&) const -- allocate and construct a first-person camera mode
// Retail: Fable.exe (TLC, VC7.1) @ 0x008738F0, 53 bytes, `ret 8`.
// Leaf: ?Alloc@CFirstPersonInit@CFirstPerson@NCameraModes@@UBEPAVCBase@3@AAVCGameCameraManager@@ABV?$CDefPointer@$$CBVCCameraModeDef@@@@@Z
// Name: vtable 0x0125C274 slot 0; FableWin.pdb ?Alloc@CFirstPersonInit@CFirstPerson@NCameraModes@@UBEPAVCBase@3@AAVCGameCameraManager@@ABV?$CDefPointer@$$CBVCCameraModeDef@@@@@Z.
// Callees: operator new @ 0x00BFEA1A (0xd4 bytes, the retail CFirstPerson size), NCameraModes::CBase::CBase(CGameCameraManager&,
//          const CDefPointer<const CCameraModeDef>&) @ 0x0084E420 (as the landed CSACCombat ctor 0x008733D0 declares it).
// Shape: `new` null-tests the block; CFirstPerson's constructor is inline and only stores its vtable 0x012776AC after the root ctor
//        (no members of its own are initialised); a null block returns 0.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_MODE_VIRTUAL_MODEL
#include "engine/NCameraModes_CFirstPerson.h"

NCameraModes::CBase* NCameraModes::CFirstPerson::CFirstPersonInit::Alloc(CGameCameraManager& cam_man, const CDefPointer<const CCameraModeDef>& cam_mode_def) const
{
    return new CFirstPerson(cam_man, cam_mode_def);
}
