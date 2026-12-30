// Behaviour test of 0x00C25F00, run on the object of the row: the wrapped value of the ramp times the level
#define ROW "00c25f00"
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
struct CFader { float GetOutput() const; };
int main()
{
    unsigned char raw[0x60]; memset(raw, 0, sizeof raw);
    *(float*)(raw + 4) = 0.5f; CFader* f = (CFader*)raw;
    *(float*)(raw + 8) = 4.0f; CHECK(f->GetOutput() == 2.0f); raw[0x38] = 1; CHECK(f->GetOutput() == (4.0f - 6.28318531f) * 0.5f);
    *(float*)(raw + 8) = -4.0f; CHECK(f->GetOutput() == (-4.0f + 6.28318531f) * 0.5f); *(float*)(raw + 8) = 3.0f; CHECK(f->GetOutput() == 1.5f); *(float*)(raw + 4) = 2.0f; CHECK(f->GetOutput() == 6.0f);
    if (g_bad) { printf("00c25f00_TEST FAIL\n"); return 1; }
    printf("00c25f00_TEST PASS\n");
    return 0;
}
