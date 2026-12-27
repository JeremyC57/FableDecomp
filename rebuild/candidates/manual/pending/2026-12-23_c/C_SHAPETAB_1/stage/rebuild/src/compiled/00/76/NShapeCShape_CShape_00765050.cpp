// NShape::CClosedShapeBase::~CClosedShapeBase() -- empty: the base's inline destructor frees the selected-point and point vectors at +0x14 / +0x08
// Leaf: ??1CClosedShapeBase@NShape@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00765050, 43 bytes. It stands between the class's GetType 0x00765040 and its deleting destructor 0x00765080, among the
//   functions the compiler writes at their first use; so it was inline. Name: FableWin.pdb ??1CClosedShapeBase@NShape@@UAE@XZ (one PDB); Ego_r.pdb's class record has it, written.
// Callees: free @ 0x00BFEA14 twice.
// Shape: the store of the class table 0x0126A224 is dead and dropped; only the store of CShape's 0x0126A208 stays.
#include "engine/NShape_CClosedShapeBase.h"
inline NShape::CShape::~CShape()
{
}
inline NShape::CClosedShapeBase::~CClosedShapeBase()
{
}
namespace {
void DestroyClosedShapeBase(NShape::CClosedShapeBase* shape)   // Fidelity: scaffolding, not retail; unused: makes the compiler write the inline destructor out of line
{
    shape->NShape::CClosedShapeBase::~CClosedShapeBase();
}
}
