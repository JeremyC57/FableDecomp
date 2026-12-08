// CInterpolatedFloat::SetTarget(float target, float time) -- aim a smoothed scalar at a new target over `time`: forwards (target, 0.0f, time) to the full three-argument SetTarget (target, arrival rate, time)
// Leaf: ?SetTarget@CInterpolatedFloat@@QAEXMM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3A950, 20 bytes (+ int3 padding), __fastcall `ret 8`.
// Library: libpk audio (no PDB/RTTI); descriptive names. `this` is the 0x34-byte ramped value of the landed
//   0x00C3A970 CInterpolatedFloat constructor (which calls this with (target, time)) and of 0x00C0B510 SetImmediate.
//   Callers: 0x00C2D244, 0x00C2D6C7, 0x00C38CE0, 0x00C38CF1, 0x00C3A98A. The manifest's "ConstructString" is propagated.
// Callee: SetTarget(float target, float rate, float time) 0x00C0B570 (`ret 0Ch`; a non-positive time falls back to
//   SetImmediate).
// Shape: `this` stays in ecx (no adjustment); 0.0f is pushed as the integer immediate 0, the floats as dwords.
// NFB5 (2026-12-08): the 0x00C0B570 callee is the shared libpk/CFader.h CRampedParam::SetTarget(float target, float rate, float time)
//   (FABLE_RETAIL_RAMPED_PARAM_SET_TARGET_PASS29; descriptive `?SetTarget@CRampedParam@@QAEXMMM@Z`, the spelling of the landed 0x00C0B880 /
//   0x00C25FF0 and of account B's 0x00C0B570 draft; libpk has no PDB). Was its own three-argument member (`?SetTarget@CInterpolatedFloat_00c3a950@@QAEXMMM@Z`).
// NFB7 (2026-12-08, run libpk): one address, one name -- the class is the landed 0x00C3A970 constructor's CInterpolatedFloat (descriptive line
//   ??0CInterpolatedFloat@@QAE@MM@Z; it calls this as ?SetTarget@CInterpolatedFloat@@QAEXMM@Z, the spelling its binding already used and the
//   2026-10-24 hand438 notes give), so the address-suffixed CInterpolatedFloat_00c3a950 and 0x00C38CD0's ?Set@CRange@@QAEXJJ@Z go. Not merged into
//   ?SetTarget@CRampedParam@@QAEXMM@Z: 0x00C0B880 holds that name with the same bytes (two copies in retail, so two names).
#define FABLE_RETAIL_RAMPED_PARAM_SET_TARGET_PASS29
#include "libpk/CFader.h"

struct CInterpolatedFloat : CRampedParam {   // the 0x34-byte ramped value (libpk/CFader.h layout), no members of its own
    void SetTarget(float target, float time);
};

void CInterpolatedFloat::SetTarget(float target, float time)
{
    CRampedParam::SetTarget(target, 0.0f, time);
}