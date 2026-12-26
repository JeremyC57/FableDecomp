// C3DAnimationTransitionState::~C3DAnimationTransitionState() -- release EndState (+0x0C) and StartState (+0x08), then the CIVCountedPointeeBase part stores its class table 0x012354D0
// Leaf: ??1C3DAnimationTransitionState@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00710900, length 59 bytes. Its one caller is the deleting destructor 0x007108E0, slot 0 of the class table 0x01265144.
// Evidence: FableWin.pdb 0x01E96070 has the name; Ego_r.pdb and FableWin.pdb record the destructor as compiler-made.
// Shape: the implicit destructor, so no store of its own class table; the two releases with `mov dword ptr [esi+N],0`.
#define FABLE_RETAIL_C3DANIMATIONTRANSITIONSTATE
#include "engine/C3DAnimationTransitionState.h"

// Emission harness (not retail code, not graded): destroying the object by name makes VC7.1 emit the out-of-line implicit destructor.
void DestroyOne(C3DAnimationTransitionState* state)   // Fidelity: scaffolding, not retail; a use of the destructor, so that the compiler writes it
{
    state->C3DAnimationTransitionState::~C3DAnimationTransitionState();
}
