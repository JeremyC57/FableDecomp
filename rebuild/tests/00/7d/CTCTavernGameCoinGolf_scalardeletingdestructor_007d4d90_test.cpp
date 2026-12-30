// Behaviour test for 0x007D4D90: the deleting destructor of CTCTavernGameCoinGolf ends the object's parts in the order listed below, each at its place, frees the object only when bit 0 of the
// flags is set, and returns the object. The test links the object of the row; the row's unit also writes the constructor and the class table, so the other functions
// they refer to share one stub, which must stay uncalled.
#include <cstdio>
#include <cstring>
static char g_object[0x400];
struct Event { const char* What; const void* Where; };
static Event g_events[32];
static int g_count = 0, g_other = 0;
static void Note(const char* what, const void* where) { if (g_count < 32) { g_events[g_count].What = what; g_events[g_count].Where = where; } ++g_count; }
static const void*& Word(int offset) { return *(const void**)(g_object + offset); }
extern "C" void __fastcall Destroy0(void* object) { Note("~CTCTavernGame", object); }
#pragma comment(linker, "/alternatename:??1CTCTavernGame@@UAE@XZ=@Destroy0@4")
extern "C" void __cdecl free(void* block) { Note("free", block); }   // the C library's name: the container memory comes from malloc
// room for three coins of 0x3C bytes, two are in use; slot 0 of a coin's class table is its deleting destructor, called with the flags 0
static char g_coins[3 * 0x3c];
static void __fastcall DestroyCoin(void* coin, int, unsigned int flags) { Note(flags == 0 ? "coin" : "coin with flags", coin); }
static void* const g_coinTable[1] = { (void*)&DestroyCoin };
extern "C" void __cdecl Unused() { ++g_other; }
#pragma comment(linker, "/alternatename:?DrawBetAndMoney@CTCTavernGame@@UAEXABVCEnginePrimitivePrepareInfo@@MMMMMM@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetTotalWinnings@CTCTavernGame@@UAE?AVCWideString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetPlayersMoney@CTCTavernGame@@UAE?AVCWideString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetBet@CTCTavernGame@@UAE?AVCWideString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetAdditionalInfo@CTCTavernGame@@UAE?AVCWideString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetWinPhrase@CTCTavernGame@@UAE?AVCWideString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?Farewell@CTCTavernGame@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?UpdateValues@CTCTavernGame@@UAE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?ReactionAndPayout@CTCTavernGame@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?Betting@CTCTavernGame@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?Instructions@CTCTavernGame@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?Options@CTCTavernGame@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?Greeting@CTCTavernGame@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?QuitMidGame@CTCTavernGame@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?EndRound@CTCTavernGameCoinBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?NewRound@CTCTavernGameCoinBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?NewGame@CTCTavernGameCoinBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?LeaveGame@CTCTavernGameCoinBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?EnterGame@CTCTavernGameCoinBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ProcessInput@CTCTavernGame@@UAEXABVCInputEvent@@AAVCProcessedInput@@PAVCInputProcessTavernGame@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?HandleMessage@CTCBase@@UAEXABVCMessageBase@NTCMessages@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GlobalUpdate@CTCBase@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?IsCopyable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsDriver@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsComponentSerialisable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetInterfaceType@CTCTavernGameCoinBase@@UBE?AW4ETCInterfaceType@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSerialisableForHeroState@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsSerialiseCreatable@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?IsFreeForDeletion@CTCBase@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?Validate@CTCBase@@UBE_NAAVCCharString@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnSetInLimbo@CTCBase@@UAEX_N@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnLevelUnload@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnKill@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnDie@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?Copy@CTCBase@@UAEXABV1@@Z=_Unused")
#pragma comment(linker, "/alternatename:?DrawPreparePrimitivesForRendering@CTCTavernGame@@UAEXABVCEnginePrimitivePrepareInfo@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?BulletTimeFrameUpdate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?FrameUpdate@CTCTavernGame@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?HasFrameUpdate@CTCTavernGame@@UBE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?RenderUpdate@CTCBase@@UAEXM@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnInitialActivate@CTCTavernGameCoinBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?InitialActivate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnCreate@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ConstructFromParams@CTCBase@@UAEXABVCTCParamsBase@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?OnRemove@CTCBase@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnSerialise@CTCTavernGame@@UAEXAAVCPersistContext@@_N@Z=_Unused")
#pragma comment(linker, "/alternatename:??0CTCTavernGame@@QAE@AAVCThing@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetAdditionalInfo@CTCTavernGameCoinGolf@@UAE?AVCWideString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetRequiredScore@CTCTavernGameCoinGolf@@UAE?AVCWideString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetCurrentScore@CTCTavernGameCoinGolf@@UAE?AVCWideString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?GetBestScore@CTCTavernGameCoinGolf@@UAE?AVCWideString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?UpdateValues@CTCTavernGameCoinGolf@@UAE_NXZ=_Unused")
#pragma comment(linker, "/alternatename:?QuitMidGame@CTCTavernGameCoinGolf@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?EndRound@CTCTavernGameCoinGolf@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?NewRound@CTCTavernGameCoinGolf@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?NewGame@CTCTavernGameCoinGolf@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?LeaveGame@CTCTavernGameCoinGolf@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?EnterGame@CTCTavernGameCoinGolf@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?ProcessInput@CTCTavernGameCoinGolf@@UAEXABVCInputEvent@@AAVCProcessedInput@@PAVCInputProcessTavernGame@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetClassTypeName@CTCTavernGameCoinGolf@@UBE?AVCCharString@@XZ=_Unused")
#pragma comment(linker, "/alternatename:?DrawPreparePrimitivesForRendering@CTCTavernGameCoinGolf@@UAEXABVCEnginePrimitivePrepareInfo@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?FrameUpdate@CTCTavernGameCoinGolf@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?OnInitialActivate@CTCTavernGameCoinGolf@@UAEXXZ=_Unused")
#pragma comment(linker, "/alternatename:?GetDef@CTCTavernGame@@QAEXPAV?$CDefPointer@$$CBVCTavernGameDef@@@@@Z=_Unused")
void __cdecl operator delete(void* object) { Note("operator delete", object); }
void* __cdecl operator new(unsigned int) { ++g_other; return g_object; }
extern "C" void* __fastcall DeletingDestructor(void* object, int, unsigned int flags);   // __thiscall with one argument: the same registers and stack
#pragma comment(linker, "/alternatename:@DeletingDestructor@12=??_GCTCTavernGameCoinGolf@@UAEPAXI@Z")

