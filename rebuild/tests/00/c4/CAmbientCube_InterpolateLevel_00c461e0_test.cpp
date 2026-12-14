#include <stdio.h>
#include <math.h>
#include <string.h>
#define FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29
#define FABLE_RETAIL_RAMPED_PARAM_SET_TARGET_PASS29
#include "engine/CAmbientCube.h"

#ifdef FABLE_TEST_WITH_RAMP_OWNERS
float g_fMatrixInverseEpsilon = 1.0e-10f;
#else
// Record the ramp request. The ramp solver and the cube constructor have their own tests.
static CRampedParam* receiver;
static unsigned calls;
static float requested, arrivalRate, duration;
inline void CRampedParam::SetTarget(float target, float rate, float time) {
    ++calls;
    receiver = this;
    requested = target;
    arrivalRate = rate;
    duration = time;
}
#endif
union CubeImage { unsigned long align; unsigned char bytes[sizeof(CAmbientCube)]; };
static unsigned long cases, checks, failures;
static void check(bool ok, int line) {
    ++checks;
    if (!ok) {
        if (failures < 5) printf("case %lu line %d\n", cases, line);
        ++failures;
    }
}
#define CHECK(expression) check((expression), __LINE__)
static bool near(float value, double expected) {
    return fabs(value - expected) < 1.0e-4 * (1.0 + fabs(expected));
}
static double weightedCorners(const CAmbientCube& cube, const C3DVector& factors) {
    double sum = 0.0;
    for (int i = 0; i < 8; ++i) {
        double x = (i & 4) ? factors.X : 1.0 - factors.X;
        double y = (i & 2) ? factors.Y : 1.0 - factors.Y;
        double z = (i & 1) ? factors.Z : 1.0 - factors.Z;
        sum += cube.m_apexes[i].m_minDistance * x * y * z;
    }
    return sum;
}
int main() {
    const float axis[] = {-0.75f, 0, 0.125f, 0.5f, 0.875f, 1, 1.5f};
    const float durations[] = {-0.5f, 0, 0.00099f, 0.25f, 2};
    const float mixed[] = {5, -9, 1.25f, 7.5f, -11.75f, 3.125f, 4.5f, -2};
    CubeImage image;
    memset(&image, 0, sizeof image);
    CAmbientCube& cube = *reinterpret_cast<CAmbientCube*>(image.bytes);
#ifndef FABLE_TEST_WITH_RAMP_OWNERS
    cube.m_level.SetTarget(2.75f, 0.5f, 1.0f);
    CHECK(calls == 1 && requested == 2.75f && arrivalRate == 0.5f && duration == 1.0f);
#endif
    for (int shape = 0; shape < 10; ++shape) {
        for (int i = 0; i < 8; ++i)
            cube.m_apexes[i].m_minDistance = shape < 8 ? float(i == shape) : shape == 8 ? 3.25f : mixed[i];
        unsigned char saved[sizeof(cube.m_apexes)];
        memcpy(saved, cube.m_apexes, sizeof(saved));
        for (int x = 0; x < 7; ++x) for (int y = 0; y < 7; ++y) for (int z = 0; z < 7; ++z) {
            C3DVector factor(axis[x], axis[y], axis[z]);
            double expected = weightedCorners(cube, factor);
            for (int d = 0; d < 5; ++d) {
                float time = durations[d];
#ifdef FABLE_TEST_WITH_RAMP_OWNERS
                cube.m_level.SetImmediate(2.75f);
                cube.InterpolateLevel(factor,time);
                CHECK(near(cube.m_level.m_target,expected));
                CHECK(cube.m_level.m_targetRate==0);
                CHECK(cube.m_level.m_duration==(time<0.001f?0.0f:time));
                CHECK(cube.m_level.m_time==0);
                CHECK(near(cube.m_level.m_value,time<0.001f?expected:2.75));
#else
                calls = 0;
                receiver = 0;
                cube.InterpolateLevel(factor, time);
                CHECK(calls == 1 && receiver == &cube.m_level);
                CHECK(near(requested, expected));
                CHECK(arrivalRate == 0);
                CHECK(duration == time);
#endif
                CHECK(memcmp(saved, cube.m_apexes, sizeof(saved)) == 0);
                CHECK(factor.X == axis[x] && factor.Y == axis[y] && factor.Z == axis[z]);
                ++cases;
            }
        }
    }
    printf("%lu cube interpolation paths, %lu checks, %lu failures\n", cases, checks, failures);
    if (!failures) puts("00c461e0_TEST PASS");
    return failures != 0;
}
