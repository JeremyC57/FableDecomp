// Behaviour test for 0x007D49E0: the constructor of CTCTavernGameCoinGolf builds the tavern game for the owner, then empties the coins, the held coin and the arrow, sets its class table, takes the target
// round from the last prize score of the definition (cut to a whole number) and lets go of the definition. The test links the object of the row; what the function does not call shares one stub.
#include <cstdio>
#include <cstring>
static char g_object[0x400];
struct Event { const char* What; const void* Where; };
static Event g_events[32];
static int g_count = 0, g_other = 0;
static void Note(const char* what, const void* where) { if (g_count < 32) { g_events[g_count].What = what; g_events[g_count].Where = where; } ++g_count; }
static char g_owner[16];
struct Definition { const void* const* Table; int Count; char Gap[0x170]; const char* PrizeScoresEnd; };   // the end of the vector of 0x30-byte prize scores is at +0x178
static void __fastcall EndDefinition(void* definition) { Note("definition", definition); }
static const void* const g_definitionTable[2] = { 0, (const void*)&EndDefinition };
static Definition g_definition;
static float g_scores[2 * 12];   // two prize scores; Score is the float at +0x28 of each
extern "C" void* __fastcall ConstructBase(void* game, int, void* owner) { Note("base", game); Note("owner", owner); return game; }
extern "C" void __fastcall GetDef(void* game, int, void** definition) { Note(*definition == 0 ? "get definition" : "pointer not empty", game); *definition = &g_definition; }
#pragma comment(linker, "/alternatename:??0CTCTavernGame@@QAE@AAVCThing@@@Z=@ConstructBase@12")
#pragma comment(linker, "/alternatename:?GetDef@CTCTavernGame@@QAEXPAV?$CDefPointer@$$CBVCTavernGameDef@@@@@Z=@GetDef@12")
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
#pragma comment(linker, "/alternatename:??1CTCTavernGame@@UAE@XZ=_Unused")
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
void __cdecl operator delete(void* object) { Note("operator delete", object); }
void* __cdecl operator new(unsigned int) { ++g_other; return g_object; }
extern "C" void* __fastcall Construct(void* object, int, void* owner);   // __thiscall with one argument: the same registers and stack
#pragma comment(linker, "/alternatename:@Construct@12=??0CTCTavernGameCoinGolf@@QAE@AAVCThing@@@Z")
extern "C" const void* const ClassTable[];
#pragma comment(linker, "/alternatename:_ClassTable=??_7CTCTavernGameCoinGolf@@6B@")

static const Event kExpected[] = {
    { "base", g_object },
    { "owner", g_owner },
    { "get definition", g_object },
    { "definition", &g_definition },
};

static int Word(int offset) { return *(int*)(g_object + offset); }

// one construction with a definition that has `references` owners; the last prize score is `score`
static const char* Run(int references, float score, int round)
{
    std::memset(g_object, 0x5a, sizeof g_object);
    g_count = 0;
    g_scores[10] = 3.0f; g_scores[22] = score; g_scores[23] = 99.0f;
    g_definition.Table = g_definitionTable; g_definition.Count = references; g_definition.PrizeScoresEnd = (const char*)(g_scores + 24);
    if (Construct(g_object, 0, g_owner) != g_object) return "result";
    const int count = references == 1 ? 4 : 3;
    if (g_count != count || g_other != 0) return "number of calls";
    for (int i = 0; i < count; ++i)
        if (std::strcmp(g_events[i].What, kExpected[i].What) != 0 || g_events[i].Where != kExpected[i].Where) return "calls";
    if (g_definition.Count != references - 1) return "references";
    if (*(const void* const* const*)g_object != ClassTable) return "class table";
    if (Word(0x9c) != round) return "target round";
    if (Word(0xf0) != 0 || Word(0xfc) != 0 || Word(0x100) != 0 || Word(0x104) != 0 || Word(0x108) != 0) return "coins, arrow, held coin";
    static const int kept[] = { 4, 0x98, 0xa0, 0xec, 0xf4, 0xf8, 0x10c };   // places the constructor leaves alone
    for (int k = 0; k < 7; ++k)
        if (Word(kept[k]) != 0x5a5a5a5a) return "a place next to the members";
    return 0;
}

int main()
{
    const char* wrong = Run(1, 7.75f, 7);
    if (wrong == 0) wrong = Run(2, -4.5f, -4);
    if (wrong != 0) { std::printf("007d49e0_TEST FAIL %s\n", wrong); return 1; }
    std::printf("007d49e0_TEST PASS\n");
    return 0;
}
