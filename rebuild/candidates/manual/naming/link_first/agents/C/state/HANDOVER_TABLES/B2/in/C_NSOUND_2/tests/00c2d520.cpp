// Behaviour test of 0x00C2D520, run on the object of the row: the busy instance with the smallest wrapped volume, none when both are idle
#define ROW "00c2d520"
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
class CInstance { public: bool IsIdle() const; }; class CInstanceManager { public: CInstance* FindQuietestInstance(); };
static long g_m[0x340 / 4]; static bool g_idle[2]; bool CInstance::IsIdle() const { return g_idle[((char*)this - (char*)g_m - 0x18) / 0x180]; }
static void Volume(int i, float v, bool angle) { char* p = (char*)g_m + 0x18 + i * 0x180 + 0x138; *(float*)p = v; p[0x30] = angle; }
int main()
{
    CInstanceManager* m = (CInstanceManager*)g_m; char* a = (char*)g_m + 0x18; char* b = a + 0x180; Volume(0, 0.5f, false); Volume(1, 0.25f, false);
    CHECK((char*)m->FindQuietestInstance() == b); Volume(1, 0.5f, false); CHECK((char*)m->FindQuietestInstance() == a); Volume(1, 4.0f, false); CHECK((char*)m->FindQuietestInstance() == a); Volume(1, 4.0f, true); CHECK((char*)m->FindQuietestInstance() == b);
    Volume(1, -4.0f, true); CHECK((char*)m->FindQuietestInstance() == a); Volume(1, -4.0f, false); CHECK((char*)m->FindQuietestInstance() == b); Volume(0, 4.0f, true); Volume(1, 0.0f, false); CHECK((char*)m->FindQuietestInstance() == a); Volume(0, -4.0f, true); CHECK((char*)m->FindQuietestInstance() == b);
    g_idle[1] = true; CHECK((char*)m->FindQuietestInstance() == a); g_idle[0] = true; CHECK(!m->FindQuietestInstance()); g_idle[1] = false; CHECK((char*)m->FindQuietestInstance() == b);
    if (g_bad) { printf("00c2d520_TEST FAIL\n"); return 1; }
    printf("00c2d520_TEST PASS\n");
    return 0;
}
