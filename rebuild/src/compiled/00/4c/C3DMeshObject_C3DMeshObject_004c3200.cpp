// C3DMeshObject::~C3DMeshObject() -- release the counted Mesh (C3DMeshStats) pointer, then the CBaseClass base destructor
// Leaf: ??1C3DMeshObject@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004C3200, 66 bytes, thiscall, tail `jmp ~CBaseClass`.
// Identity (proven): stores vtable 0x01239860 first -- RTTI .?AVC3DMeshObject@@ (rtti-vtables.tsv; slot 0 `??_G` 0x004C3250
//   expands the same body inline); the 7 callers destroy C3DMeshObject locals (CTCGraphicAppearance::GetRenderMeshObject
//   0x004BC670 landed binding ??1C3DMeshObject@@UAE@XZ, GetHelperPoint 0x004C0560, GetDummyObject 0x004C08C0, CThingFilter
//   0x006A7C60, CTCWeaponTrail::CalculateInterpolatedWeaponHelpers 0x0076E2F0). Ego_r.pdb and FableWin.pdb both spell
//   ??1C3DMeshObject@@UAE@XZ. Ego_r members: MeshInfo +4, Mesh CCountedPointer<const C3DMeshStats> +8, PositionMatrix +0x10,
//   InversePositionMatrixSetup +0x40, InversePositionMatrix +0x44, Scale +0x74 (0x78 bytes). The catalog label
//   "~C3DClothPrimitive" is propagated from the masked twin 0x00AC3B80.
// Callees: operator delete 0x00BFE9BC, the info block's DeleteFunc through +4, CBaseClass::~CBaseClass 0x0099A2E0.
// Shape: empty user destructor; the Mesh member's inline CCountedPointer dtor (engine/CCountedPointer.h). The matrices are
//   trivially destructible.
// Option S thin row (owner ruling 2026-11-24): Ego_r.pdb has this function in tc_graphic_appearance.obj beside the constructor 0x004C31E0 and the deleting destructor 0x004C3250.
//   The landed unit 0x004BC800 of that file (CTCGraphicAppearance::GetPositionMatrix) emits all three as pick-any COMDATs whose bytes and relocations equal
//   retail's; it is included below with no code of its own, and compiled with that unit's catalog flags.
#include "../src/compiled/00/4b/NGraphicAppearanceCTCGraphicAppearance_GetPositionMatrix_004bc800.cpp"
