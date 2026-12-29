// Behaviour test for 0x00C3E800: CSalPlatform::ProcessXtc()
// No output, no software 3D voice, headphones, two and four channels; the first use clears both states, a pause makes the next use clear them again.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?ProcessXtc@CSalPlatform@@QAEXXZ")
static long g_sal[0x200 / 4], g_mixer[0x30 / 4];
extern "C" void __fastcall Process(void* self, void*, long left, long right) { if (self == (char*)g_sal + 0x5c) { CHECK(left == 0x11 && right == 0x12); Log("front"); } else { CHECK(self == (char*)g_sal + 0xe8 && left == 0x13 && right == 0x14); Log("rear"); } }
#pragma comment(linker, "/alternatename:?Process@CSalXTC@@QAEXPAH0@Z=@Process@16")
static bool Cleared() { int zero = 0; for (int i = 0x5c / 4; i < 0x174 / 4; ++i) zero += !g_sal[i]; CHECK(zero == 0 || zero == 0x46); CHECK(g_sal[0x174 / 4] == 0x5A5A5A5A); bool all = zero == 0x46; memset((char*)g_sal + 0x5c, 0x5A, 0x118); return all; }
static void Run(int output, int voices, int config, int channels) { g_sal[0x180 / 4] = output; g_sal[0x1cc / 4] = voices; g_sal[0x1b8 / 4] = config; g_sal[0x1bc / 4] = channels; Function(g_sal); }
int main()
{
    memset(g_sal, 0x5A, sizeof g_sal); g_sal[0x58 / 4] = (long)g_mixer; g_mixer[1] = 0x11; g_mixer[2] = 0x12; g_mixer[3] = 0x13; g_mixer[4] = 0x14; At<bool>(g_sal, 0x1c4) = false;
    Run(0, 1, 4, 4); EXPECT(""); CHECK(!Cleared() && !At<bool>(g_sal, 0x1c4)); Run(1, 1, 4, 2); EXPECT("front "); CHECK(Cleared() && At<bool>(g_sal, 0x1c4)); Run(1, 1, 8, 4); EXPECT("front rear "); CHECK(!Cleared()); Run(1, 1, 8, 3); EXPECT("front "); Run(1, 1, 0x40, 6); EXPECT("front rear ");
    Run(0, 0, 4, 4); EXPECT(""); CHECK(At<bool>(g_sal, 0x1c4)); Run(1, 0, 4, 4); EXPECT(""); CHECK(!At<bool>(g_sal, 0x1c4) && !Cleared()); Run(1, 2, 4, 4); EXPECT("front rear "); CHECK(Cleared()); Run(1, 2, 1, 4); EXPECT(""); CHECK(!At<bool>(g_sal, 0x1c4) && !Cleared());
    printf(g_fails ? "00c3e800_TEST FAIL\n" : "00c3e800_TEST PASS\n");
    return g_fails ? 1 : 0;
}
