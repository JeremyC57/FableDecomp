// Behaviour test for 0x00B84290: CEngineSubPrimitiveRenderer::SetMaxSortDistance (B_SORTDIST_1) stores the distance and 2^30 / distance.
// The members are private in the header, so the test reads MaxSortDistance +0x10 and SortDistanceMultiplier +0x14 through a raw buffer.
#define FABLE_RETAIL_CENGINESUBPRIMITIVERENDERER_ADD
#define FABLE_RETAIL_CENGINESUBPRIMITIVERENDERER_CTOR
#include "engine/CEngineSubPrimitiveRenderer.h"
#include <cstdio>
#include <cstring>

int main()
{
    unsigned char raw[sizeof(CEngineSubPrimitiveRenderer)]; std::memset(raw, 0, sizeof(raw));
    reinterpret_cast<CEngineSubPrimitiveRenderer*>(raw)->SetMaxSortDistance(4.0f);
    float maxDistance, multiplier; std::memcpy(&maxDistance, raw + 0x10, 4); std::memcpy(&multiplier, raw + 0x14, 4);
    if (maxDistance == 4.0f && multiplier == 268435456.0f)
        printf("00b84290_TEST PASS\n");
    else
        printf("FAIL %f %f\n", maxDistance, multiplier);
    return 0;
}
