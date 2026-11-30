// NShape::CShape::~CShape() -- this class's vtable, then the selected-point and point vectors at +0x14 / +0x08 freed (copy @ 00764F70 of three: the inline destructor is emitted in three translation units)
// Leaf: ??1CShape@NShape@@UAE@XZ
// Name (NF532, 2026-11-30; F529-7, NF529-2): FableWin.pdb ??1CShape@NShape@@UAE@XZ (public virtual destructor; RTTI slot 0 of NShape::CShape's vftable
//   0x0126A208 is its deleting destructor 0x00764FC0, ??_GCShape@NShape@@UAEPAXI@Z). The row-local CShape (a `virtual void v00()` placeholder and a
//   non-virtual inline ~CShape, self ??1CShape@NShape@@QAE@XZ) moves onto engine/NShape_CClosedShapeBase.h, which declares `virtual ~CShape();`
//   (shared-header rule); the members Owner +0x04, Points +0x08, SelectedPoints +0x14 are the header's. Body unchanged (empty).
// Inline (NF532): retail has three copies of this destructor (0x00761BD0, 0x00764F70, 0x00765050; Ego_r.pdb has no out-of-line ??1CShape): it is
//   inline in retail, a pick-any COMDAT per translation unit, as the HEAD row emitted it (COMDAT select 2). The header declares it without a
//   body, so the row defines it `inline` (an out-of-line strong definition read +1 duplicate in the definer link against the landed pick-any
//   copies in 0x00765080 / 0x00765370); a qualified (non-virtual) call in an internal helper makes VC7.1 emit it. FOLLOWUPS F532-9.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00764F70.
// Callees: free @ 0x00BFEA14 twice. Vtable 0x0126A208 = NShape::CShape (rtti-vtables.tsv). Shape: the vtable store, then the members destroyed in
// reverse order, each `test ; je ; push ; call ; add esp,4`; the second block pointer is loaded into esi. The chunk label
// "CEngineScreenEffectDisplacementRenderer::FinishWithDynamicTextures" is propagated.
#include "engine/NShape_CClosedShapeBase.h"

inline NShape::CShape::~CShape()
{
}

namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit the inline destructor (the row's leaf) out of line; internal to this TU, never called.
void EmitCShapeDestructor(NShape::CShape* shape)
{
    shape->NShape::CShape::~CShape();
}
}
