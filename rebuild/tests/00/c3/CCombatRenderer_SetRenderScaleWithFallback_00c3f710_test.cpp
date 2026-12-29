// Behaviour test for 0x00C3F710: CSalPlatform::SetSWOutputConfig()
// No configuration object: stereo, with its result. Else the chain of fallbacks until one opens or none is left.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
extern "C" bool __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?SetSWOutputConfig@CSalPlatform@@AAE_NXZ")
static long g_sal[0x200 / 4], g_mixer[0x30 / 4];
static int g_opens;
extern "C" bool __fastcall Set(void* self, void*, int config) { CHECK(self == g_sal); Log(config == 4 ? "set4" : config == 8 ? "set8" : config == 0x40 ? "set40" : "set?"); return config == g_opens; }
extern "C" int __fastcall Fallback(void* self, void*, int config) { CHECK(self == g_sal); Log("next"); return config == 0x40 ? 8 : config == 8 ? 4 : 0; }
#pragma comment(linker, "/alternatename:?SetSWOutputConfig@CSalPlatform@@AAE_NW4COUTPUTCONFIG@@@Z=@Set@12")
#pragma comment(linker, "/alternatename:?GetFallbackOutputConfig@CSalPlatform@@AAE?AW4COUTPUTCONFIG@@W42@@Z=@Fallback@12")
static bool Run(int system, int opens) { static long config[2]; config[1] = system; g_sal[0x188 / 4] = system < 0 ? 0 : (long)config; g_opens = opens; return Function(g_sal); }
int main()
{
    CHECK(Run(-1, 4)); EXPECT("set4 "); CHECK(!Run(-1, 8)); EXPECT("set4 "); CHECK(!Run(0, 4)); EXPECT(""); CHECK(Run(0x40, 0x40)); EXPECT("set40 "); CHECK(Run(0x40, 8)); EXPECT("set40 next set8 "); CHECK(Run(0x40, 4)); EXPECT("set40 next set8 next set4 "); CHECK(!Run(0x40, 1)); EXPECT("set40 next set8 next set4 next ");
    printf(g_fails ? "00c3f710_TEST FAIL\n" : "00c3f710_TEST PASS\n");
    return g_fails ? 1 : 0;
}
