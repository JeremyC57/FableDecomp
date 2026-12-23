// CRightHandedSet::Normalise() -- Up, then Forward, through C3DVector::AccurateNormalise
// Leaf: ?Normalise@CRightHandedSet@@QAEXXZ
// Name: FableWin.pdb 0x02E881D0 (one PDB; Ego_r.pdb expands it everywhere). Ego_d.pdb has it as an S_GPROC32 of 30 bytes.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A0BE10, 17 bytes: `call 0x00A14440 ; lea ecx,[esi+0Ch] ; jmp 0x00A14440`. No caller is left: CCamera::SetAngleXY
//   0x00A0C570 expands it (0x00A0C6CC); the copy stands at the head of the CCamera functions 0x00A0BE30..0x00A0C570.
// Body: engine/CRightHandedSet.h.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_NORMALISE
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
namespace {
// Fidelity: scaffolding, not retail: calls the member, so the compiler emits the inline body.
void NormaliseSet(CRightHandedSet* set) { set->Normalise(); }
void (*const s_emit)(CRightHandedSet*) = NormaliseSet;
}
