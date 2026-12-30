// Behaviour test of 0x00C0B510, run on the object of the row: value, target and first coefficient take the value, an angle is wrapped first, the ramp is cleared, nothing behind it is touched
#define ROW "00c0b510"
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
struct CRampedParam { void SetImmediate(float value); };
int main()
{
    for (int angle = 0; angle < 2; ++angle) for (int k = 0; k < 3; ++k) {
        static const float in[3] = { 2.0f, 4.0f, -4.0f }; float want = !angle || !k ? in[k] : in[k] + (k == 1 ? -6.28318531f : 6.28318531f);
        unsigned char raw[0x38]; memset(raw, 0x55, sizeof raw); raw[0x30] = (unsigned char)angle; ((CRampedParam*)raw)->SetImmediate(in[k]);
        for (unsigned o = 0; o < 0x30; o += 4) { float v = o == 0 || o == 4 || o == 0x1c ? want : 0.0f; if (F(raw, o) != v) { CHECK(!"a word of the ramp"); printf("+%x %f\n", o, F(raw, o)); } }
        CHECK(raw[0x30] == angle && raw[0x31] == 0x55 && W(raw, 0x34) == 0x55555555);
    }
    if (g_bad) { printf("00c0b510_TEST FAIL\n"); return 1; }
    printf("00c0b510_TEST PASS\n");
    return 0;
}
