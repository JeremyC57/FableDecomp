// Links the row's object: NScript::CV_TalentlessBardScript::Init(). The six flags and the counter are cleared, the wander timer gets the global definition's reset time, eleven of the twelve quests get their name and text tag, the list of songs
// gets twelve entries that are not available; the thread is asked before every entry and after the last one, and the function leaves when it ends. The timer's owner, CCharString, the growth of the list and the question are bound here.
// malloc and free of this program: every block is written down, a wrong free is counted
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Block { char* at; size_t size; bool live; };
static Block g_blocks[8192]; static int g_count = 0, g_wrong = 0; static double g_room[65536], g_first[65536]; static size_t g_used = 0, g_first_used = 0; static bool g_on = false;
extern "C" void* __cdecl malloc(size_t size)
{
    if (!g_on) { char* p = (char*)g_first + g_first_used; g_first_used += (size + 15) & ~15u; return p; }   // the C library's own, before the first NewHeap
    char* at = (char*)g_room + g_used; g_used += (size + 31) & ~15u; std::memset(at, 0xCD, size);
    Block b = { at, size, true }; g_blocks[g_count++] = b; return at;
}
extern "C" void __cdecl free(void* p)
{
    int i; if (!p || !g_on) return; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) { g_blocks[i].live = false; std::memset(p, 0xDD, g_blocks[i].size); return; }
    ++g_wrong;
}
static int Live() { int i, n = 0; for (i = 0; i < g_count; ++i) n += g_blocks[i].live; return n; }
static size_t SizeOf(const void* p) { int i; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) return g_blocks[i].size; return 0; }
static void NewHeap() { if (!g_on) std::setvbuf(stdout, 0, _IONBF, 0); g_on = true; g_count = g_wrong = 0; g_used = 0; }
struct Quest { const char *Name, *Tag; }; struct Songs { unsigned char *first, *last, *end; };
static unsigned char g_mem[0x100], g_want[0x100]; static unsigned char* const g_self = g_mem + 8; static int g_asked = 0, g_stop = 0, g_timers = 0, g_grown = 0; static unsigned long g_def[0x800 / 4];
extern "C" { extern const unsigned long* ScriptDef; const unsigned long* ScriptDef = g_def; extern void* Game; }
static void __fastcall Wrong(void*, int) { CHECK(!"table entry"); std::exit(1); } static void __fastcall SetTimer(void* self, int, long timer, long time) { ++g_timers; CHECK(self == &Game && timer == 0x1234567 && time == 4321); }
static void* g_table[0x60]; void* Game = g_table; extern "C" void** GameAt; void** GameAt = &Game;
extern "C" const char** __fastcall SetText(const char** self, int, const char* text) { *self = text; return self; }
extern "C" int __fastcall Terminating(void* self, int) { CHECK(self == g_self); return 0x5500 | (++g_asked > g_stop ? 1 : 0); }
extern "C" void __fastcall Fill(Songs* self, int, unsigned char* at, unsigned long n, const unsigned char* value) { ++g_grown; CHECK((void*)self == g_self + 0xD4 && at == self->last && *value == 0); unsigned long had = self->last - self->first; unsigned char* p = (unsigned char*)malloc(had + n + 1); std::memcpy(p, self->first, had); std::memset(p + had, 0x99, n + 1); free(self->first); self->first = p; self->last = p + had + n; self->end = self->last + 1; }
extern "C" void __fastcall Row(void* self, int);
#pragma comment(linker, "/alternatename:@Row@8=?Init@CV_TalentlessBardScript@NScript@@UAEXXZ")
#pragma comment(linker, "/alternatename:?pGlobalScriptDef@@3V?$CDefPointer@$$CBVCScriptDef@@@@A=_ScriptDef")
#pragma comment(linker, "/alternatename:?pDSTGame@@3PAVCGameScriptInterfaceBase@@A=_GameAt")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@PBD@Z=@SetText@12")
#pragma comment(linker, "/alternatename:?IsActiveThreadTerminating@CScriptBase@@QAE_NXZ=@Terminating@8")
#pragma comment(linker, "/alternatename:?_M_fill_insert@?$vector@_NV?$allocator@_N@std@@@std@@QAEXPA_NIAB_N@Z=@Fill@20")
int main()
{
    static const Quest quests[12] = { { "Q_Arena", "TEXT_QST_163_QUEST_ARENA" }, { "Q_BanditCamp", "TEXT_QST_163_QUEST_BANDIT_CAMP" }, { "Q_OpeningGraveyardSecretPassage", "TEXT_QST_163_QUEST_GRAVEYARD" }, { "Q_EndGameBossBattle", "TEXT_QST_163_QUEST_JACK" }, { "kept", "kept" }, { "Q_OrchardFarmRaidGood", "TEXT_QST_163_QUEST_ORCHARD_FARM_GOOD" }, { "Q_OrchardFarmRaidEvil", "TEXT_QST_163_QUEST_ORCHARD_FARM_EVIL" }, { "Q_PrisonEscapeRescueMother", "TEXT_QST_163_QUEST_PRISON" }, { "Q_TraderEscort", "TEXT_QST_163_QUEST_DARKWOOD_TRADERS" }, { "Q_WaspBoss", "TEXT_QST_163_QUEST_WASP_BOSS" }, { "Q_WhiteBalverineKnotholeGlade", "TEXT_QST_163_QUEST_WHITE_BALV" }, { "Q_WizardBattle", "TEXT_QST_163_QUEST_WIZARD_BATTLE" } };
    int had, i; for (i = 0; i < 0x60; ++i) g_table[i] = (void*)Wrong; g_table[0x164 / 4] = (void*)SetTimer; g_def[0x7C8 / 4] = 4321;
    for (had = 0; had < 16; ++had) for (g_stop = 0; g_stop < 15; ++g_stop) {
        NewHeap(); std::memset(g_mem, 0x5A, sizeof(g_mem)); g_asked = g_timers = g_grown = 0; *(long*)(g_self + 0x64) = 0x1234567; Quest* q = (Quest*)(g_self + 0x74); for (i = 0; i < 12; ++i) q[i] = quests[4]; Songs* s = (Songs*)(g_self + 0xD4); s->first = had ? (unsigned char*)malloc(had) : 0; s->last = s->end = s->first + had; if (had) std::memset(s->first, 0x77, had); std::memcpy(g_want, g_mem, sizeof(g_mem));
        Row(g_self, 0); unsigned char* e = g_want + 8; e[0x61] = e[0x62] = e[0x60] = e[0x49] = e[0x50] = e[0x48] = 0; std::memset(e + 0x4C, 0, 4); std::memcpy(e + 0xD4, s, 12); std::memcpy(e + 0x74, q, sizeof(quests)); CHECK(std::memcmp(g_mem, g_want, sizeof(g_mem)) == 0);
        for (i = 0; i < 12; ++i) CHECK(std::strcmp(q[i].Name, quests[i].Name) == 0 && std::strcmp(q[i].Tag, quests[i].Tag) == 0); CHECK(g_timers == 1 && s->last - s->first == 12 && g_asked == (g_stop < 13 ? g_stop + 1 : 13) && g_wrong == 0 && Live() == 1);
        for (i = 0; i < 12; ++i) CHECK(s->first[i] == (i < g_stop ? 0 : i < had ? 0x77 : 0x99));
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00ed83c0_TEST PASS\n");
    return 0;
}
