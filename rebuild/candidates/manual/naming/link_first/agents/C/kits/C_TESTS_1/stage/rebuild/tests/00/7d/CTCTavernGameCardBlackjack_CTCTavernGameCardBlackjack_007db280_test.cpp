// Behaviour test for 0x007DB280, the constructor of CTCTavernGameCardBlackjack. It links the real row object.
// The memory holds 0xAB before the call. Expected: the base constructor runs once, first, with the same object and owner; the first word is
// the class table 0x0126F8F4, whose slot 0 is the deleting destructor; the vectors DealersCards (+0x318), PlayersCards (+0x324) and Bets (+0x330) are empty;
// every other byte keeps 0xAB; the object's address comes back. No other function of the row object may run (they all go to Unexpected).
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Construct@12=??0CTCTavernGameCardBlackjack@@QAE@AAVCThing@@@Z")
#pragma comment(linker, "/alternatename:@ClassTable@0=??_GCTCTavernGameCardBlackjack@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:??0CTCTavernGameCardBase@@QAE@AAVCThing@@@Z=@BaseConstructor@12")
#pragma comment(linker, "/alternatename:??3@YAXPAX@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??1CTCTavernGame@@UAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?UpdateHighlightedCard@CTCTavernGameCardBlackjack@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?ShuffleCards@CTCTavernGameCardBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?SelectCard@CTCTavernGameCardBlackjack@@UAE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetRandomCard@CTCTavernGameCardBase@@UAEXAAJ0JJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetCardOrder@CTCTavernGameCardBlackjack@@UAEJXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?CardsMainGame@CTCTavernGameCardBlackjack@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?TurnCardsBack@CTCTavernGameCardBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?CardsTurning@CTCTavernGameCardBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?CardsFinishedMoving@CTCTavernGameCardBlackjack@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?CardsMoving@CTCTavernGameCardBlackjack@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?DealCards@CTCTavernGameCardBlackjack@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?DrawBetAndMoney@CTCTavernGameCardBlackjack@@UAEXABVCEnginePrimitivePrepareInfo@@MMMMMM@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetTotalWinnings@CTCTavernGame@@UAE?AVCWideString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetPlayersMoney@CTCTavernGame@@UAE?AVCWideString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetBet@CTCTavernGameCardBlackjack@@UAE?AVCWideString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetAdditionalInfo@CTCTavernGameCardBlackjack@@UAE?AVCWideString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetRequiredScore@CTCTavernGameCardBlackjack@@UAE?AVCWideString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetCurrentScore@CTCTavernGameCardBlackjack@@UAE?AVCWideString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetBestScore@CTCTavernGameCardBlackjack@@UAE?AVCWideString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetWinPhrase@CTCTavernGameCardBlackjack@@UAE?AVCWideString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Farewell@CTCTavernGame@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?UpdateValues@CTCTavernGameCardBlackjack@@UAE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?ReactionAndPayout@CTCTavernGameCardBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Betting@CTCTavernGame@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Instructions@CTCTavernGame@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Options@CTCTavernGame@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Greeting@CTCTavernGame@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?QuitMidGame@CTCTavernGameCardBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?EndRound@CTCTavernGameCardBlackjack@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?NewRound@CTCTavernGameCardBlackjack@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?NewGame@CTCTavernGameCardBlackjack@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?LeaveGame@CTCTavernGameCardBlackjack@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?EnterGame@CTCTavernGameCardBlackjack@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?ProcessInput@CTCTavernGameCardBlackjack@@UAEXABVCInputEvent@@AAVCProcessedInput@@PAVCInputProcessTavernGame@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?HandleMessage@CTCBase@@UAEXABVCMessageBase@NTCMessages@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GlobalUpdate@CTCBase@@UAEX_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?IsCopyable@CTCBase@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsDriver@CTCBase@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsComponentSerialisable@CTCBase@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetClassTypeName@CTCTavernGameCardBlackjack@@UBE?AVCCharString@@XZ=_Unexpected")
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
#pragma comment(linker, "/alternatename:?FrameUpdate@CTCTavernGameCardBlackjack@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?HasFrameUpdate@CTCTavernGame@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?RenderUpdate@CTCBase@@UAEXM@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?OnInitialActivate@CTCTavernGameCardBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?InitialActivate@CTCBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?OnCreate@CTCBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?ConstructFromParams@CTCBase@@UAEXABVCTCParamsBase@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?OnRemove@CTCBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?OnSerialise@CTCTavernGameCardBlackjack@@UAEXAAVCPersistContext@@_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCTCTavernGameCardBlackjack@@UAEPAXI@Z=_Unexpected")

extern "C" void* __fastcall Construct(void* object, int edx, void* owner);
extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
extern "C" void* __fastcall ClassTable();
void operator delete(void*) { Unexpected(); }

static unsigned char g_object[0x378];
static int g_bases, g_bad;
static int g_owner;

extern "C" void* __fastcall BaseConstructor(void* object, int, void* owner)
{
    ++g_bases;
    if (object != g_object || owner != &g_owner) g_bad = 1;
    for (int i = 0; i < (int)sizeof g_object; ++i) if (g_object[i] != 0xAB) g_bad = 1;     // nothing is written before the base class
    return object;
}

static bool Zeroed(int offset)
{
    static const int words[] = { 0x318, 0x31c, 0x320, 0x324, 0x328, 0x32c, 0x330, 0x334, 0x338 };
    for (int i = 0; i < (int)(sizeof words / sizeof words[0]); ++i) if (offset >= words[i] && offset < words[i] + 4) return true;
    return false;
}

int main()
{
    std::memset(g_object, 0xAB, sizeof g_object);
    void* result = Construct(g_object, 0, &g_owner);
    void** table; std::memcpy(&table, g_object, sizeof table);
    if (result != g_object || g_bases != 1 || g_bad || table[0] != (void*)&ClassTable) { std::printf("007db280_TEST FAIL base %d bad %d\n", g_bases, g_bad); return 1; }
    for (int i = 4; i < (int)sizeof g_object; ++i)
        if (g_object[i] != (Zeroed(i) ? 0 : 0xAB)) { std::printf("007db280_TEST FAIL byte 0x%x\n", i); return 1; }
    std::printf("007db280_TEST PASS\n");
    return 0;
}
