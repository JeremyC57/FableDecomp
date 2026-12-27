// NCameraModes::CProjectileWeapon::CProjectileWeapon(CGameCameraManager&, const CDefPointer<const CCameraModeDef>&, float, float) -- construct the projectile-weapon camera mode: no shot fired yet, not finished, no attractors, the zoom-in FOV limits
// Leaf: ??0CProjectileWeapon@NCameraModes@@QAE@AAVCGameCameraManager@@ABV?$CDefPointer@$$CBVCCameraModeDef@@@@MM@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00879620, length 88 bytes.
// Callees: NCameraModes::CBase::CBase(CGameCameraManager&, const CDefPointer<const CCameraModeDef>&) @ 0x0084E420
// (Ego_r.pdb ??0CBase@NCameraModes@@...; the manifest calls it CActionParam_Constructor). Vtable 0x01277804.
// Ego_r.pdb ??0CProjectileWeapon@NCameraModes@@QAE@AAVCGameCameraManager@@ABV?$CDefPointer@$$CBVCCameraModeDef@@@@MM@Z.
// Layout (Ego_r.pdb - 0x24 for the early members, - 0x28 after the PDB 16-byte Attractors vector):
// ShotFiredTimer +0xa4, Finished +0xa8, Attractors +0xf0, MaxZoomInFOV +0xfc, MinZoomInFOV +0x100.
// Shape: the Finished byte is scheduled before the vtable store, ShotFiredTimer = -1 and the vector's inline
// zeroing constructor after it; the float arguments move through edx/eax.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_MODE_VIRTUAL_MODEL
#include "engine/NCameraModes_CProjectileWeapon.h"

NCameraModes::CProjectileWeapon::CProjectileWeapon(CGameCameraManager& cam_man, const CDefPointer<const CCameraModeDef>& cam_mode_def,
                                                   float max_zoom_in_fov, float min_zoom_in_fov)
    : CBase(cam_man, cam_mode_def), ShotFiredTimer(-1), Finished(false), MaxZoomInFOV(max_zoom_in_fov), MinZoomInFOV(min_zoom_in_fov)
{
}
