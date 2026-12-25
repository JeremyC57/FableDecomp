// NCameraModes::CSACCombat::CSACCombat(CGameCameraManager&, const CDefPointer<const CCameraModeDef>&, float stringLength, float cageRadius, float heightOffset, bool autoGoBehind, float autoGoBehindTime, float defaultFOV) -- the string-and-cage combat camera mode: root, string-and-cage targets, timers at -1, auto-go-behind settings and the default FOV
// Leaf: ??0CSACCombat@NCameraModes@@QAE@AAVCGameCameraManager@@ABV?$CDefPointer@$$CBVCCameraModeDef@@@@MMM_NMM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008733D0, 104 bytes; `ret 20h`. Vtable 0x012775B4 (NCameraModes::CSACCombat; the catalog label "CStringAndCage::CStringAndCage" is a byte-twin propagation).
// Callees: NCameraModes::CBase::CBase(CGameCameraManager&, const CDefPointer<const CCameraModeDef>&) @ 0x0084E420.
// Layout: Ego_r.pdb members, 0x24 bytes lower in retail (the landed CSimplePointBase 0x00873A10 shows the same shift):
//   CBase::DefaultFOV +0x04; CStringAndCageBase DesiredHeightOffset +0xa4, DesiredStringLength +0xa8, DesiredCageRadius +0xac,
//   Current* +0xb0..+0xb8, NextAutoGoBehindWF +0xbc, TimerForExpansion +0xc0, DriftToMaxStringLength +0xc4;
//   CSACCombat (PDB: same two members as CStringAndCage) AutoGoBehind +0xc8, AutoGoBehindTime +0xcc.
// Shape: CStringAndCageBase is a __declspec(novtable) intermediate base (only the derived vtable is stored);
//        DefaultFOV is a body assignment (stored after the vtable).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_MODE_VIRTUAL_MODEL
#include "engine/NCameraModes_CSACCombat.h"

NCameraModes::CSACCombat::CSACCombat(CGameCameraManager& cam_man, const CDefPointer<const CCameraModeDef>& cam_mode_def, float string_length,
    float cage_radius, float height_offset, bool auto_go_behind, float auto_go_behind_time, float default_fov)
    : CStringAndCageBase(cam_man, cam_mode_def, string_length, cage_radius, height_offset), AutoGoBehind(auto_go_behind),
      AutoGoBehindTime(auto_go_behind_time)
{
    DefaultFOV = default_fov;
}
