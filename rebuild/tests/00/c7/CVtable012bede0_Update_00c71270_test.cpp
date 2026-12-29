// Behaviour test for 0x00C71270: CSalRenderHrtfSSE2::SetPosition(azimuth, elevation, blend, gain, macros, new, force) -- the filters and the front and rear shares of a direction
// Azimuths and elevations round the head, three blends, each value the same or another, forced or not.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self, void* edx, float azimuth, float elevation, float blend, float gain, const float* macros, bool other, bool force);
#pragma comment(linker, "/alternatename:@Function@36=?SetPosition@CSalRenderHrtfSSE2@@UAEXMMMMPBM_N1@Z")
extern "C" { char g_sal[0x1D8]; void* g_salPointer = g_sal; }
#pragma comment(linker, "/alternatename:?g_pSal@@3PAVCSalPlatform@@A=_g_salPointer")
static char g_self[0xC6C], g_filters[4]; static bool g_other; static float g_x, g_y, g_macros[2];
extern "C" void __cdecl GetPair(int config, float azimuth, float elevation, const char** left, const char** right) { CHECK(config == 7 && azimuth == g_x && elevation == g_y); *left = g_filters; *right = g_filters + 1; Log("pair"); }
extern "C" void __fastcall Update(void* self, void*, bool other) { CHECK(self == g_self && other == g_other); Log("update"); }
#pragma comment(linker, "/alternatename:_filter3dGetFilterPair=_GetPair")
#pragma comment(linker, "/alternatename:?UpdateFilters@CSalRenderHrtfSSE2@@AAEX_N@Z=@Update@12")
static double Share(double x, double y, double blend) { static float part = 1.0f / 90.0f; double k = part, a = 1 - fabs(y) * k, b = fabs(x) * k - 1; double f = (a * b + 1) * 0.5; if (f < 0.25) f = 0.25; else if (f > 0.75) f = 0.75; if (blend < 0.5) f = (f - 0.5) * blend * 2 + 0.5; return (0.75 - f) * 2; }
int main()
{
    static const float blends[3] = { 0.0f, 0.3f, 1.0f }; At<int>(g_sal, 0x1B8) = 7;
    for (int x = -180; x <= 180; x += 36) for (int y = -90; y <= 90; y += 30) for (int k = 0; k < 192; ++k) {
        bool sameFilter = (k & 1) != 0, sameGain = (k & 2) != 0, same0 = (k & 4) != 0, same1 = (k & 8) != 0, sameShare = (k & 16) != 0, force = (k & 32) != 0; float blend = blends[k >> 6]; g_other = (x + y & 4) != 0; g_x = (float)x; g_y = (float)y; double share = Share(x, y, blend); static float rounded; rounded = (float)share;
        memset(g_self, 0, sizeof g_self); g_macros[0] = 2; g_macros[1] = 3; At<char*>(g_self, 0xC64) = sameFilter ? g_filters : g_filters + 2; At<char*>(g_self, 0xC68) = g_filters + 3; At<float>(g_self, 0x20) = sameGain ? 1.0f : 9.0f; At<float>(g_self, 0xC54) = same0 ? 2.0f : 9.0f; At<float>(g_self, 0xC54 + 4) = same1 ? 3.0f : 9.0f; At<float>(g_self, 0xC5C) = 9.0f; At<float>(g_self, 0xC60) = 9.0f;
        if (sameShare) { Function(g_self, 0, g_x, g_y, blend, 1.0f, g_macros, g_other, true); g_log[0] = 0; At<char*>(g_self, 0xC64) = sameFilter ? g_filters : g_filters + 2; At<char*>(g_self, 0xC68) = g_filters + 3; At<float>(g_self, 0x20) = sameGain ? 1.0f : 9.0f; At<float>(g_self, 0xC54) = same0 ? 2.0f : 9.0f; At<float>(g_self, 0xC54 + 4) = same1 ? 3.0f : 9.0f; At<float>(g_self, 0xC60) = 9.0f; }
        bool newFilter = force || !sameFilter, newGain = force || !(sameGain && same0 && same1 && sameShare && rounded == share);      // the share is compared before it is rounded to a float, so one that a float cannot hold counts as another
        Function(g_self, 0, g_x, g_y, blend, 1.0f, g_macros, g_other, force); EXPECT(newFilter || newGain ? "pair update " : "pair ");
        CHECK(At<char*>(g_self, 0xC64) == g_filters && At<char*>(g_self, 0xC68) == g_filters + (newFilter ? 1 : 3) && At<float>(g_self, 0x20) == 1.0f && At<float>(g_self, 0xC54) == 2.0f && At<float>(g_self, 0xC54 + 4) == 3.0f);
        CHECK(fabs(At<float>(g_self, 0xC5C) - share) < 1e-5 && (newGain ? fabs(At<float>(g_self, 0xC60) - (1 - share)) < 1e-5 : At<float>(g_self, 0xC60) == 9.0f));
    }
    printf(g_fails ? "00c71270_TEST FAIL\n" : "00c71270_TEST PASS\n");
    return g_fails ? 1 : 0;
}
