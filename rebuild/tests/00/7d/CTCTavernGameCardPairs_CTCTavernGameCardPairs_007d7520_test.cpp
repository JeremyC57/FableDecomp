// Behaviour test for 0x007D7520, the constructor of CTCTavernGameCardPairs. It links the row's object.
// The memory holds 0xAB before the call. Expected: the base constructor runs once, first, with the same object and owner; the first word is the class table, whose
// slot 0 is the deleting destructor; the target time (+0x98) is the score of the last prize of the game's def; the game type (+0x300) is 1; +0x31C and +0x328 are 0;
// every other byte keeps 0xAB; the def gives back its one reference and is destroyed only when that was the last.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Construct@12=??0CTCTavernGameCardPairs@@QAE@AAVCThing@@@Z")
#pragma comment(linker, "/alternatename:@ClassTable@0=??_GCTCTavernGameCardPairs@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:??0CTCTavernGameCardBase@@QAE@AAVCThing@@@Z=@BaseConstructor@12")
#pragma comment(linker, "/alternatename:?GetDef@CTCTavernGame@@QAEXPAV?$CDefPointer@$$CBVCTavernGameDef@@@@@Z=@GetDef@12")
#pragma comment(linker, "/alternatename:??1CTCTavernGame@@UAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?UpdateHighlightedCard@CTCTavernGameCardBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?ShuffleCards@CTCTavernGameCardPairs@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?SelectCard@CTCTavernGameCardPairs@@UAE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetRandomCard@CTCTavernGameCardPairs@@UAEXAAJ0JJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetCardOrder@CTCTavernGameCardPairs@@UAEJXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?CardsMainGame@CTCTavernGameCardPairs@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?TurnCardsBack@CTCTavernGameCardBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?CardsTurning@CTCTavernGameCardBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?CardsFinishedMoving@CTCTavernGameCardPairs@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?CardsMoving@CTCTavernGameCardBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?DealCards@CTCTavernGameCardBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?DrawBetAndMoney@CTCTavernGame@@UAEXABVCEnginePrimitivePrepareInfo@@MMMMMM@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetTotalWinnings@CTCTavernGame@@UAE?AVCWideString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetPlayersMoney@CTCTavernGame@@UAE?AVCWideString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetBet@CTCTavernGame@@UAE?AVCWideString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetAdditionalInfo@CTCTavernGame@@UAE?AVCWideString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetRequiredScore@CTCTavernGameCardPairs@@UAE?AVCWideString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetCurrentScore@CTCTavernGameCardPairs@@UAE?AVCWideString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetBestScore@CTCTavernGameCardPairs@@UAE?AVCWideString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetWinPhrase@CTCTavernGame@@UAE?AVCWideString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Farewell@CTCTavernGame@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?UpdateValues@CTCTavernGameCardPairs@@UAE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?ReactionAndPayout@CTCTavernGameCardBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Betting@CTCTavernGame@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Instructions@CTCTavernGame@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Options@CTCTavernGame@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Greeting@CTCTavernGame@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?QuitMidGame@CTCTavernGameCardBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?EndRound@CTCTavernGameCardPairs@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?NewRound@CTCTavernGameCardPairs@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?NewGame@CTCTavernGameCardBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?LeaveGame@CTCTavernGameCardPairs@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?EnterGame@CTCTavernGameCardPairs@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?ProcessInput@CTCTavernGameCardPairs@@UAEXABVCInputEvent@@AAVCProcessedInput@@PAVCInputProcessTavernGame@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?HandleMessage@CTCBase@@UAEXABVCMessageBase@NTCMessages@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GlobalUpdate@CTCBase@@UAEX_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?IsCopyable@CTCBase@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsDriver@CTCBase@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsComponentSerialisable@CTCBase@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetClassTypeName@CTCTavernGameCardPairs@@UBE?AVCCharString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetInterfaceType@CTCTavernGame@@UBE?AW4ETCInterfaceType@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsSerialisableForHeroState@CTCBase@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsSerialiseCreatable@CTCBase@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsFreeForDeletion@CTCBase@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Validate@CTCBase@@UBE_NAAVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?OnSetInLimbo@CTCBase@@UAEX_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?OnLevelUnload@CTCBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?OnKill@CTCBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?OnDie@CTCBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Copy@CTCBase@@UAEXABV1@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?DrawPreparePrimitivesForRendering@CTCTavernGame@@UAEXABVCEnginePrimitivePrepareInfo@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?BulletTimeFrameUpdate@CTCBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?FrameUpdate@CTCTavernGameCardBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?HasFrameUpdate@CTCTavernGame@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?RenderUpdate@CTCBase@@UAEXM@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?OnInitialActivate@CTCTavernGameCardBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?InitialActivate@CTCBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?OnCreate@CTCBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?ConstructFromParams@CTCBase@@UAEXABVCTCParamsBase@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?OnRemove@CTCBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?OnSerialise@CTCTavernGameCardPairs@@UAEXAAVCPersistContext@@_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCTCTavernGameCardPairs@@UAEPAXI@Z=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
extern "C" void* __fastcall Construct(void* object, int, void* owner);
extern "C" void* __fastcall ClassTable();

