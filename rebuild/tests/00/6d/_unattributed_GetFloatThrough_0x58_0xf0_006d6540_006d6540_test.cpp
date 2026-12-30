// Links the row's object: CTCHeroExperience::GetMeleeStrikeAnimationSpeedMultiplierLimitHigh gives one number of the definition.
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" void __cdecl Unexpected() { std::printf("unexpected call\n"); std::exit(1); }
extern "C" { long Blank[256]; }
extern "C" float __fastcall Row(const void* self);
#pragma comment(linker, "/alternatename:@Row@4=?GetMeleeStrikeAnimationSpeedMultiplierLimitHigh@CTCHeroExperience@@QBEMXZ")
int main()
{
    static float def[0x100]; static char self[0x80]; int i;
    for (i = 0; i < 0x100; ++i) def[i] = i + 0.5f; At<void*>(self, 0x58) = def;
    CHECK(Row(self) == 0xF0 / 4 + 0.5f); def[0xF0 / 4] = -3.25f; CHECK(Row(self) == -3.25f);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("006d6540_TEST PASS\n");
    return 0;
}
