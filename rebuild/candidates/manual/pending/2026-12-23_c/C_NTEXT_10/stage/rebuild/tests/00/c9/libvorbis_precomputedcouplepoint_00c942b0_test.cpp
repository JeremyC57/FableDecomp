// Behaviour test for 0x00C942B0 precomputed_couple_point(premag, floorA, floorB, mag, ang) of psy.c, linked with the row object.
#include <cstdio>
extern const float hypot_lookup[32] = { 0.0f, 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f, 17.0f,
    18.0f, 19.0f, 20.0f, 21.0f, 22.0f, 23.0f, 24.0f, 25.0f, 26.0f, 27.0f, 28.0f, 29.0f, 30.0f, 31.0f };              // test tables
extern "C" extern const float FLOOR1_fromdB_INV_LOOKUP[256] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 2.0f, 0.0f, 0.0f, 0.5f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 4.0f };
extern "C" void __cdecl precomputed_couple_point_caller(float premag, int floorA, int floorB, float* mag, float* ang);

static float Mag(float premag, int a, int b) { float mag = -1.0f, ang = 7.0f; precomputed_couple_point_caller(premag, a, b, &mag, &ang); return ang == 0.0f ? mag : -2.0f; }

int main()
{
    bool ok = Mag(3.0f, 13, 10) == 3.0f * 29.0f * 0.5f       // the larger floor picks the inverse, 31 - 3 the hypotenuse
        && Mag(3.0f, 10, 13) == 3.0f * 29.0f * 0.5f && Mag(1.0f, 10, 10) == 32.0f * 2.0f
        && Mag(1.0f, 50, 10) == 4.0f && Mag(2.0f, 10, 50) == 8.0f;   // more than 31 apart: entry 0
    std::printf(ok ? "00c942b0_TEST PASS\n" : "00c942b0_TEST FAIL\n");
    return ok ? 0 : 1;
}
