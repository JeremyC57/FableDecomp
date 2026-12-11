#ifndef FABLE_ENGINE_CFLOATQUAD_H
#define FABLE_ENGINE_CFLOATQUAD_H
#ifdef FABLE_RETAIL_AMBIENT_INTERPOLATORS_PASS32
#include "libpk/CFloatPair.h"
#endif
// Descriptive libpk value type: no original name found in supplied PDBs or labels.
// Layout: native00c462e0 reads four floats at0,4,8,12 and writes none.
// No callers or RTTI reference; only the accessed 16-byte value record is known.
class CFloatQuad {
public:
    float m_corner[4];
#ifdef FABLE_RETAIL_AMBIENT_INTERPOLATORS_PASS32
    // Native 00C462C0, directly after the two-float constructor and linear interpolator.
    CFloatQuad(float first, float second, float third, float fourth) {
        m_corner[0] = first;
        m_corner[1] = second;
        m_corner[2] = third;
        m_corner[3] = fourth;
    }
    // Native 00C462E0 uses the latter pair as the first endpoint.
    float Interpolate(float u, float v) const {
        CFloatPair top(m_corner[0], m_corner[1]);
        CFloatPair bottom(m_corner[2], m_corner[3]);
        return CFloatPair(bottom.Interpolate(u), top.Interpolate(u)).Interpolate(v);
    }
#else
    float Interpolate(float u,float v)const;
#endif
};
#endif
