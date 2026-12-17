// CIVCountedPointer::Reset(T*) -- adopt a raw pointer: release the current pointee (count down, self-delete at zero, empty), then store the new one with no AddRef
// Leaf: ?Reset@?$CIVCountedPointer@VC3DAnimationStateBase@@@@QAEXPAVC3DAnimationStateBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3C900, 45 bytes, no retail caller: the unreferenced out-of-line COMDAT copy of the
// inline CIVCountedPointer<C3DAnimationStateBase>::Reset(C3DAnimationStateBase*) that the lib_3d_animation_state TU emits (retail links without /OPT:REF).
// Name (one PDB, owner rule 2026-11-30): FableWin.pdb's .\Debug\lib_3d_animation_state.obj module stream lists ?Reset@?$CIVCountedPointer@VC3DAnimationStateBase@@@@QAEXPAVC3DAnimationStateBase@@@Z.
// Placement (best guess, rebuild/oracles/placement_guesses.tsv; coordinator ruling 2026-12-17 item 2): copy 1 of 2 in address
// order, T order taken from the module's listing order of this member. The copies are byte-identical with no relocations, so
// the bytes cannot place them.
// Was the shared stand-in ?Adopt@CIVCP@@QAEXPAUObj@@@Z (one name at many addresses).
// Emitted by explicit instantiation of the shared header's member (a select-any COMDAT, as retail's inline copy).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_C3DANIMATIONSTATE
#include "fable_string.h"
#include "engine/CIVCountedPointer.h"
#include "engine/C3DAnimationState.h"

template void CIVCountedPointer<C3DAnimationStateBase>::Reset(C3DAnimationStateBase*);
