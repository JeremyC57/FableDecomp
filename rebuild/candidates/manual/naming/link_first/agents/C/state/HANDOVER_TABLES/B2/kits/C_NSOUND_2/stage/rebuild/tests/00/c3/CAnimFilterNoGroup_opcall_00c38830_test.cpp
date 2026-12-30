// Behaviour test of 0x00C38830, run on the object of the row: true for the state 6 at +0xF8 alone
#define ROW "00c38830"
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
class CInstance { public: bool IsFinished() const; };
int main()
{
    long raw[0x40]; for (int i = 0; i < 0x40; ++i) raw[i] = 6; for (int s = -1; s < 9; ++s) { raw[0xf8 / 4] = s; CHECK(((CInstance*)raw)->IsFinished() == (s == 6)); }
    if (g_bad) { printf("00c38830_TEST FAIL\n"); return 1; }
    printf("00c38830_TEST PASS\n");
    return 0;
}
