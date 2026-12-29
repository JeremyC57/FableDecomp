// Links the row's object: the constructor of NCreatureMode::CModeCarryingPlateStand. The base CModeStandBase with the thing, its table, then the animation filter (+0x68) of the
// group "CARRYING_PLATE" with the checksum of the name (+0x70). The base, the string functions and CCRC::Calc are bound here.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(void* base, int offset) { return *(T*)((char*)base + offset); }
struct Text { const char* Data; long Length; };
extern "C" void* __fastcall Row(void* self, int, void* thing);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@12=??0CModeCarryingPlateStand@NCreatureMode@@QAE@AAVCThing@@@Z")
#pragma comment(linker, "/alternatename:??0CModeStandBase@@QAE@AAVCThing@@@Z=@BaseMake@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@TextFrom@16")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@TextMake@8")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@TextAssign@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@TextGone@8")
#pragma comment(linker, "/alternatename:?Calc@CCRC@@SIKKPBXK@Z=@Checksum@12")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_NullCharacter")
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }     // what the object names beside: tables and copies
#pragma comment(linker, "/alternatename:??_GCAnimFilterBase@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:?IsRemoveOnDeactivate@CModeBase@CTCCreatureModeManager@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?IsHoldWeaponWithBothHands@CModeBase@CTCCreatureModeManager@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?IsAllowingPlayerSpecialMovementMoves@CModeCarryingStandBase@NCreatureMode@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?IsIdleMode@CModeBase@CTCCreatureModeManager@@UBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?GetMovementSpeed@CModeStandBase@@UBEMABVC3DVector@@0W4EMovementType@@@Z=_Never")
#pragma comment(linker, "/alternatename:?OnDeactivate@CModeCarryingStandBase@NCreatureMode@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?OnActivate@CModeStandBase@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?GetAnimFilter@CModeBase@CTCCreatureModeManager@@UBEABVCAnimFilterBase@@XZ=_Never")
#pragma comment(linker, "/alternatename:?FrameUpdate@CModeCarryingStandBase@NCreatureMode@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?AnimUpdate@CModeStandBase@@UAEXAAVCAnimateThing@@@Z=_Never")
#pragma comment(linker, "/alternatename:??_GCModeCarryingStandBase@NCreatureMode@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:??1CModeStandBase@@UAE@XZ=_Never")
#pragma comment(linker, "/alternatename:??_GCAnimFilterOfGroup@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:?Clone@CAnimFilterOfGroup@@UBEPAVCAnimFilterBase@@XZ=_Never")
#pragma comment(linker, "/alternatename:??RCAnimFilterOfGroup@@UBE_NABVCAnimationEntry@@@Z=_Never")
#pragma comment(linker, "/alternatename:?GetHoldingAnimIndex@CModeCarryingPlateStand@NCreatureMode@@MBEJXZ=_Never")
#pragma comment(linker, "/alternatename:?GetAnimFilter@CModeCarryingPlateStand@NCreatureMode@@UBEABVCAnimFilterBase@@XZ=_Never")
#pragma comment(linker, "/alternatename:?GetType@CModeCarryingPlateStand@NCreatureMode@@UBEKXZ=_Never")
#pragma comment(linker, "/alternatename:??_GCModeCarryingPlateStand@NCreatureMode@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:_ModeTable=??_7CModeCarryingPlateStand@NCreatureMode@@6B@")
#pragma comment(linker, "/alternatename:_GroupTable=??_7CAnimFilterOfGroup@@6B@")
static char g_log[32]; static int g_logs = 0; static unsigned long g_self[64]; extern "C" void *ModeTable[], *GroupTable[]; extern "C" { extern const char NullCharacter = 0; } static bool g_empty; static Text g_text;
static void Log(char c) { g_log[g_logs++] = c; g_log[g_logs] = 0; }
extern "C" void* __fastcall BaseMake(void* self, int, void* thing) { CHECK(self == g_self && thing == (void*)0x1230); Log('B'); At<long>(self, 0) = 1; return self; }
extern "C" Text** __fastcall TextFrom(Text** self, int, const char* text, long size) { CHECK(size == -1 && std::strcmp(text, "CARRYING_PLATE") == 0); g_text.Data = text; g_text.Length = 14; *self = g_empty ? 0 : &g_text; Log('T'); return self; }
extern "C" Text** __fastcall TextMake(Text** self, int) { CHECK((char*)self == (char*)g_self + 0x6C); Log('M'); *self = 0; return self; }
extern "C" Text** __fastcall TextAssign(Text** self, int, Text** other) { CHECK((char*)self == (char*)g_self + 0x6C && *other == (g_empty ? 0 : &g_text)); Log('A'); *self = *other; return self; }
extern "C" void __fastcall TextGone(Text** self, int) { CHECK((char*)self != (char*)g_self + 0x6C && *self == (g_empty ? 0 : &g_text)); Log('G'); }
extern "C" unsigned long __fastcall Checksum(unsigned long start, const void* data, unsigned long size) { CHECK(start == 0 && data == (g_empty ? &NullCharacter : g_text.Data) && size == (g_empty ? 0u : 14u)); Log('C'); return 0xC0DE; }
int main()
{
    int c, i;
    for (c = 0; c < 2; ++c) {
        g_empty = c != 0; g_logs = 0; for (i = 0; i < 64; ++i) g_self[i] = 0x5A5A5A5A;
        CHECK(Row(g_self, 0, (void*)0x1230) == g_self); CHECK(std::strcmp(g_log, "BTMACG") == 0); CHECK(At<void**>(g_self, 0) == ModeTable && At<void**>(g_self, 0x68) == GroupTable && At<Text*>(g_self, 0x6C) == (g_empty ? 0 : &g_text) && At<long>(g_self, 0x70) == 0xC0DE);
        for (i = 1; i < 64; ++i) CHECK((i >= 0x68 / 4 && i <= 0x70 / 4) || g_self[i] == 0x5A5A5A5A);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("0073fc10_TEST PASS\n");
    return 0;
}
