// CAmbientCube::GetLevel() const -- read the ambient cube's ramped level parameter (member at +0xE0, after the eight apexes): its current value, wrapped once into [-pi, pi) when the parameter is an angle
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C45940, 56 bytes (+ int3 padding), __fastcall, float result on the x87 stack.
// Library: libpk audio (no PDB/RTTI): descriptive names. The 0x34-byte ramped parameter is the landed CRampedParam
//   (0x00C0B510 SetImmediate: +0x00 current value, +0x30 angle flag) embedded at +0xE0, so the flag reads at +0x110;
//   byte twin of chunk 438's 0x00C38510 (the same parameter at +0x0C). Callers 0x00C44DE0 / 0x00C61DC9 / 0x00C61F86,
//   all with `this` = owner +0x4C: the CAmbientCube of UpdateDistances 0x00C45810 / SetCentre 0x00C458D0 (eight
//   0x1C-byte apexes = 0xE0 bytes, then this parameter). The manifest's "CTCWeapon_GetDamageValue" is propagated.
// Constants: pi @ 0x0128F604, 2*pi @ 0x0128F608, -pi @ 0x012B1EB8.
// Shape: the parameter's inline GetValue() with early returns in register form (`fcom`, no reload; each return its own
//   `ret`); `>= pi` is `test ah,1 ; jne`, `< -pi` is `test ah,5 ; jp`.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c45940 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetLevel@CAmbientCube@@QBEMXZ
// Flags: /O2 /Oy /W3
// Descriptive: ambient volume path. See PROOF.md.
#define FABLE_RETAIL_CRAMPEDPARAM_GETVALUE
#define FABLE_RETAIL_AMBIENT_EVENT_PASS32
#define FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29
#include "engine/CAmbientCube.h"

float CAmbientCube::GetLevel() const
{
    return m_level.GetValue();
}
