// C3DAnimationTransitionState::~C3DAnimationTransitionState() -- release the two counted pointers at +0xc and +8 (the count at the pointee's +4 decremented, virtual slot 1 at zero, the word cleared), then the inlined CIVCountedPointeeBase destructor stores its vtable (0x012354D0)
// Leaf: ??1C3DAnimationTransitionState@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00710900, length 59 bytes.
// Name: FableWin.pdb. The deleting destructor 0x007108E0 in slot 0 of the class table calls it.
// Home: pick-any, because the original compiler wrote it (owner, 2026-12-19): both PDBs' type records flag the destructor as compiler-generated; the bytes store no class table
//   of the class itself, only the base's; the implicit form matches; the name is the PDB's.
// Shape: `this` in esi, the two releases with `mov dword ptr [esi+N],0`, the base vtable last.
#define FABLE_RETAIL_C3DANIMATIONTRANSITIONSTATE
#include "engine/C3DAnimationTransitionState.h"

namespace {
// Fidelity: scaffolding, not retail: the destructor is the compiler's in retail (no class table of its own stored); an explicit call makes VC7.1 emit it. Never called.
#pragma auto_inline(off)
void DestroyOne(C3DAnimationTransitionState& state) { state.C3DAnimationTransitionState::~C3DAnimationTransitionState(); }
#pragma auto_inline()
}
