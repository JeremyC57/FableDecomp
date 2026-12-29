// Behaviour test for 0x00C71210: CSalRenderHrtfSSE2::SetGain(gain, macros, new) -- takes over gains that are another
// Each of the three values the same or another.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self, void* edx, float gain, const float* macros, bool other);
#pragma comment(linker, "/alternatename:@Function@20=?SetGain@CSalRenderHrtfSSE2@@UAEXMPBM_N@Z")
static char g_self[0xC6C]; static bool g_other; static float g_want[3];
extern "C" void __fastcall Update(void* self, void*, bool other) { CHECK(self == g_self && other == g_other && At<float>(self, 0x20) == g_want[0] && At<float>(self, 0xC54) == g_want[1] && At<float>(self, 0xC54 + 4) == g_want[2]); Log("update"); }
#pragma comment(linker, "/alternatename:?UpdateFilters@CSalRenderHrtfSSE2@@AAEX_N@Z=@Update@12")
int main()
{
    for (int k = 0; k < 16; ++k) {
        g_other = (k & 8) != 0; At<float>(g_self, 0x20) = 1; At<float>(g_self, 0xC54) = 2; At<float>(g_self, 0xC54 + 4) = 3; for (int i = 0; i < 3; ++i) g_want[i] = i + 1 + (k >> i & 1 ? 0.5f : 0);
        Function(g_self, 0, g_want[0], g_want + 1, g_other); EXPECT(k & 7 ? "update " : ""); CHECK(At<float>(g_self, 0x20) == g_want[0] && At<float>(g_self, 0xC54) == g_want[1] && At<float>(g_self, 0xC54 + 4) == g_want[2]);
    }
    printf(g_fails ? "00c71210_TEST FAIL\n" : "00c71210_TEST PASS\n");
    return g_fails ? 1 : 0;
}
