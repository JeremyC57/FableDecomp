// v2
#define FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29
#define FABLE_RETAIL_RAMPED_PARAM_SET_TARGET_PASS29
#include "engine/CAmbientCube.h"
void CAmbientCube::InterpolateLevel(const C3DVector& factors, float time)
{
    float x = factors.X;
    float l04 = m_apexes[0].m_minDistance + (m_apexes[4].m_minDistance - m_apexes[0].m_minDistance) * x;
    float l26 = m_apexes[2].m_minDistance + (m_apexes[6].m_minDistance - m_apexes[2].m_minDistance) * x;
    float l15 = m_apexes[1].m_minDistance + (m_apexes[5].m_minDistance - m_apexes[1].m_minDistance) * x;
    float l37 = m_apexes[3].m_minDistance + (m_apexes[7].m_minDistance - m_apexes[3].m_minDistance) * x;
    float l0 = l04 + (l26 - l04) * factors.Y;
    float l1 = l15 + (l37 - l15) * factors.Y;
    m_level.SetTarget(l0 + (l1 - l0) * factors.Z, 0, time);
}
