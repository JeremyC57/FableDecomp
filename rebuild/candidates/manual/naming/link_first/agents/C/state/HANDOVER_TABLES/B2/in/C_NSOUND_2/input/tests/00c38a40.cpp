// Behaviour test of 0x00C38A40, run on the object of the row: one message from each box; without the received or the valid flag nothing else happens, else length, position and loop count are kept and the format is handed out
#define ROW "00c38a40"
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
struct SStreamFormat { unsigned long channels; long rate; }; struct CInstanceStartMailbox { void* Receive(void* m); }; struct CInstanceFormatMailbox { void* Receive(void* m); }; class CInstance { public: bool Query(bool* received, SStreamFormat* format); };
static long g_i[0x180 / 4]; static bool g_a, g_b; void* CInstanceStartMailbox::Receive(void* m) { CHECK((char*)this == (char*)g_i + 0xac); long* w = (long*)m; w[0] = 0x55555500 | (g_a ? 1 : 0); w[1] = 2; w[2] = 44100; w[3] = 900; Step("s"); return m; }
void* CInstanceFormatMailbox::Receive(void* m) { CHECK((char*)this == (char*)g_i + 0x40); long* w = (long*)m; w[0] = 0x55555500 | (g_b ? 1 : 0); w[1] = 30; w[2] = 7; Step("f"); return m; }
int main()
{
    for (int k = 0; k < 4; ++k) { g_a = (k & 1) != 0; g_b = (k & 2) != 0; memset(g_i, 0x11, sizeof g_i); bool got = !g_a; SStreamFormat f = { 0, 0 }; bool r = ((CInstance*)g_i)->Query(&got, &f); ORDER("sf"); CHECK(r == (k == 3) && got == g_a);
        CHECK(g_i[0x170 / 4] == (r ? 900 : 0x11111111) && g_i[0x174 / 4] == (r ? 30 : 0x11111111) && g_i[0x178 / 4] == (r ? 7 : 0x11111111)); CHECK(f.channels == (r ? 2u : 0u) && f.rate == (r ? 44100 : 0)); CHECK(g_i[0x16c / 4] == 0x11111111 && g_i[0x17c / 4] == 0x11111111); }
    bool got = false; g_i[0x170 / 4] = 0; CHECK(((CInstance*)g_i)->Query(&got, 0)); CHECK(got && g_i[0x170 / 4] == 900);
    if (g_bad) { printf("00c38a40_TEST FAIL\n"); return 1; }
    printf("00c38a40_TEST PASS\n");
    return 0;
}
