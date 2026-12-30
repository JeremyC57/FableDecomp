// Behaviour test of 0x00C3A8F0, run on the object of the row: 1 only when the time has reached the duration and the value is 0
#define ROW "00c3a8f0"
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
struct CInterpolatedFloat { bool IsSettledAtZero() const; };
int main()
{
    unsigned char raw[0x60]; memset(raw, 0, sizeof raw);
    CInterpolatedFloat* p = (CInterpolatedFloat*)raw; float* v = (float*)raw; CHECK(p->IsSettledAtZero() == 1); *v = 0.5f; CHECK(p->IsSettledAtZero() == 0); *v = -0.5f; CHECK(p->IsSettledAtZero() == 0); *v = 0.0f; *(float*)(raw + 0x18) = 2.0f; CHECK(p->IsSettledAtZero() == 0); *(float*)(raw + 0x18) = 0.0f;
    *(float*)(raw + 0x14) = 1.0f; CHECK(p->IsSettledAtZero() == 0); *(float*)(raw + 0x18) = 1.0f; CHECK(p->IsSettledAtZero() == 1);
    *v = 6.28318531f; CHECK(p->IsSettledAtZero() == 0); raw[0x30] = 1; CHECK(p->IsSettledAtZero() == 1); *v = -6.28318531f; CHECK(p->IsSettledAtZero() == 1); raw[0x30] = 0; CHECK(p->IsSettledAtZero() == 0);
    if (g_bad) { printf("00c3a8f0_TEST FAIL\n"); return 1; }
    printf("00c3a8f0_TEST PASS\n");
    return 0;
}
