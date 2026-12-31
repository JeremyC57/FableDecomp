// Behaviour test for 0x0057CB7E CTCHeroStats::ProcessDrunkenness(): links the row's object. Sobering per frame: 1 (pints_per_hour) * TimeStep * 24 / ConstantFPS; the reservoir drains
// by rate / ConstantFPS; the vomit frame is (min + random) seconds from now. The deed handle is reset before it is handed on (retail passes -1).
#include <stdio.h>
#include <string.h>
#include <math.h>
#pragma comment(linker, "/alternatename:?ConstantFPS@CMainGameComponent@@1JA=_g_fps")
#pragma comment(linker, "/alternatename:?GFRandom@@YIKKPAK@Z=@Random@8")
#pragma comment(linker, "/alternatename:?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ=@GetDefs@4")
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=@GetFrame@0")
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QBEABVCPlayer@@XZ=@GetPlayer@4")
#pragma comment(linker, "/alternatename:?GetMaxDrunkenness@CTCHeroStats@@QBEMXZ=@GetMax@4")
#pragma comment(linker, "/alternatename:?GetPControlledCreature@CPlayer@@QBEPAVCThingPlayerCreature@@XZ=@GetHero@4")
#pragma comment(linker, "/alternatename:?GetPWorldSeed@CTCBase@@IBEPAKXZ=@GetSeed@4")
#pragma comment(linker, "/alternatename:?GetWorld@CTCBase@@IBEAAVCWorld@@XZ=@GetWorld@4")
#pragma comment(linker, "/alternatename:?PeekPlayerManager@CTCBase@@IBEABVCPlayerManager@@XZ=@GetPlayers@4")
#pragma comment(linker, "/alternatename:?PeekWorld@CTCBase@@IBEABVCWorld@@XZ=@GetWorld@4")
#pragma comment(linker, "/alternatename:?RemoveDeedStillSearchingForWitnesses@CTCHeroOpinionDeedLog@@QAEXJ@Z=@RemoveDeed@12")
#pragma comment(linker, "/alternatename:?Vomit@CTCHeroStats@@QAEXXZ=@Vomit@4")
#pragma comment(linker, "/alternatename:?test@?$bitset@$0BBC@@std@@QBE_NI@Z=@HasBit@12")
#pragma comment(linker, "/alternatename:@DrinkRow@4=?ProcessDrunkenness@CTCHeroStats@@QAEXXZ")

