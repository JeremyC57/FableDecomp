// CRampedParam::SetImmediate(float value) -- jump a ramped audio parameter straight to a value: wrap it into [-pi, pi) when the parameter is an angle, make it the current value, the target and the constant term, and zero the ramp (rates, time, duration, higher coefficients)
// Leaf: ?SetImmediate@CRampedParam@@QAEXM@Z
// P5C_RD_1 (PLAN5 ruling 2): 0x0128F608 / 0x0122DEDC / 0x01238E00 are the compiler literals __real@40c90fdb / __real@00000000 / __real@3b360b61.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0B510, 91 bytes (`ret 4`). Descriptive names (no PDB covers this library):
//   the manifest's "Matrix_SetIdentityRotation" is propagated. The 0x34-byte element is the slot of the landed
//   parameter block constructor 0x00C0B200 (sixteen at +4, named "G0".."G15"; its inline reset stores 1.0 in the same
//   three fields and zeros in the same order); SetTarget 0x00C0B570 calls this when the ramp time is not positive.
// Constants: pi @ 0x0128F604, 2*pi @ 0x0128F608, -pi @ 0x012B1EB8.
// Shape: the wrap is inlined in register form (`fcom`, no reload); the zero register edx (also the flag-compare
//   operand) feeds the nine zero stores, interleaved by the scheduler with the three `fst`.
#define FABLE_RETAIL_RAMPED_PARAM_SET_TARGET_PASS29
#include "libpk/CFader.h"

void CRampedParam::SetImmediate(float value)
{
    if (m_bAngle) {
        if (value >= 3.14159265f)
            value -= 6.28318531f;
        else if (value < -3.14159265f)
            value += 6.28318531f;
    }
    m_target = value;
    m_value = value;
    m_coef[0] = value;
    m_duration = 0.0f;
    m_time = 0.0f;
    m_coef[4] = 0.0f;
    m_coef[3] = 0.0f;
    m_10 = 0.0f;
    m_coef[2] = 0.0f;
    m_rate = 0.0f;
    m_coef[1] = 0.0f;
    m_targetRate = 0.0f;
}