static const Event kExpected[] = {
    { "coin", g_coins },
    { "coin", g_coins + 0x3c },
    { "free", g_coins },
    { "~CTCTavernGame", g_object },
};
static const Event kEmpty[] = {
    { "~CTCTavernGame", g_object },
};

static void Prepare()
{
    std::memset(g_object, 0, sizeof g_object);
    g_count = 0;
    *(const void**)g_coins = *(const void**)(g_coins + 0x3c) = *(const void**)(g_coins + 2 * 0x3c) = g_coinTable; Word(0xfc) = g_coins; Word(0x100) = g_coins + 2 * 0x3c; Word(0x104) = g_coins + 3 * 0x3c;   // Coins: begin, end, end of the memory
}

static bool Same(const Event* expected, int count, bool deleted)
{
    if (g_count != count + (deleted ? 1 : 0) || g_other != 0) return false;
    for (int i = 0; i < count; ++i)
        if (std::strcmp(g_events[i].What, expected[i].What) != 0 || (expected[i].Where != 0 && g_events[i].Where != expected[i].Where)) return false;
    return !deleted || (std::strcmp(g_events[count].What, "operator delete") == 0 && g_events[count].Where == g_object);
}

int main()
{
    const int count = sizeof kExpected / sizeof kExpected[0];
    Prepare();
    if (DeletingDestructor(g_object, 0, 0) != g_object || !Same(kExpected, count, false)) { std::printf("007d4d90_TEST FAIL without the flag\n"); return 1; }
    Prepare();
    if (DeletingDestructor(g_object, 0, 2) != g_object || !Same(kExpected, count, false)) { std::printf("007d4d90_TEST FAIL with another flag\n"); return 1; }
    Prepare();
    if (DeletingDestructor(g_object, 0, 1) != g_object || !Same(kExpected, count, true)) { std::printf("007d4d90_TEST FAIL with the flag\n"); return 1; }
    // no memory: nothing is freed
    Prepare(); std::memset(g_object, 0, sizeof g_object);
    if (DeletingDestructor(g_object, 0, 1) != g_object || !Same(kEmpty, sizeof kEmpty / sizeof kEmpty[0], true)) { std::printf("007d4d90_TEST FAIL empty\n"); return 1; }
    std::printf("PASS_007d4d90\n");
    return 0;
}
