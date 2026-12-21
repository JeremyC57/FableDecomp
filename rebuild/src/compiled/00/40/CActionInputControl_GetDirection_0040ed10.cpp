// CActionInputControl::GetDirection() -- quantise the control direction of a movement action into 4 directions
// Leaf: ?GetDirection@CActionInputControl@@QBE?AW4EActionDirection@1@XZ
// Name fix (PB1, kit PB1_HDRHOME_1): self respelt from ?GetDirection@CActionInputControl@@QBEJXZ (long return) to the Ego_r.pdb /
//   FableWin.pdb spelling ?GetDirection@CActionInputControl@@QBE?AW4EActionDirection@1@XZ (nested enum) that the landed 0x00407CD0 binds;
//   the binder 0x00557CA0 moves onto the same header in this kit. Ego_r line records put the body in defs/controls_def.hpp (lines 48-63), a
//   header inline: the row emits engine/CActionInputControl.h's GETDIRECTION_BODY (noinline inline) as the pick-any COMDAT through the
//   address-of helper (rule-3 inline + address-of home); the copy in the landed 0x00407CD0 object is comdat_cmp IDENTICAL. The row-local
//   model (the 'no engine header exists' note above is stale) is gone.
// Naming wave 18: the shared const float 1e-4f at 0x0129BA3C is ?DELTA_NOTIONAL_ZERO@@3MB (raw Ego_r public + typed data record; was EPSILON).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0040ED10, length 144 bytes.
// Globals: the shared float epsilon @ 0x0129BA3C (1e-4f) and the 0.0f constant @ 0x0122DEDC.
//
// Shape: a direction counts only when its squared length exceeds epsilon squared -- the epsilon is a global
// float read twice (`fld [eps] ; fmul [eps]`, no folding), the components stay on the x87 stack for the
// squares -- and only for game actions 0x3C and 0x72. Then +X -> 4, -X -> 3, +Y -> 1, -Y -> 2 (each
// component re-read per test: `> 0` is `test ah,41h ; jne`, `< 0` is `test ah,5 ; jp`), else 0. No engine
// header exists; members carry the PDB names (GameAction +0x00 .. ControlDirection +0x14).
#define FABLE_RETAIL_CACTIONINPUTCONTROL_GETDIRECTION_BODY
#include "engine/CActionInputControl.h"

namespace {
// Fidelity: scaffolding, not retail: takes the address of the shared header's inline CActionInputControl::GetDirection so this object emits it out of
// line as a pick-any COMDAT (retail 0x0040ED10 is that out-of-line copy). Internal to this TU; never called.
enum CActionInputControl::EActionDirection (CActionInputControl::* ReferenceGetDirection())(void) const
{
    return &CActionInputControl::GetDirection;
}
}