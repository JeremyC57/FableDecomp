// Behaviour test of 0x00C6ADB0: links with the row's object, the callees are supplied here.
#include <stdio.h>
#include <string.h>
class C3DVector { public: float X, Y, Z; };
extern const C3DVector C3DVector_Zero; const C3DVector C3DVector_Zero = { 0.0f, 0.0f, 0.0f };
class CHLRvbParams { public: void SetDefaults(); unsigned long m_raw[26]; };
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { g_fail = 1; printf("check failed: line %d\n", __LINE__); } } while (0)
static float F(unsigned long v) { float f; memcpy(&f, &v, 4); return f; }
int main()
{
    CHLRvbParams p; memset(&p, 0xAB, sizeof(p));
    p.SetDefaults();
    CHECK(p.m_raw[0] == 0x1fffff && (long)p.m_raw[1] == -10000 && p.m_raw[2] == 0 && p.m_raw[3] == 0);
    static const float values[22] = { 1.0f, 1.0f, 0.5f, 200.0f, 5000.0f, 0.0498f, 0.011f, 1.259f, 0.04f, 1.0f, 1.0f, 0.075f, 0.0f, 0.04f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 7.5f };
    for (int i = 0; i < 22; ++i) CHECK(F(p.m_raw[4 + i]) == values[i]);
    if (g_fail) return 1;
    printf("00c6adb0_TEST PASS\n");
    return 0;
}
