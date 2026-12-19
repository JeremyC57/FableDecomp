// NCameraModes::CPhysicsTargetModelGoTo::CPhysicsTargetModelGoTo(CBase& owner, const CGameCameraManager& camera_manager) -- the sub-component base's two references, then the class's vptr
// Leaf: ??0CPhysicsTargetModelGoTo@NCameraModes@@QAE@AAVCBase@1@ABVCGameCameraManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0084FCF0, 25 bytes (+ int3 padding), thiscall, `ret 8`; no direct callers in retail (the CPhysicsLeaf
//   constructors inline it).
// Identity: it stores vftable 0x01275918 (RTTI .?AVCPhysicsTargetModelGoTo@NCameraModes@@, base CSubComponentBase) over Owner +4 /
//   CameraManager +8 (Ego_r CSubComponentBase layout); FableWin.pdb ??0CPhysicsTargetModelGoTo@NCameraModes@@QAE@AAVCBase@1@ABVCGameCameraManager@@@Z
//   (one PDB; the two reference arguments and `ret 8` agree).
// Shape: CSubComponentBase(CBase&, const CGameCameraManager&) is inline (its two stores sit in this body; header opt-in
//   FABLE_RETAIL_NCAMERAMODES_SUBCOMPONENT_INLINE, which also makes both destructors inline and empty, as the ??_G copies 0x0084FC20 /
//   0x008500B0 show). This translation unit stores the vptr, so VC7.1 emits the class's vftable and its ??_G 0x008500B0 here, an Option S
//   thin row of this file. Hand vftable check (4 + 4 slots, 0x01275918 / 0x012758F4): slots 0 / 1 / 0 / 2 are _purecall as in retail; GetType
//   0x0084FD10 and CSubComponentBase::Reset 0x0084FBF0 are landed under placeholder spellings (NAME_FIXES.tsv); the ??_G slots are this unit's.
#define FABLE_RETAIL_NCAMERAMODES_CPHYSICSLEAF_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_SUBCOMPONENT_INLINE
#include "engine/NCameraModes_CPhysicsLeaf.h"
NCameraModes::CPhysicsTargetModelGoTo::CPhysicsTargetModelGoTo(NCameraModes::CBase& owner, const CGameCameraManager& camera_manager)
    : CSubComponentBase(owner, camera_manager)
{
}
