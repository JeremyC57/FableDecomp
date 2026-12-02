// Exercise the native const-return member with distinct operands, an aliased target and extrapolation.
#include <stdio.h>
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_INTERPOLATE_DECLARATION
#include "engine/C3DVector.h"
int main() {
    unsigned cases = 0;
    for (int x = -5; x <= 5; ++x) {
        for (int y = -4; y <= 4; ++y) {
            C3DVector a((float)x, (float)y, (float)(x-y));
            C3DVector b((float)(y+2), (float)(x-3), (float)(x+y));
            for (int k = -3; k <= 10; ++k) {
                float t = k * .125f;
                C3DVector result = a.Interpolate(b,t);
                C3DVector alias = a.Interpolate(a,t);
                if (result.X != a.X+(b.X-a.X)*t ||
                    result.Y != a.Y+(b.Y-a.Y)*t ||
                    result.Z != a.Z+(b.Z-a.Z)*t ||
                    alias.X != a.X || alias.Y != a.Y || alias.Z != a.Z)
                    return 1;
                ++cases;
            }
        }
    }
    printf("004c22c0_TEST PASS (%u cases)\n", cases);
    return 0;
}

// The graphic-appearance object also emits RefreshPrimitivePos. A direct vector
// interpolation must never enter the scene-level path.
#include <stdlib.h>
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_PASS22_INTERPOLATE
#define FABLE_RETAIL_CRIGHTHANDEDSET_SET
#include "engine/CRightHandedSet.h"
class CEnginePrimitivePrepareInfo;
const CEnginePrimitivePrepareInfo* g_pCurrentPrimitivePrepareInfo = 0;
CRightHandedSet CRightHandedSet::Interpolate(const CRightHandedSet&,float) const {
    abort();
    return *this;
}
