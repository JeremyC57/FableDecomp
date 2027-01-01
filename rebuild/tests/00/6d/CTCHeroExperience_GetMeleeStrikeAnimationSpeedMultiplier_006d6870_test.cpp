// Behaviour test for 0x006D6870 CTCHeroExperience::GetMeleeStrikeAnimationSpeedMultiplier: links the row's object. The weight at +0xF8 of the combat definition (+0x58) says how far the value lies on the way from the low one at +0xF4 to the high one at +0xF0. The definition is held meanwhile; the last one who holds it deletes it. The two values are read from the definition the hero has after the weight was asked.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:?GetParameter@CHeroAbilityStatWeight@@QBEMABVCTCHeroExperience@@@Z=@Weight@12")
#pragma comment(linker, "/alternatename:@Row@4=?GetMeleeStrikeAnimationSpeedMultiplier@CTCHeroExperience@@QBEMXZ")
#define WANT(x) do { if (!(x)) { if (++g_bad < 20) printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Never() { printf("a function that this row does not call\n"); exit(1); }
static char g_hero[0x80], g_first[0x120], g_second[0x120]; static long g_held; static float g_part; static bool g_change; static int g_asked, g_deleted;
static void __fastcall Delete(void* self) { WANT(self == g_first && g_asked == 1); ++g_deleted; }
extern "C" float __fastcall Weight(const void* self, int, const void* hero) { WANT(self == g_first + 0xF8 && hero == g_hero && At<long>(g_first, 4) == g_held + 1 && g_deleted == 0); ++g_asked; if (g_change) At<void*>(g_hero, 0x58) = g_second; return g_part; }
extern "C" float __fastcall Row(const void* self);
int main()
{
    static void* const table[3] = { (void*)Never, (void*)Delete, (void*)Never }; static const float parts[4] = { 0, 0.25f, 1, 1.5f };
    for (g_held = 0; g_held < 3; ++g_held) for (int part = 0; part < 4; ++part) for (int change = 0; change < 2; ++change) {
        g_part = parts[part]; g_change = change != 0; g_asked = g_deleted = 0; At<void*>(g_hero, 0x58) = g_first; At<void* const*>(g_first, 0) = At<void* const*>(g_second, 0) = table; At<long>(g_first, 4) = g_held; At<long>(g_second, 4) = 7; At<float>(g_first, 0xF0) = 2; At<float>(g_first, 0xF4) = 10; At<float>(g_second, 0xF0) = 5; At<float>(g_second, 0xF4) = 1;
        float want = change ? 1 + 4 * g_part : 10 - 8 * g_part; WANT(Row(g_hero) == want); WANT(g_asked == 1 && g_deleted == (g_held == 0) && At<long>(g_first, 4) == g_held && At<long>(g_second, 4) == 7);
    }
    printf(g_bad ? "006d6870_TEST FAIL\n" : "006d6870_TEST PASS\n");
    return g_bad ? 1 : 0;
}
