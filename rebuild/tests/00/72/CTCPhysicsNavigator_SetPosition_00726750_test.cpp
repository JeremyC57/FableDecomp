// Behaviour test for 0x00726750 CTCPhysicsNavigator::SetPosition: runs the row's own function: the base function, then PositionToNavigateTo.
#include <cstdio>
#include <cstring>
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
#include "engine/C3DVector.h"
static int g_calls = 0; static void* g_self = 0; static const void* g_pos = 0; static unsigned char g_body[0xb0];
class CTCPhysicsBase { public: virtual void SetPosition(const C3DVector& pos); };
void CTCPhysicsBase::SetPosition(const C3DVector& pos) { ++g_calls; g_self = this; g_pos = &pos; CHECK(g_body[0x89] == 0xff); }
class CTCPhysicsNavigator : public CTCPhysicsBase { public: virtual void SetPosition(const C3DVector& pos); };
int main()
{
    std::memset(g_body, 0xff, sizeof(g_body)); C3DVector pos; pos.X = 1.5f; pos.Y = -2.0f; pos.Z = 11.0f;
    ((CTCPhysicsNavigator*)g_body)->CTCPhysicsNavigator::SetPosition(pos);
    float value[3]; std::memcpy(value, g_body + 0x89, 12);
    CHECK(g_calls == 1 && g_self == g_body && g_pos == &pos && value[0] == 1.5f && value[1] == -2.0f && value[2] == 11.0f);
    int i; for (i = 0; i < 0xb0; ++i) if (i < 0x89 || i >= 0x95) CHECK(g_body[i] == 0xff);
    std::printf(g_failed ? "00726750_TEST FAIL\n" : "CTCPhysicsNavigator_00726750_TEST PASS\n");
    return g_failed;
}
