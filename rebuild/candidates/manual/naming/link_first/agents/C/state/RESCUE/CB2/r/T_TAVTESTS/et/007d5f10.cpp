// Behaviour test for 0x007D5F10, the deleting destructor of CTCTavernGameCardSorting (slot 0 of its class table 0x0126F5B4). It links the real row object.
// The object has two particle-effect pointers, and cards and a pack on the heap. Expected: each pointer's deleting destructor runs once with
// flags 0, in order; the base destructor ~CTCTavernGame runs once, after them, on the same object; the object is freed only with bit 0 of
// the flags; the object's address comes back. No other function of the row object may run (they all go to Unexpected).
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@DeletingDestructor@12=??_GCTCTavernGameCardSorting@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:??1CTCTavernGame@@UAE@XZ=@GameDestructor@8")
#pragma comment(linker, "/alternatename:?UpdateHighlightedCard@CTCTavernGameCardBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?ShuffleCards@CTCTavernGameCardBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?SelectCard@CTCTavernGameCardSorting@@UAE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetRandomCard@CTCTavernGameCardBase@@UAEXAAJ0JJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetCardOrder@CTCTavernGameCardSorting@@UAEJXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?CardsMainGame@CTCTavernGameCardSorting@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?TurnCardsBack@CTCTavernGameCardBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?CardsTurning@CTCTavernGameCardBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?CardsFinishedMoving@CTCTavernGameCardBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?CardsMoving@CTCTavernGameCardBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?DealCards@CTCTavernGameCardBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?DrawBetAndMoney@CTCTavernGame@@UAEXABVCEnginePrimitivePrepareInfo@@MMMMMM@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetTotalWinnings@CTCTavernGame@@UAE?AVCWideString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetPlayersMoney@CTCTavernGame@@UAE?AVCWideString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetBet@CTCTavernGame@@UAE?AVCWideString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetAdditionalInfo@CTCTavernGameCardSorting@@UAE?AVCWideString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetRequiredScore@CTCTavernGameCardSorting@@UAE?AVCWideString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetCurrentScore@CTCTavernGameCardSorting@@UAE?AVCWideString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetBestScore@CTCTavernGameCardSorting@@UAE?AVCWideString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetWinPhrase@CTCTavernGame@@UAE?AVCWideString@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Farewell@CTCTavernGame@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?UpdateValues@CTCTavernGameCardSorting@@UAE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?ReactionAndPayout@CTCTavernGameCardBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Betting@CTCTavernGame@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Instructions@CTCTavernGame@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Options@CTCTavernGame@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?Greeting@CTCTavernGame@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?QuitMidGame@CTCTavernGameCardBase@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?EndRound@CTCTavernGameCardSorting@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?NewRound@CTCTavernGameCardSorting@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?NewGame@CTCTavernGameCardSorting@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?LeaveGame@CTCTavernGameCardSorting@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?EnterGame@CTCTavernGameCardSorting@@UAEXXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?ProcessInput@CTCTavernGameCardBase@@UAEXABVCInputEvent@@AAVCProcessedInput@@PAVCInputProcessTavernGame@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?HandleMessage@CTCBase@@UAEXABVCMessageBase@NTCMessages@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GlobalUpdate@CTCBase@@UAEX_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?IsCopyable@CTCBase@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsDriver@CTCBase@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?IsComponentSerialisable@CTCBase@@UBE_NXZ=_Unexpected")
#pragma comment(linker, "/alternatename:?GetClassTypeName@CTCTavernGameCardSorting@@UBE?AVCCharString@@XZ=_Unexpected")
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
#pragma comment(linker, "/alternatename:?OnSerialise@CTCTavernGameCardSorting@@UAEXAAVCPersistContext@@_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCTCTavernGameCardSorting@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetDef@CTCTavernGame@@QAEXPAV?$CDefPointer@$$CBVCTavernGameDef@@@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CTCTavernGameCardBase@@QAE@AAVCThing@@@Z=_Unexpected")

extern "C" void* __fastcall DeletingDestructor(void* object, int edx, unsigned int flags);
extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }

static unsigned char g_object[0x340];
static int g_games, g_frees, g_effects, g_bad;
static void* g_freed;

extern "C" void __fastcall GameDestructor(void* object, int) { ++g_games; if (object != g_object || g_effects != 2) g_bad = 1; }
void operator delete(void* memory) { ++g_frees; g_freed = memory; if (g_games != 1) g_bad = 1; }

struct Effect { void** table; long item; };
static Effect* g_first;
static void* __fastcall EffectDestructor(Effect* effect, int, unsigned int flags)
{
    if (effect != g_first + g_effects || flags != 0) g_bad = 1;
    ++g_effects;
    return effect;
}
static void* g_effectTable[1] = { (void*)&EffectDestructor };

static void Put(int offset, void* begin, int size)
{
    char* first = (char*)begin; void* fields[3] = { first, first + size, first + size };
    std::memcpy(g_object + offset, fields, sizeof fields);
}

static bool Check(unsigned int flags, int frees)
{
    std::memset(g_object, 0, sizeof g_object);
    g_first = (Effect*)std::malloc(2 * sizeof(Effect));
    g_first[0].table = g_first[1].table = g_effectTable;
    Put(0x128, std::malloc(16), 16);                     // Cards
    Put(0x134, std::malloc(8), 8);                       // Pack
    Put(0x148, g_first, 2 * sizeof(Effect));             // ParticleEffects
    g_games = g_frees = g_effects = g_bad = 0; g_freed = 0;
    void* result = DeletingDestructor(g_object, 0, flags);
    return result == g_object && !g_bad && g_effects == 2 && g_games == 1 && g_frees == frees && g_freed == (frees ? g_object : 0);
}

int main()
{
    if (Check(0, 0) && Check(1, 1) && Check(2, 0) && Check(3, 1)) { std::printf("007d5f10_TEST PASS\n"); return 0; }
    std::printf("007d5f10_TEST FAIL games %d frees %d effects %d bad %d\n", g_games, g_frees, g_effects, g_bad);
    return 1;
}
