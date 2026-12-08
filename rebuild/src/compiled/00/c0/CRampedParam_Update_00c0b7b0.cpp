// CRampedParam::Update(float timeStep) -- advance a ramped audio parameter by one step: while the ramp runs, evaluate the value
//   and its rate from the ramp's Taylor coefficients at the new time (h = t^2/2, c = t^3/6, q = t^4/24); once the time reaches the
//   duration, land on the target (the step that ends a running ramp) or re-anchor the target on the value, and clamp the time.
// Leaf: ?Update@CRampedParam@@QAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C0B7B0, 167 bytes, thiscall `ret 4`. Constants 0.5 @ 0x0122F59C, 1/3 @ 0x0125A4DC,
//   1/6 @ 0x0125D640.
// Name: descriptive (libpk has no PDB/RTTI; the manifest's AnimationCurve_UpdateWithDelta is propagated). The spelling is the one
//   libpk/CFader.h declares and the landed callers bind: CFader::Update 0x00C25F40, CAmbientCube::UpdateLevel 0x00C45980.
// Shape: the shared `m_time = m_duration` tail (common to both finishing paths) and the value-then-rate stores give retail's
//   register use there; the value is summed statement by statement (no reassociation), the c and h terms in one statement.
#define FABLE_RETAIL_CCODAFRAMESTREAMER_PASS23
#define FABLE_RETAIL_CRAMPEDPARAM_APPLYGAINTOFRAME
#include "libpk/CCodaFrameStreamer.h"
#include "libpk/CFader.h"

void CRampedParam::Update(float timeStep)
{
    bool wasRunning = false;
    if (m_time < m_duration)
        wasRunning = true;
    m_time += timeStep;
    if (m_time >= m_duration) {
        if (wasRunning) {
            m_value = m_target;
            m_rate = m_targetRate;
            m_10 = 0.0f;
        } else {
            m_target = m_value;
        }
        m_time = m_duration;
        return;
    }
    float h = m_time * m_time * 0.5f;
    float c = m_time * h * (1.0f / 3.0f);
    float q = h * h * (1.0f / 6.0f);
    float rate = m_coef[3] * h;
    rate += m_coef[2] * m_time;
    rate += m_coef[4] * c;
    rate += m_coef[1];
    m_rate = rate;
    float value = m_coef[4] * q;
    value += m_coef[1] * m_time;
    value += m_coef[3] * c + m_coef[2] * h;
    value += m_coef[0];
    m_value = value;
}