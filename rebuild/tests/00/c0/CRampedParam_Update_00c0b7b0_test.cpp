// 00c0b7b0 test: CRampedParam::Update -- Taylor evaluation while the ramp runs; finish / re-anchor paths at the end.
#include <stdio.h>
#include <string.h>
#include <math.h>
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

static int near(float a, float b) { return fabs((double)a - (double)b) <= 1e-4 * (1.0 + fabs((double)b)); }
static void init(CRampedParam& p) {
    memset(&p, 0, sizeof(p));
    p.m_value = 5.0f; p.m_target = 9.0f; p.m_targetRate = 0.25f; p.m_rate = 3.0f; p.m_10 = 7.0f;
    p.m_coef[0] = 1.0f; p.m_coef[1] = 2.0f; p.m_coef[2] = -3.0f; p.m_coef[3] = 0.5f; p.m_coef[4] = 4.0f;
}
int main()
{
    int ok = 1;
    CRampedParam p;
    // running ramp, stays running: value/rate from the coefficients at the new time
    init(p); p.m_time = 0.5f; p.m_duration = 10.0f;
    p.Update(1.0f);
    {
        double t = 1.5, h = t * t / 2, c = t * t * t / 6, q = t * t * t * t / 24;
        double rate = 0.5 * h + -3.0 * t + 4.0 * c + 2.0;
        double value = 4.0 * q + 2.0 * t + 0.5 * c + -3.0 * h + 1.0;
        ok = ok && near(p.m_time, 1.5f) && near(p.m_rate, (float)rate) && near(p.m_value, (float)value);
        ok = ok && p.m_target == 9.0f && p.m_10 == 7.0f;
    }
    // running ramp reaches its end: land on the target
    init(p); p.m_time = 9.5f; p.m_duration = 10.0f;
    p.Update(1.0f);
    ok = ok && p.m_value == 9.0f && p.m_rate == 0.25f && p.m_10 == 0.0f && p.m_time == 10.0f && p.m_target == 9.0f;
    // ramp already finished: re-anchor the target on the value
    init(p); p.m_time = 10.0f; p.m_duration = 10.0f;
    p.Update(1.0f);
    ok = ok && p.m_target == 5.0f && p.m_value == 5.0f && p.m_rate == 3.0f && p.m_10 == 7.0f && p.m_time == 10.0f;
    if (!ok) { printf("00c0b7b0_TEST FAIL\n"); return 1; }
    printf("00c0b7b0_TEST PASS\n");
    return 0;
}