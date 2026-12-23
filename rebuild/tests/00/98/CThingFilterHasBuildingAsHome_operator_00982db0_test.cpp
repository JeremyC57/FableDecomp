// Behaviour test for 0x00982DB0, on the row's own code: true exactly when GetCreatureType of the thing is the filter's type.
#include "../src/compiled/00/98/CThingFilterHasBuildingAsHome_operator_00982db0.cpp"
#include <cstdio>
static int g_type = 0, g_calls = 0;
static const void* g_askedOf = 0;
ECreatureType CThingCreatureBase::GetCreatureType() const { ++g_calls; g_askedOf = this; return (ECreatureType)g_type; }
int main()
{
    static long storage[4];
    const CThingCreatureBase& thing = *(const CThingCreatureBase*)storage;
    for (int wanted = 0; wanted < 4; ++wanted)
        for (int type = 0; type < 4; ++type) {
            const CThingFilter_IsCreatureType filter((ECreatureType)wanted);
            g_type = type; g_calls = 0; g_askedOf = 0;
            if ((filter.*ReferenceIsCreatureTypeCall())(thing) != (type == wanted) || g_calls != 1 || g_askedOf != storage) { std::printf("00982db0 FAIL %d %d\n", wanted, type); return 1; }
        }
    std::printf("00982db0_TEST PASS\n");
    return 0;
}
