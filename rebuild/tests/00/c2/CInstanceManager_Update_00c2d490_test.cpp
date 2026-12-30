// Behaviour test of 0x00C2D490, run on the object of the row: every busy instance is updated with the three counts; one that becomes idle while a request waits starts it, becomes the current one and is updated again
#define ROW "00c2d490"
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
class CInstance { public: bool IsIdle() const; void Update(unsigned long, unsigned long, unsigned long); }; struct SThemeRequest; struct CInstanceManager { void Update(); void UseInstance(unsigned int index, const SThemeRequest* request); };
static long g_m[0x344 / 4]; static int g_busy[2]; static int g_used = -1; static int At(const void* p) { long d = (const char*)p - (const char*)g_m - 0x18; CHECK(d == 0 || d == 0x180); return d != 0; }
bool CInstance::IsIdle() const { return g_busy[At(this)] == 0; }
void CInstance::Update(unsigned long a, unsigned long b, unsigned long c) { int i = At(this); CHECK(a == 4 && b == 512 && c == 2); Step(i ? "B" : "A"); if (g_busy[i] < 9) --g_busy[i]; }
void CInstanceManager::UseInstance(unsigned int index, const SThemeRequest* request) { CHECK((void*)this == g_m && (const char*)request == (const char*)g_m + 0x320 && ((char*)g_m)[0x33c] == 1); g_used = index; g_busy[index] = 9; Step("u"); }
int main()
{
    CInstanceManager* m = (CInstanceManager*)g_m; char* wait = (char*)g_m + 0x33c; g_m[3] = 4; g_m[4] = 512; g_m[5] = 2; g_m[0x318 / 4] = 7;
    m->Update(); ORDER(""); g_busy[0] = 9; m->Update(); ORDER("A"); g_busy[1] = 9; m->Update(); ORDER("AB"); *wait = 1; m->Update(); ORDER("AB"); CHECK(g_used == -1 && *wait == 1 && g_m[0x318 / 4] == 7);
    g_busy[1] = 1; m->Update(); ORDER("ABuB"); CHECK(g_used == 1 && g_m[0x318 / 4] == 1 && !*wait); g_busy[0] = 1; m->Update(); ORDER("AB"); CHECK(g_busy[0] == 0 && g_m[0x318 / 4] == 1); g_busy[0] = 1; *wait = 1; m->Update(); ORDER("AuAB"); CHECK(g_used == 0 && g_m[0x318 / 4] == 0 && !*wait);
    if (g_bad) { printf("00c2d490_TEST FAIL\n"); return 1; }
    printf("00c2d490_TEST PASS\n");
    return 0;
}
