// Leaf: ?SetTarget@CRampedParam@@QAEXMMM@Z
#define FABLE_RETAIL_RAMPED_PARAM_SET_TARGET_PASS29
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMPOINT_LTR
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#include "engine/C3DVector.h"
#include "engine/CMatrix3x4.h"
#include "libpk/CFader.h"

// The registered pool symbol at 0125A4DC holds the one-third factor.
static const float kOctaveScale = 1.0f / 3.0f;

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
    const float t2 = (time * time) * 0.5f;
    const float t3 = (time * t2) * kOctaveScale;
    const float t4 = (t2 * t2) * (1.0f / 6.0f);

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
