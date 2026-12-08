// CRampedParam::SetTarget(float target, float rate, float time) -- start a smooth ramp of a libpk parameter: snap when the time is under 0.001; otherwise (wrapping an angle parameter's target into [-pi, pi) and moving the current value by 2pi to the near side) record target, arrival rate, start value / rate and duration, and solve the 3x3 system of the ramp's t^4/24, t^3/6, t^2/2 terms (InvertMatrix3x4) for the three polynomial coefficients
// Grade: DIFFER(435v435) -- 15 hunks, same length: the member / matrix integer stores each one x87 instruction early in the t2/t3/t4 block (same instruction multiset), and in the tail `mov eax,[esp+0Ch]` one slot early with the coef.Y store before the integer coef.Z store (retail: fxch, mov eax, fstp X, mov Z, fstp Y)
// Leaf: ?SetTarget@CRampedParam@@QAEXMMM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0B570, 435 bytes, thiscall, `ret 0Ch`, frame 0x6c.
// Identity: libpk (no PDB / RTTI); the repo binds ?SetTarget@CRampedParam@@QAEXMMM@Z to 0x00C0B570 (landed caller
//   CRampedParam::SetTarget(float, float) 0x00C0B880) and the shared opt-in FABLE_RETAIL_RAMPED_PARAM_SET_TARGET_PASS29 (libpk/CFader.h).
// Callees: CRampedParam::SetImmediate 0x00C0B510, WrapAngle 0x00C0B4C0 (__stdcall), InvertMatrix3x4 0x00C1D1C0 (__fastcall).
#define FABLE_RETAIL_RAMPED_PARAM_SET_TARGET_PASS29
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMPOINT_LTR
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#include "engine/C3DVector.h"
#include "engine/CMatrix3x4.h"
#include "libpk/CFader.h"

void CRampedParam::SetTarget(float target, float rate, float time)
{
    if (time < 0.001f) {
        SetImmediate(target);
        return;
    }
    if (m_bAngle) {
        target = WrapAngle(target);
        float diff = target - m_value;
        if (diff >= 3.14159265f)
            m_value += 6.28318531f;
        else if (diff < -3.14159265f)
            m_value -= 6.28318531f;
    }
    m_target = target;
    m_coef[0] = m_value;
    m_coef[1] = m_rate;
    m_targetRate = rate;
    m_time = 0.0f;
    m_duration = time;
    float t2 = time * time * 0.5f;
    float t3 = time * t2 * (1.0f / 3.0f);
    float t4 = t2 * t2 * (1.0f / 6.0f);
    CMatrix3x4 system;
    system.E11 = t4;
    system.E12 = t3;
    system.E13 = t2;
    system.E21 = t3;
    system.E22 = t2;
    system.E23 = time;
    system.E31 = t2;
    system.E32 = time;
    system.E33 = 1.0f;
    system.E43 = 0.0f;
    system.E42 = 0.0f;
    system.E41 = 0.0f;
    CMatrix3x4 inverse;
    InvertMatrix3x4(&inverse, system);
    C3DVector coef(m_target - m_coef[0] - m_coef[1] * m_duration, m_targetRate - m_coef[1], 0.0f);
    inverse.TransformPoint(coef);
    m_coef[4] = coef.X;
    m_coef[3] = coef.Y;
    m_coef[2] = coef.Z;
}