static unsigned char g_object[0x380];
static int g_owner, g_bases, g_gets, g_destroyed, g_bad;
struct Prize { float Score; long Multiplier; };
static Prize g_prizes[3] = { { 10.0f, 1 }, { 20.0f, 2 }, { 35.5f, 3 } };
// the def: +0x00 class table (slot 1 destroys), +0x04 references, +0x174 / +0x178 first and end of the prizes
static void* g_def[0x200 / 4];
static void __fastcall Destroy(void* def) { ++g_destroyed; if (def != g_def) g_bad = 1; }
static void* g_table[2] = { (void*)&Unexpected, (void*)&Destroy };

extern "C" void* __fastcall BaseConstructor(void* object, int, void* owner)
{
    ++g_bases;
    if (object != g_object || owner != &g_owner || g_gets) g_bad = 1;
    for (int i = 0; i < (int)sizeof g_object; ++i) if (g_object[i] != 0xAB) g_bad = 1;     // nothing is written before the base class
    return object;
}

extern "C" void __fastcall GetDef(void* game, int, void** out)
{
    ++g_gets;
    if (game != g_object || *out != 0) g_bad = 1;
    *out = g_def; g_def[1] = (void*)((long)g_def[1] + 1);
}

static bool Run(long references, int destroyed, int prizes)
{
    std::memset(g_object, 0xAB, sizeof g_object);
    g_bases = g_gets = g_destroyed = 0;
    g_def[0] = g_table; g_def[1] = (void*)references; g_def[0x174 / 4] = g_prizes; g_def[0x178 / 4] = g_prizes + prizes;
    if (Construct(g_object, 0, &g_owner) != g_object || g_bases != 1 || g_gets != 1 || g_bad) return false;
    if (g_def[1] != (void*)references || g_destroyed != destroyed) return false;
    void** table; std::memcpy(&table, g_object, 4);
    float target; std::memcpy(&target, g_object + 0x98, 4);
    long type, moved, direction; std::memcpy(&type, g_object + 0x300, 4); std::memcpy(&moved, g_object + 0x31c, 4); std::memcpy(&direction, g_object + 0x328, 4);
    if (table[0] != (void*)&ClassTable || target != g_prizes[prizes - 1].Score || type != 1 || moved != 0 || direction != 0) return false;
    for (int i = 4; i < (int)sizeof g_object; ++i) {
        int word = i & ~3;
        if (word != 0x98 && word != 0x300 && word != 0x31c && word != 0x328 && g_object[i] != 0xAB) { std::printf("byte 0x%x\n", i); return false; }
    }
    return true;
}

int main()
{
    if (!Run(1, 0, 3)) { std::printf("007d7520_TEST FAIL def in use\n"); return 1; }
    if (!Run(0, 1, 2)) { std::printf("007d7520_TEST FAIL last reference\n"); return 1; }
    std::printf("007d7520_TEST PASS\n");
    return 0;
}
