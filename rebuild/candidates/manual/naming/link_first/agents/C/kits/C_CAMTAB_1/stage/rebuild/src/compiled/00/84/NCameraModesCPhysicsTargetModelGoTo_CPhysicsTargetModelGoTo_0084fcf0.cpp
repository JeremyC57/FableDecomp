// NCameraModes::CPhysicsTargetModelGoTo::CPhysicsTargetModelGoTo(CBase& owner, const CGameCameraManager& camera_manager) -- the sub-component base's two references, then the class's vptr
// Leaf: ??0CPhysicsTargetModelGoTo@NCameraModes@@QAE@AAVCBase@1@ABVCGameCameraManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0084FCF0, 25 bytes (+ int3 padding), thiscall, `ret 8`; no direct callers in retail (the CPhysicsLeaf
//   constructors inline it).
// Identity: it stores vftable 0x01275918 (RTTI .?AVCPhysicsTargetModelGoTo@NCameraModes@@, base CSubComponentBase) over Owner +4 /
//   CameraManager +8 (Ego_r CSubComponentBase layout); FableWin.pdb ??0CPhysicsTargetModelGoTo@NCameraModes@@QAE@AAVCBase@1@ABVCGameCameraManager@@@Z
//   (one PDB; the two reference arguments and `ret 8` agree).
// Shape: both constructors are inline in the class (header opt-ins FABLE_RETAIL_NCAMERAMODES_SUBCOMPONENT_INLINE and
//   FABLE_RETAIL_NCAMERAMODES_CPHYSICSLEAF_CONSTRUCTOR): FableWin.pdb has this one in cm_move_on_cylinder.obj, and the leaf constructors of two
//   source files expand it (0x00850580 in cm_camera_point_base.obj, 0x0085C950 in cm_move_on_cylinder.obj).
// TU: thin row of 0x00850580, whose leaf constructor makes the compiler write this copy. No code of its own.
#include "../src/compiled/00/85/NCameraModesCPhysicsLeafNCameraModesCPhysicsTargetModelGoToNCameraModesCPhysicsF_CPhysicsLeaf_00850580.cpp"
