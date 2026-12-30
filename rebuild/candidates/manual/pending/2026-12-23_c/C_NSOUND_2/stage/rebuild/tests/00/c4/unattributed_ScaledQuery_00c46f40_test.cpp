// Behaviour test of 0x00C46F40, run on the object of the row: the gain of the channel at +4 times the scale of the owner at +0
#define ROW "00c46f40"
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
class CSoundAtmosChannel { public: float GetGain() const; }; class CAmbientSource { public: float GetVolume(); };
static const void* g_this; float CSoundAtmosChannel::GetGain() const { g_this = this; return 0.25f; }
int main()
{
    float owner[8]; for (int i = 0; i < 8; ++i) owner[i] = 10.0f + i; long channel[4]; void* source[2]; source[0] = owner; source[1] = channel;
    CHECK(((CAmbientSource*)source)->GetVolume() == 14.0f * 0.25f); CHECK(g_this == channel); owner[4] = -2.0f; CHECK(((CAmbientSource*)source)->GetVolume() == -0.5f);
    if (g_bad) { printf("00c46f40_TEST FAIL\n"); return 1; }
    printf("00c46f40_TEST PASS\n");
    return 0;
}
