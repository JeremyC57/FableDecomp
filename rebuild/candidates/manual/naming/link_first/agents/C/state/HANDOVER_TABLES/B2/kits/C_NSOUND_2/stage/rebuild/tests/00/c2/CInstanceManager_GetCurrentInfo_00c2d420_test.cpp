// Behaviour test of 0x00C2D420, run on the object of the row: the words of the current instance; without one, -1, 0, -1 and whether a request waits
#define ROW "00c2d420"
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
class CInstance { public: long GetLength() const; long GetPosition() const; long GetLoopCount() const; }; class CInstanceManager { public: int GetCurrentInfo(long* a, long* b, long* c); };
static long g_m[0x344 / 4]; static const void* g_this; long CInstance::GetLength() const { g_this = this; Step("p"); return 170; } long CInstance::GetPosition() const { CHECK(!g_this || g_this == this); g_this = this; Step("4"); return 174; } long CInstance::GetLoopCount() const { Step("8"); return 178; }
int main()
{
    for (int i = 0; i < 2; ++i) { long a = 0, b = 0, c = 0; g_this = 0; g_m[0x318 / 4] = i; CHECK(((CInstanceManager*)g_m)->GetCurrentInfo(&a, &b, &c) == 1); ORDER("4p8"); CHECK(a == 174 && b == 178 && c == 170 && (char*)g_this == (char*)g_m + 0x18 + i * 0x180); }
    long a = 5, b = 5, c = 5; ((char*)g_m)[0x33c] = 1; CHECK(((CInstanceManager*)g_m)->GetCurrentInfo(&a, &b, &c) == 1); ORDER(""); CHECK(a == -1 && b == 0 && c == -1);
    if (g_bad) { printf("00c2d420_TEST FAIL\n"); return 1; }
    printf("00c2d420_TEST PASS\n");
    return 0;
}
