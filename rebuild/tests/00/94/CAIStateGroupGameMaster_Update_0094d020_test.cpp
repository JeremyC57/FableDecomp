// Behaviour test for 0x0094D020: CAIStateGroup_GameMaster::Update() -- takes the work building as the pub, walks to the seat, joins the game of the table, then runs the table until this creature
// It links the row's own object. Expected from the code of Fable.exe: each way out of the function: no tavern, no seat, no table, no village; then one round for the hero, the mode of the game and what the creature does next, repeated while that succeeds.
// The callees are stand-ins that note their turn.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[1024];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* group);
#pragma comment(linker, "/alternatename:@Function@4=?Update@CAIStateGroup_GameMaster@@MAEXXZ")
// Pointers to things: here the pointer holds the thing itself. Temporary ones are counted, and each has to carry the right class table when it is filled.
struct Pointer { void** Table; void* Item; }; static int g_temporary; static Pointer* g_last;
extern "C" void* PointerTable[];
#pragma comment(linker, "/alternatename:_PointerTable=??_7?$CIntelligentPointer@VCThingBuilding@@@@6B@")
extern "C" void* __fastcall PointerCreated(Pointer* p) { ++g_temporary; g_last = p; p->Table = 0; p->Item = 0; return p; }
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@PointerCreated@4")
extern "C" void __fastcall PointerDestroyed(Pointer* p) { --g_temporary; CHECK(p == g_last); p->Item = (void*)0xDDDDDDDD; }
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@PointerDestroyed@4")
extern "C" void* __fastcall GetPItem(const Pointer* p) { return p->Item; }
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetPItem@4")
extern "C" void __fastcall SetPItem(Pointer* p, void*, void* item) { if (p == g_last && g_temporary) CHECK(p->Table == PointerTable); p->Item = item; }
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetPItem@12")
// A thing: the bits of its components at +0x20, the sorted list of them at +0x44, the flag of the dead at +0x91.
struct Entry { long type; void* component; };
struct Thing { char Head[0x20]; unsigned long Bits[9]; Entry* First; Entry* Last; char Rest[0x400 - 0x4C]; Entry Entries[8]; };
static void Clear(Thing& thing) { memset(&thing, 0, sizeof thing); thing.First = thing.Last = thing.Entries; }
static void Add(Thing& thing, long type, void* component) { thing.Bits[type >> 5] |= 1UL << (type & 31); Entry* e = thing.Last++; for (; e > thing.First && e[-1].type > type; --e) *e = e[-1]; e->type = type; e->component = component; }
static void Kill(Thing& thing) { At<char>(&thing, 0x91) |= 1; }
static void __fastcall Wrong(void*) { CHECK(false); }
static char g_group[0xB0], g_brain[0x20], g_game[0x40], g_master[0x10], g_member[4], g_modes[4], g_followed[4], g_region[4], g_manager[4], g_player[4];
static Thing g_creature, g_building, g_board, g_hero; static bool g_seat, g_walk, g_village, g_follows, g_followsRegion; static int g_again; static void* g_heroThing; static void* g_target; static long g_frame;
static bool __fastcall GetSeat(void* group) { Log("seat"); CHECK(group == g_group); return g_seat; }
static bool __fastcall ChooseAction(void* group) { Log("choose"); CHECK(group == g_group); return g_again-- > 0; }
extern "C" bool __fastcall OfferPlayerAGame(void* group) { Log("offer"); CHECK(group == g_group); return g_again-- > 0; }
#pragma comment(linker, "/alternatename:?OfferPlayerAGame@CAIStateGroup_GameMaster@@IAE_NXZ=@OfferPlayerAGame@4")
extern "C" void __fastcall Terminate(void* group) { Log("end"); CHECK(group == g_group); }
#pragma comment(linker, "/alternatename:?Terminate@CAIStateGroupBase@@QAEXXZ=@Terminate@4")
extern "C" int __fastcall DoNothing(void* group) { Log("nothing"); CHECK(group == g_group); return 0; }
#pragma comment(linker, "/alternatename:?AIAction_DoNothing@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@XZ=@DoNothing@4")
extern "C" bool __fastcall WalkToSeat(void* group, void*, bool run) { Log("walk"); CHECK(group == g_group && !run); return g_walk; }
#pragma comment(linker, "/alternatename:?WalktoSeatAndSit@CAIStateGroup_GoToPub@@IAE_N_N@Z=@WalkToSeat@12")
extern "C" void __fastcall RegisterGameMaster(void* game, void*, void* creature) { Log("register"); CHECK(game == g_game && creature == &g_creature); }
#pragma comment(linker, "/alternatename:?RegisterGameMaster@CTCTavernGame@@QAEXPAVCThingAICreature@@@Z=@RegisterGameMaster@12")
extern "C" void* __fastcall GetVillage(void* member) { Log("village"); CHECK(member == g_member); return g_village ? g_player : 0; }
#pragma comment(linker, "/alternatename:?GetPVillage@CTCVillageMember@@QBEPAVCTCVillage@@XZ=@GetVillage@4")
extern "C" void* __fastcall GetPlayerManager(void* group) { CHECK(group == g_group); return g_manager; }
#pragma comment(linker, "/alternatename:?GetPlayerManager@CAIStateGroupBase@@IBEAAVCPlayerManager@@XZ=@GetPlayerManager@4")
extern "C" void* __fastcall GetMainPlayer(void* manager) { CHECK(manager == g_manager); return g_player; }
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ=@GetMainPlayer@4")
extern "C" void* __fastcall GetHero(void* player) { Log("hero"); CHECK(player == g_player); return g_heroThing; }
#pragma comment(linker, "/alternatename:?GetPControlledCreature@CPlayer@@QBEPAVCThingPlayerCreature@@XZ=@GetHero@4")
extern "C" bool __fastcall IsFollower(void* followed, void*, const void* thing) { Log("follower?"); CHECK(followed == g_followed && thing == &g_creature); return g_follows; }
#pragma comment(linker, "/alternatename:?IsFollower@CTCFollowed@@QBE_NPBVCThing@@@Z=@IsFollower@12")
extern "C" bool __fastcall IsRegionFollower(void* follower, void*, const void* thing) { Log("region?"); CHECK(follower == g_region && thing == &g_creature); return g_followsRegion; }
#pragma comment(linker, "/alternatename:?IsRegionFollower@CTCRegionFollower@@QBE_NPBVCThing@@@Z=@IsRegionFollower@12")
extern "C" bool __fastcall AddMode(void* modes, void*, unsigned long mode) { Log("mode+"); CHECK(modes == g_modes && mode == 0x2D); return true; }
#pragma comment(linker, "/alternatename:?AddMode@CTCCreatureModeManager@@QAE_NK@Z=@AddMode@12")
extern "C" void __fastcall RemoveMode(void* modes, void*, unsigned long mode) { Log("mode-"); CHECK(modes == g_modes && mode == 0x2D); }
#pragma comment(linker, "/alternatename:?RemoveMode@CTCCreatureModeManager@@QAEXK@Z=@RemoveMode@12")
extern "C" long __cdecl GetFrame() { return g_frame; }
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=_GetFrame")
static void* g_table[16]; static void* g_heroTable[40]; static void* g_targeting[1] = { g_heroTable };
static void* __fastcall GetTarget(void* targeting) { Log("target"); CHECK(targeting == g_targeting); return g_target; }
enum { NOBUILDING = 1, DEADBUILDING = 2, NOPOINT = 4, STANDING = 8, NOTABLE = 0x10, NOMEMBER = 0x20, NOHERO = 0x40, PLAYING = 0x80, HANDSOFF = 0x100, DUE = 0x200, FOLLOWED = 0x400, REGION = 0x800 };
static void Run(int line, int how, const char* want, int again = 0)
{
    memset(g_group, 0, sizeof g_group); At<void*>(g_group, 0) = g_table; At<void*>(g_group, 4) = g_brain; At<void*>(g_brain, 0x18) = &g_creature; g_again = again;
    Clear(g_creature); Clear(g_building); Clear(g_board); Clear(g_hero); g_heroThing = how & NOHERO ? 0 : &g_hero; if (how & DEADBUILDING) Kill(g_building);
    At<Pointer>(&g_creature, 0x170).Item = how & NOBUILDING ? 0 : &g_building; At<Pointer>(g_group, 0x24).Item = how & NOTABLE ? 0 : &g_board; At<long>(g_group, 0x64) = how & NOPOINT ? -1 : 3; At<bool>(g_group, 0x70) = !(how & STANDING);
    Add(g_board, 0xCF, g_game); memset(g_game, 0, sizeof g_game); At<bool>(g_game, 0x20) = (how & PLAYING) != 0; At<bool>(g_group, 0xA0) = (how & HANDSOFF) != 0; At<long>(g_group, 0xA8) = 50; g_frame = how & DUE ? 51 : 50;
    Add(g_creature, 0xD2, g_master); Add(g_creature, 0x31, g_modes); if (!(how & NOMEMBER)) Add(g_creature, 0x23, g_member); Add(g_hero, 8, g_targeting); if (how & FOLLOWED) Add(g_hero, 0xBC, g_followed); if (how & REGION) Add(g_hero, 0x7A, g_region);
    memset(g_master, 0, sizeof g_master); Function(g_group);
    if (strcmp(g_log, want)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", line, g_log, want); } g_log[0] = 0;
    CHECK(g_temporary == 0 && At<Pointer>(g_group, 0x14).Item == (how & NOBUILDING ? 0 : &g_building)); CHECK(At<void*>(g_master, 0xC) == (strstr(want, "register") ? g_game : 0));
    if (strstr(want, "mode")) CHECK(At<bool>(g_group, 0xA0) == ((how & PLAYING) != 0));
}
#define RUN(how, want) Run(__LINE__, how, want)
int main()
{
    for (int i = 0; i < 16; ++i) g_table[i] = (void*)Wrong; g_table[14] = (void*)GetSeat; g_table[15] = (void*)ChooseAction; for (int i = 0; i < 40; ++i) g_heroTable[i] = (void*)Wrong; g_heroTable[33] = (void*)GetTarget;
    g_seat = g_walk = g_village = true;
    RUN(NOBUILDING, "end "); RUN(DEADBUILDING, "end "); RUN(0, "village hero choose end ");
    RUN(NOPOINT, "seat village hero choose end "); g_seat = false; RUN(NOPOINT, "seat nothing end "); RUN(0, "village hero choose end ");
    RUN(STANDING, "walk register village hero choose end "); RUN(STANDING | NOTABLE, "walk end "); g_walk = false; RUN(STANDING, "walk end "); g_walk = true;
    RUN(NOMEMBER, "end "); g_village = false; RUN(0, "village end "); g_village = true; RUN(NOTABLE, "village hero end "); RUN(NOHERO, "village hero choose end ");
    RUN(FOLLOWED | REGION, "village hero follower? region? choose end "); g_follows = true; RUN(FOLLOWED | REGION, "village hero follower? end "); RUN(REGION, "village hero region? choose end ");
    g_follows = false; g_followsRegion = true; RUN(FOLLOWED | REGION, "village hero follower? region? end "); RUN(FOLLOWED, "village hero follower? choose end ");
    RUN(PLAYING, "village hero mode+ choose end "); RUN(PLAYING | HANDSOFF, "village hero choose end "); RUN(HANDSOFF, "village hero mode- choose end "); RUN(PLAYING | HANDSOFF | DUE, "village hero choose end ");
    RUN(DUE, "village hero hero target choose end "); RUN(DUE | NOHERO, "village hero hero end "); g_target = &g_creature; RUN(DUE, "village hero hero target offer end "); RUN(0, "village hero choose end ");
    Run(__LINE__, DUE, "village hero hero target offer hero hero target offer hero hero target offer end ", 2); Run(__LINE__, PLAYING, "village hero mode+ choose hero choose end ", 1);
    printf(g_fails ? "0094d020_TEST FAIL\n" : "0094d020_TEST PASS\n");
    return g_fails ? 1 : 0;
}
