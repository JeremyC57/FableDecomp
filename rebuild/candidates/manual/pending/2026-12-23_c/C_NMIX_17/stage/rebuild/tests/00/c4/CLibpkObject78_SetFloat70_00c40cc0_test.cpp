// Behaviour test for 0x00C40CC0: CCodaEnvironment::SetRolloff(value) -- keeps a new value and marks the sources for an update
// Nine pairs of old and new value; the same value changes nothing; the whole object is compared.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static int g_fill = 0x5A; static void FillStack() { char area[0x400]; memset(area, g_fill, sizeof area); }                  // what lies below the stack pointer is known at each call
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" { unsigned int g_commit; }
#pragma comment(linker, "/alternatename:?m_ffSourceCommit@CCodaEnvironment@@0IA=_g_commit")
static char g_self[0x80];
extern "C" void __fastcall Function(void* self, void* edx, float value);
#pragma comment(linker, "/alternatename:@Function@12=?SetRolloff@CCodaEnvironment@@QAEXM@Z")
int main()
{
    static const float values[3] = { 0.0f, 0.25f, 10.0f };
    for (int k = 0; k < 9; ++k) {
        char want[0x80]; memset(g_self, 0x5A, sizeof g_self); float old = values[k % 3], now = values[k / 3]; At<float>(g_self, 0x70) = old; At<unsigned int>(g_self, 0x78) = 0x10; memcpy(want, g_self, sizeof want); g_commit = 2; (FillStack(), Function)(g_self, 0, now);
        At<float>(want, 0x70) = now; if (old != now) At<unsigned int>(want, 0x78) |= 0; CHECK(!memcmp(g_self, want, sizeof want) && g_commit == (old != now ? 0x1000002u : 2u));
    }
    printf(g_fails ? "00c40cc0_TEST FAIL\n" : "00c40cc0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
