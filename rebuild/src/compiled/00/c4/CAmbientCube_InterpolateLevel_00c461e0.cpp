// Flags: /O2 /Oy /W3
// Descriptive: the shared ambient cube declaration and the landed zone caller identify InterpolateLevel.
// Leaf: ?InterpolateLevel@CAmbientCube@@QAEXABVC3DVector@@M@Z
#define FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29
#define FABLE_RETAIL_RAMPED_PARAM_SET_TARGET_PASS29
#define FABLE_RETAIL_AMBIENT_INTERPOLATORS_PASS32
#include "engine/CAmbientCube.h"
#include "engine/CFloatQuad.h"

void CAmbientCube::InterpolateLevel(const C3DVector& factors, float time)
{
    const float bottom = CFloatQuad(m_apexes[2].m_minDistance, m_apexes[6].m_minDistance,
                                    m_apexes[0].m_minDistance, m_apexes[4].m_minDistance)
                               .Interpolate(factors.X, factors.Y);
    const float top = CFloatQuad(m_apexes[3].m_minDistance, m_apexes[7].m_minDistance,
                                 m_apexes[1].m_minDistance, m_apexes[5].m_minDistance)
                            .Interpolate(factors.X, factors.Y);
    m_level.SetTarget(CFloatPair(bottom, top).Interpolate(factors.Z), 0.0f, time);
}
