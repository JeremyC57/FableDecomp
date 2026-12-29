// Links the row's object: CAIStateGroup_ApprenticeHero::IsDummyTypeLegal. A kind of dummy is free when the player does not use the dummies of that kind; there are three kinds.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
static char g_log[8192];                                             // what the row called, in order
static void Log(const char* format, ...) { va_list v; va_start(v, format); std::vsprintf(g_log + std::strlen(g_log), format, v); va_end(v); std::strcat(g_log, " "); }
#define EXPECT(text) do { if (std::strcmp(g_log, text)) { if (++g_bad < 20) std::printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, text); } g_log[0] = 0; } while (0)
extern "C" int __fastcall Row(void* self, int, long kind);
#pragma comment(linker, "/alternatename:@Row@12=?IsDummyTypeLegal@CAIStateGroup_ApprenticeHero@@IAE_NJ@Z")
extern "C" { unsigned char Melee, Ranged, Will; }
#pragma comment(linker, "/alternatename:?PlayerUsingMeleeDummies@CTCAIScratchpad@@2_NA=_Melee")
#pragma comment(linker, "/alternatename:?PlayerUsingRangedDummies@CTCAIScratchpad@@2_NA=_Ranged")
#pragma comment(linker, "/alternatename:?PlayerUsingWillDummies@CTCAIScratchpad@@2_NA=_Will")
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }     // what the object names beside: tables and copies
#pragma comment(linker, "/alternatename:?GFROR13@@YIJK@Z=_Never")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_Never")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_Never")
#pragma comment(linker, "/alternatename:?GetObjectWithScriptName@CAIStateGroup_ApprenticeHero@@IAEPAVCThingGameObject@@ABVCCharString@@@Z=_Never")
#pragma comment(linker, "/alternatename:?GetPWorldSeed@CAIStateGroupBase@@IBEPAKXZ=_Never")
#pragma comment(linker, "/alternatename:?Terminate@CAIStateGroupBase@@QAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?IsStopping@CAIStateGroupBase@@IBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?AIAction_MoveToPosProximity@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@VC3DVector@@MAA_NW4EMovementType@@_N44PBVCThing@@4M@Z=_Never")
#pragma comment(linker, "/alternatename:?GFFloatRandom@@YIMMPAK@Z=_Never")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=_Never")
int main()
{
    for (int used = 0; used < 8; ++used) for (long kind = -2; kind < 6; ++kind) {
        Melee = (used & 1) != 0; Ranged = (used & 2) != 0; Will = (used & 4) != 0;
        CHECK((Row(0, 0, kind) & 0xFF) == (kind >= 0 && kind < 3 && !(used >> kind & 1)));
        CHECK(Melee == ((used & 1) != 0) && Ranged == ((used & 2) != 0) && Will == ((used & 4) != 0));
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00929f70_TEST PASS\n");
    return 0;
}
