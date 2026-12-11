// C3DVector::GetMagnitude() const -- the Euclidean length sqrt(x*x + y*y + z*z) of the vector
// Leaf: ?GetMagnitude@C3DVector@@QBEMXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C25970, 33 bytes (`ret`, result on the FPU stack). The manifest's
//   "Math_Vector3Length" is close; the body is C3DVector::GetMagnitude (the Ego_r.pdb name of the `float () const`
//   length member) of the 0x00C25xxx vector helpers (callers
//   0x00C2035D, 0x00C45879, 0x00C625C8 take the length of an operator- result).
// Shape: all three components are loaded onto the FPU stack first (Z, Y, X: the right-to-left argument evaluation of
//   an inline three-float helper), squared and summed X, Y, Z from stack registers (`fld st(0) ; fmul st(1)` ...),
//   then fsqrt and the three argument copies popped (`fstp st(3) ; fstp st(0) ; fstp st(0)`).
// Coordinator fix (C32W, ruling R-LNK2005-HEADER, 2026-12-11): retail emitted this header inline once, where used (pick-any COMDAT).
//   The row defined it strongly out of line, so every includer that emits the same inline (Codex pass 32 rows) gave LNK2005
//   in the /FORCE link. The row now includes the shared header body and takes its address in an anonymous-namespace helper,
//   so it emits the one pick-any COMDAT like every includer (GOTCHAS nf86 / nf88; form of 0x008C7A70).
//   Was: a local C3DVector model with an out-of-line GetMagnitude over a local Magnitude(x, y, z) helper.
#define FABLE_RETAIL_C3DVECTOR
#include "engine/C3DVector.h"
namespace {
// Fidelity: scaffolding, not retail: takes the address of the shared C3DVector::GetMagnitude so this object emits it out of line as
// a pick-any COMDAT (retail 0x00C25970 is that out-of-line copy). Internal to this TU; never called.
float (C3DVector::* ReferenceGetMagnitude())() const
{
    return &C3DVector::GetMagnitude;
}
}
