// v6
#define FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29
#define FABLE_RETAIL_RAMPED_PARAM_SET_TARGET_PASS29
#include "engine/CAmbientCube.h"
inline float Lerp(const float& a, const float& b, float t) { return a + (b - a) * t; }
void CAmbientCube::InterpolateLevel(const C3DVector& factors, float time)
{
    float bottom = Lerp(Lerp(m_apexes[0].m_minDistance, m_apexes[4].m_minDistance, factors.X), Lerp(m_apexes[2].m_minDistance, m_apexes[6].m_minDistance, factors.X), factors.Y);
    float top = Lerp(Lerp(m_apexes[1].m_minDistance, m_apexes[5].m_minDistance, factors.X), Lerp(m_apexes[3].m_minDistance, m_apexes[7].m_minDistance, factors.X), factors.Y);
    m_level.SetTarget(Lerp(bottom, top, factors.Z), 0, time);
}
