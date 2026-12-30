// Behaviour test of 0x00C0B4C0, run on the object of the row: an angle outside [-pi, pi) comes back turned once; both ends are tried on either side
#define ROW "00c0b4c0"
#include <stdio.h>
#include <string.h>
#include <stddef.h>
static int g_bad;
#define CHECK(c) do { if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
static char g_log[256]; static void Step(const char* s) { strcat(g_log, s); }
#define ORDER(s) do { CHECK(strcmp(g_log, s) == 0); if (strcmp(g_log, s)) printf("order %s\n", g_log); g_log[0] = 0; } while (0)
static long W(const void* p, unsigned offset) { return *(const long*)((const char*)p + offset); }
static float F(const void* p, unsigned offset) { return *(const float*)((const char*)p + offset); }
// a callee that throws before the function has set its first exception state: the exception has to come through and nothing may be destroyed
static int g_throw; static void Throw() { if (g_throw) { g_throw = 0; throw 1; } }
#define THROWS(call) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(""); } while (0)
float __stdcall WrapAngle(float angle);
static long Bits(float f) { return *(long*)&f; }
static float Next(float f, int d) { long b = Bits(f) + d; return *(float*)&b; }
int main()
{
    const float pi = 3.14159265f, two = 6.28318531f; CHECK(Bits(pi) == 0x40490fdb && Bits(two) == 0x40c90fdb);
    float in[] = { 0.0f, 1.5f, -1.5f, Next(pi, -1), -pi }; for (int i = 0; i < 5; ++i) CHECK(Bits(WrapAngle(in[i])) == Bits(in[i]));
    CHECK(Bits(WrapAngle(pi)) == Bits(pi - two)); CHECK(Bits(WrapAngle(4.0f)) == Bits(4.0f - two));
    CHECK(Bits(WrapAngle(Next(-pi, 1))) == Bits(Next(-pi, 1) + two)); CHECK(Bits(WrapAngle(-4.0f)) == Bits(-4.0f + two)); CHECK(WrapAngle(20.0f) > 13.0f);
    if (g_bad) { printf("00c0b4c0_TEST FAIL\n"); return 1; }
    printf("00c0b4c0_TEST PASS\n");
    return 0;
}
