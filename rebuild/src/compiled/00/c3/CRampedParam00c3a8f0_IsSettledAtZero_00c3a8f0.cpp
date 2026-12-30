// CInterpolatedFloat::IsSettledAtZero() -- report whether a ramped audio parameter has finished its ramp (elapsed time equal to the duration) and rests at zero (its current value, wrapped into [-pi, pi) when it is an angle, equals 0.0f)
// Leaf: ?IsSettledAtZero@CInterpolatedFloat@@QBE_NXZ
// P5C_RD_1 (PLAN5 ruling 2): 0x0128F608 / 0x0122DEDC / 0x01238E00 are the compiler literals __real@40c90fdb / __real@00000000 / __real@3b360b61.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3A8F0, 90 bytes (+ int3 padding), __fastcall, plain `ret`, bool result: its only caller tests al (0x00C38FC8).
// Library: libpk audio (no PDB/RTTI); descriptive names. The 0x34-byte ramped parameter of the landed 0x00C0B510
//   SetImmediate / 0x00C0B7B0 Update (+0x00 value, +0x14 elapsed time, +0x18 duration, +0x30 angle flag).
//   The manifest's "AnimationCurve_CheckBoundaryTransition" is propagated.
// Constants: pi @ 0x0128F604, 2*pi @ 0x0128F608, -pi @ 0x012B1EB8, 0.0f @ 0x0122DEDC.
// Shape: `m_time == m_duration` loads the right operand first (`fld [+18h] ; fld [+14h] ; fucompp`); the inline GetValue
//   wraps in register form and joins; `GetValue() == 0.0f` loads the constant then `fxch`; both tests share the zero exit.

#define FABLE_RETAIL_CINTERPOLATEDFLOAT_RAMP
#include "libpk/CInstance.h"

bool CInterpolatedFloat::IsSettledAtZero() const
{
    return m_time == m_duration && GetValue() == 0.0f;
}
