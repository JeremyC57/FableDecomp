// Behaviour test for 0x00726780 CTCPhysicsNavigator::ApplyControlledImpulse: runs the row's own function: the impulse is added to AdditionalImpulse.
#include <cstdio>
#include <cstring>
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
#include "engine/C3DVector.h"
class CTCPhysicsNavigator { public: virtual void ApplyControlledImpulse(const C3DVector& impulse); };
static unsigned char g_body[0xb0];
int main()
{
    std::memset(g_body, 0xff, sizeof(g_body)); float value[3] = { 1.0f, 2.0f, 3.0f }; std::memcpy(g_body + 0x95, value, 12);
    C3DVector impulse; impulse.X = 0.5f; impulse.Y = -4.0f; impulse.Z = 8.0f;
    ((CTCPhysicsNavigator*)g_body)->CTCPhysicsNavigator::ApplyControlledImpulse(impulse);
    std::memcpy(value, g_body + 0x95, 12); CHECK(value[0] == 1.5f && value[1] == -2.0f && value[2] == 11.0f);
    CHECK(impulse.X == 0.5f && impulse.Y == -4.0f && impulse.Z == 8.0f);
    int i; for (i = 0; i < 0xb0; ++i) if (i < 0x95 || i >= 0x95 + 12) CHECK(g_body[i] == 0xff);
    std::printf(g_failed ? "00726780_TEST FAIL\n" : "00726780_TEST PASS\n");
    return g_failed;
}
