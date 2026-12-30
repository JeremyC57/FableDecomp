// Behaviour test of 0x00C25C20, run on the object of the row: the timers are shut down, the thread object at +0x14 destroyed and freed, the pointer cleared; without one nothing is freed
#define ROW "00c25c20"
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
class PKCThreadManager { public: ~PKCThreadManager(); }; struct PKCTimerManager { void InitiateShutdown(); }; class CTimerHost { public: ~CTimerHost(); long word[6]; }; struct Holder { CTimerHost part; ~Holder() { } };
static const void* g_a[3]; PKCThreadManager::~PKCThreadManager() { g_a[0] = this; Step("t"); } void PKCTimerManager::InitiateShutdown() { g_a[1] = this; Step("i"); } void __cdecl operator delete(void* p) { g_a[2] = p; Step("d"); }
int main()
{
    long raw[7] = { 1, 2, 3, 4, 5, 0, 7 }, thread[3]; raw[5] = (long)thread; ((Holder*)raw)->~Holder(); ORDER("itd"); CHECK(g_a[0] == thread && g_a[1] == raw && g_a[2] == thread && raw[5] == 0 && raw[4] == 5 && raw[6] == 7); ((Holder*)raw)->~Holder(); ORDER("i"); CHECK(raw[5] == 0);
    if (g_bad) { printf("00c25c20_TEST FAIL\n"); return 1; }
    printf("00c25c20_TEST PASS\n");
    return 0;
}
