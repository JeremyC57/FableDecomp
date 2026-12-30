// Behaviour test of 0x00C38870, run on the object of the row: the word at +0x178
#define ROW "00c38870"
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
class CInstance { public: long GetLoopCount() const; };
int main()
{
    long raw[0x60]; for (int i = 0; i < 0x60; ++i) raw[i] = 1000 + i; CHECK(((CInstance*)raw)->GetLoopCount() == 1000 + 0x178 / 4); raw[0x178 / 4] = -1; CHECK(((CInstance*)raw)->GetLoopCount() == -1);
    if (g_bad) { printf("00c38870_TEST FAIL\n"); return 1; }
    printf("AUTO_TINY_00c38870_TEST PASS\n");
    return 0;
}