struct Stats { void* vft; void* thing; char pad08[0x194]; float drunk, beer, a, b; long vomitAt, deed, vomitEnd; };
extern "C" void __fastcall DrinkRow(Stats* self);
extern "C" long g_fps = 25;
static int g_bad, g_vomits, g_removed; static long g_frame, g_removedHandle; static bool g_movie, g_hasLog; static unsigned long g_range, g_seed;
static Stats g_s; static char g_hero[0x60], g_defs[0xE0], g_hs[0xB0], g_time[0x20], g_worldBytes[0x40]; static void* g_vt[400]; static void* g_script[1] = { g_vt }; static bool g_heroThere; static int g_log, g_player, g_players; static long g_map[2][2];
#define WANT(x) do { if (!(x)) { ++g_bad; printf("line %d: %s\n", __LINE__, #x); } } while (0)
static bool Near(float a, float b) { return fabs(a - b) < 1e-4f; }
extern "C" {
bool __fastcall HasBit(void* bits, int, unsigned long n) { WANT(bits == g_hero + 0x20 && n == 0x51); return g_hasLog; }
void* __fastcall GetWorld(Stats* s) { WANT(s == &g_s); return g_worldBytes; }
void* __fastcall GetDefs(Stats* s) { WANT(s == &g_s); return g_defs; }
void __fastcall RemoveDeed(void* log, int, long handle) { WANT(log == &g_log); ++g_removed; g_removedHandle = handle; }
void* __fastcall GetHero(void* p) { WANT(p == &g_player); return g_heroThere ? g_hero : 0; }
void* __fastcall GetPlayer(void* p) { WANT(p == &g_players); return &g_player; }
void* __fastcall GetPlayers(Stats* s) { WANT(s == &g_s); return &g_players; }
void __fastcall Vomit(Stats* s) { WANT(s == &g_s); ++g_vomits; }
long __fastcall GetFrame() { return g_frame; }
unsigned long __fastcall Random(unsigned long range, unsigned long* seed) { WANT(seed == &g_seed); g_range = range; return 2; }
unsigned long* __fastcall GetSeed(Stats* s) { WANT(s == &g_s); return &g_seed; }
float __fastcall GetMax(Stats* s) { WANT(s == &g_s); return 100.0f; }
}
static bool __fastcall InMovie(void* s) { WANT(s == g_script); return g_movie; }
static void __fastcall Wrong(void*) { ++g_bad; }
static void Set(float drunk, float beer, long vomitAt, long deed, long vomitEnd, long frame)
{
    memset(&g_s, 0, sizeof g_s); g_s.drunk = drunk; g_s.beer = beer; g_s.vomitAt = vomitAt; g_s.deed = deed; g_s.vomitEnd = vomitEnd; g_frame = frame; g_vomits = g_removed = 0; g_range = 0; g_movie = false; g_heroThere = g_hasLog = true;
}
int main()
{
    for (int i = 0; i < 400; ++i) g_vt[i] = (void*)Wrong; g_vt[395] = (void*)InMovie;
    *(void**)(g_worldBytes + 0x1C) = g_time; *(void**)(g_worldBytes + 0x38) = g_script; *(float*)(g_time + 0x10) = 2.0f;
    *(void**)(g_defs + 0xDC) = g_hs; *(long*)(g_hs + 0x94) = 5; *(long*)(g_hs + 0x98) = 9; *(float*)(g_hs + 0x9C) = 75.0f; *(float*)(g_hs + 0xA8) = 100.0f;
    g_map[0][0] = 0x10; g_map[0][1] = 0; g_map[1][0] = 0x51; g_map[1][1] = (long)&g_log; *(void**)(g_hero + 0x44) = g_map; *(void**)(g_hero + 0x48) = g_map + 2;
    Set(50, 0, -1, -1, 0, 1000); DrinkRow(&g_s); WANT(Near(g_s.drunk, 50 - 1.92f) && g_s.vomitAt == -1 && !g_vomits && !g_removed);        // 1 * 2 * 24 / 25
    g_fps = 50; Set(50, 0, -1, -1, 0, 1000); DrinkRow(&g_s); WANT(Near(g_s.drunk, 50 - 0.96f)); g_fps = 25;
    Set(50, 10, -1, -1, 0, 1000); DrinkRow(&g_s); WANT(Near(g_s.drunk, 50 - 1.92f + 4) && Near(g_s.beer, 6));                                // drain 100 / 25
    Set(50, 3, -1, -1, 0, 1000); DrinkRow(&g_s); WANT(Near(g_s.drunk, 50 - 1.92f + 3) && g_s.beer == 0);                                     // less left than one drain
    Set(150, 0, -1, -1, 0, 1000); DrinkRow(&g_s); WANT(g_range == 5 && g_s.vomitAt == 1000 + (5 + 2) * 25 && !g_vomits);
    Set(150, 0, -1, 8, 2000, 1000); DrinkRow(&g_s); WANT(g_range == 0 && g_s.vomitAt == -1 && Near(g_s.drunk, 150 - 1.92f - 3) && g_s.deed == 8 && !g_removed);   // vomiting: 75 / 25 more
    Set(50, 0, 999, -1, 0, 1000); DrinkRow(&g_s); WANT(g_vomits == 1); Set(50, 0, 1000, -1, 0, 1000); DrinkRow(&g_s); WANT(g_vomits == 0);
    Set(1, 0, -1, -1, 0, 1000); DrinkRow(&g_s); WANT(g_s.drunk == 0);
    Set(50, 0, -1, 8, 900, 1000); DrinkRow(&g_s); WANT(g_s.deed == -1 && g_s.vomitEnd == 0 && g_removed == 1 && g_removedHandle == -1);
    Set(50, 0, -1, 8, 900, 1000); g_hasLog = false; DrinkRow(&g_s); WANT(g_s.deed == -1 && !g_removed);
    Set(50, 0, -1, 8, 900, 1000); g_heroThere = false; DrinkRow(&g_s); WANT(g_s.deed == -1 && !g_removed);
    Set(50, 10, 5, 8, 900, 1000); g_movie = true; DrinkRow(&g_s); WANT(g_s.drunk == 50 && g_s.beer == 10 && g_s.deed == 8 && !g_vomits);
    printf(g_bad ? "0057cb7e_TEST FAIL\n" : "0057cb7e_TEST PASS\n");
    return g_bad ? 1 : 0;
}
