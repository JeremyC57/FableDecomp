// v8
#define FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29
#define FABLE_RETAIL_RAMPED_PARAM_SET_TARGET_PASS29
#include "engine/CAmbientCube.h"
inline float Lerp(const float& a, const float& b, float t) { return a + (b - a) * t; }
inline float Bilerp(const float& a00, const float& a10, const float& a01, const float& a11, float x, float y)
{
    return Lerp(Lerp(a00, a10, x), Lerp(a01, a11, x), y);
}
void CAmbientCube::InterpolateLevel(const C3DVector& factors, float time)
{
    m_level.SetTarget(Lerp(Bilerp(m_apexes[0].m_minDistance, m_apexes[4].m_minDistance, m_apexes[2].m_minDistance, m_apexes[6].m_minDistance, factors.X, factors.Y),
                           Bilerp(m_apexes[1].m_minDistance, m_apexes[5].m_minDistance, m_apexes[3].m_minDistance, m_apexes[7].m_minDistance, factors.X, factors.Y), factors.Z), 0, time);
}
