// 00ba9cb0 CEnginePrimitiveManagerMeshBase::GetAppropriateMipmap
// Leaf: ?GetAppropriateMipmap@CEnginePrimitiveManagerMeshBase@@SIKABVC3DVector@@ABVCMatrix3x4@@ABVC3DPrimitive2@@MPBVC3DMeshMaterial@@PBVCGraphicDataBank@@@Z
// Retail-asm-helper: GFFloatToLongFloor
// Retail-asm: 0x00BA9DE2..0x00BA9DFC uses fistp dword for a rounded conversion and compares the next integral float.
// Inline-budget: retail expands CGraphicDataBank::PeekGraphic at the width lookup. The unit spells it FABLE_FORCEINLINE.
// Option S thin row: the function is defined in the unit of RenderMeshPrimitive 0x00BA5260, included below; no code of its own.
#include "../src/compiled/00/ba/CEnginePrimitiveManagerStaticMeshesBase_RenderMeshPrimitive_00ba5260.cpp"
