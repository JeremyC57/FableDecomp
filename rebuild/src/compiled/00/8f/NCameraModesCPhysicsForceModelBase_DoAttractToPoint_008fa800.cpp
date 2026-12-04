// Leaf: ?DoAttractToPoint@CPhysicsForceModelBase@NCameraModes@@UAE?AVC3DVector@@XZ
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CPHYSICSFORCEMODELBASE_ATTRACTORS
#include <math.h>
#ifdef _MSC_VER
#pragma intrinsic(sqrt, exp)
#endif
#include "engine/NCameraModes_CPhysicsForceModelBase.h"

namespace NCameraModes {

C3DVector CPhysicsForceModelBase::DoAttractToPoint()
{
    typedef std::pair<C3DVector, float> Pair;
    typedef std::list<Pair> List;

    C3DVector accel(0.0f, 0.0f, 0.0f);
    C3DVector current_pos = GetPosition();
    const List& incidental_attractors = GetIncidentalAttractors();
    List::const_iterator it = incidental_attractors.begin();
    for (; it != incidental_attractors.end(); ++it) {
        const Pair& this_pair = *it;
        C3DVector dir = this_pair.first - current_pos;
        float mag = dir.GetMagnitude();
        if (mag > DELTA_NOTIONAL_ZERO) {
            dir /= mag;
            const float gam = 0.005f;
            const float amp = static_cast<float>(static_cast<float>(sqrt(static_cast<double>(2.0f * gam))) * 5.0f / exp(-0.5));
            accel += dir * amp * mag * static_cast<float>(exp(static_cast<double>(mag * mag * -gam))) * this_pair.second;
        }
    }

    const List& attractors = GetAttractors();
    for (it = attractors.begin(); it != attractors.end(); ++it) {
        const Pair& this_pair = *it;
        C3DVector dir = this_pair.first - current_pos;
        accel += dir * this_pair.second;
    }
    return accel;
}

} // namespace NCameraModes