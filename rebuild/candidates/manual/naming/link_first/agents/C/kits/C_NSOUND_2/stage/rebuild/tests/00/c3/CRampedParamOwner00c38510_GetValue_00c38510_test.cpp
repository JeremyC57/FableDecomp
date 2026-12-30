// Behaviour test of 0x00C38510, run on the object of the row: the wrapped value of the ramp at +0x0C
#define ROW "00c38510"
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
class CSoundAtmosChannel { public: float GetGain() const; };
int main()
{
    unsigned char raw[0x60]; memset(raw, 0, sizeof raw);
    CSoundAtmosChannel* c = (CSoundAtmosChannel*)raw; float* v = (float*)(raw + 0x0c); *(float*)(raw + 0x10) = 9.0f;
    *v = 4.0f; CHECK(c->GetGain() == 4.0f); raw[0x3c] = 1; CHECK(c->GetGain() == 4.0f - 6.28318531f); *v = -4.0f; CHECK(c->GetGain() == -4.0f + 6.28318531f); *v = 3.0f; CHECK(c->GetGain() == 3.0f); *v = 3.14159265f; CHECK(c->GetGain() < 0.0f);
    if (g_bad) { printf("00c38510_TEST FAIL\n"); return 1; }
    printf("00c38510_TEST PASS\n");
    return 0;
}
