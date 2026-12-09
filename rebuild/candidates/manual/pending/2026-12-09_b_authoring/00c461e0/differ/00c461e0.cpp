// 00c461e0 CAmbientCube::InterpolateLevel (libpk, descriptive name, Codex pass 29 header)
// Grade: DIFFER(162v163) with --flags /Op (needs a coordinator/owner ruling on /Op for the libpk TU); stock flags best DIFFER(112v163) v5
// Flags: /Op needed for the best grade (DIFFER 162v163); a TU flag for libpk is not stock and needs a coordinator / owner ruling
#define FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29
#define FABLE_RETAIL_RAMPED_PARAM_SET_TARGET_PASS29
#include "engine/CAmbientCube.h"
inline float Lerp(float a, float b, float t) { return a + (b - a) * t; }
void CAmbientCube::InterpolateLevel(const C3DVector& factors, float time)
{
    m_level.SetTarget(Lerp(Lerp(Lerp(m_apexes[0].m_minDistance, m_apexes[4].m_minDistance, factors.X), Lerp(m_apexes[2].m_minDistance, m_apexes[6].m_minDistance, factors.X), factors.Y),
                           Lerp(Lerp(m_apexes[1].m_minDistance, m_apexes[5].m_minDistance, factors.X), Lerp(m_apexes[3].m_minDistance, m_apexes[7].m_minDistance, factors.X), factors.Y), factors.Z), 0, time);
}
