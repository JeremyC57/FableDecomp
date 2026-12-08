// v7
#define FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29
#define FABLE_RETAIL_RAMPED_PARAM_SET_TARGET_PASS29
#include "engine/CAmbientCube.h"
inline float Lerp(float a, float b, float t) { return a + (b - a) * t; }
void CAmbientCube::InterpolateLevel(const C3DVector& factors, float time)
{
    float a0 = m_apexes[0].m_minDistance;
    float a1 = m_apexes[1].m_minDistance;
    float a2 = m_apexes[2].m_minDistance;
    float a3 = m_apexes[3].m_minDistance;
    float a4 = m_apexes[4].m_minDistance;
    float a5 = m_apexes[5].m_minDistance;
    float a6 = m_apexes[6].m_minDistance;
    float a7 = m_apexes[7].m_minDistance;
    m_level.SetTarget(Lerp(Lerp(Lerp(a0, a4, factors.X), Lerp(a2, a6, factors.X), factors.Y),
                           Lerp(Lerp(a1, a5, factors.X), Lerp(a3, a7, factors.X), factors.Y), factors.Z), 0, time);
}
