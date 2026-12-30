// Behaviour test of 0x00C38AC0, run on the object of the row: the message of the frame box: its frame comes back, position and loop count are kept
#define ROW "00c38ac0"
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
class CCodaFrame; struct CInstanceFrameMailbox { void* Receive(void* m); }; class CInstance { public: CCodaFrame* Current(); };
static long g_i[0x180 / 4]; void* CInstanceFrameMailbox::Receive(void* m) { CHECK((char*)this == (char*)g_i + 0x74); long* w = (long*)m; w[0] = 0x1234; w[1] = 30; w[2] = 7; Step("r"); return 0; }
int main()
{
    CHECK(((CInstance*)g_i)->Current() == (CCodaFrame*)0x1234); ORDER("r"); for (int i = 0; i < 0x180 / 4; ++i) CHECK(g_i[i] == (i == 0x174 / 4 ? 30 : i == 0x178 / 4 ? 7 : 0));
    if (g_bad) { printf("00c38ac0_TEST FAIL\n"); return 1; }
    printf("00c38ac0_TEST PASS\n");
    return 0;
}
