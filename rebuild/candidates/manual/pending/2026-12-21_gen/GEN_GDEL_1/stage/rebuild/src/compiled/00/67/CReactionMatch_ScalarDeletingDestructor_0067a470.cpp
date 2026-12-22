// CReactionMatch_SecondaryAxisCentredMRShifted::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of a class whose own destructor is implicit
// Leaf: ??_GCReactionMatch_SecondaryAxisCentredMRShifted@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0067A470, 31 bytes, thiscall `ret 4`, returns this.
// Identity: slot 0 of vftable 0x0125B700, RTTI .?AVCReactionMatch_SecondaryAxisCentredMRShifted@@, the only RTTI class table that points here; the spelling is in FableWin.pdb and Ego_r.pdb.
//   RTTI bases: .?AVCReactionMatch@@.
// Shape: only CReactionMatch has a destructor body (inline, empty), so the one vftable store left is the root's, 0x0125B6D0; then the flag test and operator delete 0x00BFE9BC.
// Naming (GEN5, 2026-12-22, kit GEN_GDEL_1): the self was ??_GCReactionMatch@@UAEPAXI@Z, the name of the root class whose vftable the body stores.
// Model: the shared header classes. The file-local helper makes VC7.1 emit the class's vftable and this row's leaf; never called.
#define FABLE_RETAIL_CREACTIONMATCH_RETAIL_VIRTUALS
#define FABLE_RETAIL_CREACTIONMATCH_SECONDARYAXISCENTREDMRSHIFTED_CLASS
#include "engine/CReactionMatch_SecondaryAxisCentredMRShifted.h"
namespace {
// Fidelity: scaffolding, not retail.
void EmitSecondaryAxisCentredMRShiftedDeletingDestructor(const CReactionMatch_SecondaryAxisCentredMRShifted* p)
{
    delete new CReactionMatch_SecondaryAxisCentredMRShifted(*p);
}
}
