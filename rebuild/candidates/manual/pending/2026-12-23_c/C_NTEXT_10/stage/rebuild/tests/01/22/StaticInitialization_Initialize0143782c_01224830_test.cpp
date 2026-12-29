// Behaviour test for 0x01224830 the initializer of the static CLOUD_MAX_XY_DIAMETER; the float is a static of the row, so the row is included, linked with the row object.
#include <cstdio>
#include "../src/compiled/01/22/StaticInitialization_Initialize0143782c_01224830.cpp"

int main()
{
    bool ok = CLOUD_MAX_XY_DIAMETER > 11583.08f && CLOUD_MAX_XY_DIAMETER < 11583.09f && CLOUD_LOW_ANGLE == 0.47123894f;
    std::printf(ok ? "01224830_TEST PASS\n" : "01224830_TEST FAIL\n");
    return ok ? 0 : 1;
}
