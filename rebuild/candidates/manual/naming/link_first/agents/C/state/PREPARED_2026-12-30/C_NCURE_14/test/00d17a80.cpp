// Links the row's object: CQ_BountyHuntScript::WatchForBoasts(). Every frame the boasts made are asked for; 15 switches the time limit on (once, with a thread of its own for the quest information), 16 the decapitation (once); with the time limit
// on and the timer at its end the shared data's flag is set once. The game interface, the things, the strings and the
// thread's end question are the test's: every call is written down as text and answered by chance, the thread ends at each question in turn. The same story told by the test (Told) must give the same text, and no string or thing may be
// left over.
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
struct Text { const char* Chars; };                                                    // a CCharString
struct Info { long Refs; void (__fastcall* Gone)(void*); void* Object; bool Shared, Deleted; };  // the count block of a thing's object
struct Thing { const void* Table; struct Body* Object; Info* Count; };                 // a CScriptThing
struct Body { void* const* Table; Body* Self; Info* None; float Pos[3]; };              // the object behind it; its own Self makes both answer the same way
struct Things { Thing *first, *last, *end; };
enum { BODIES = 24, INFOS = 512, LOG = 60000 };
static Body g_bodies[BODIES]; static Info g_infos[INFOS]; static int g_info = 0, g_gone_things = 0, g_texts = 0, g_ends = 0, g_end_at = 0, g_log = 0, g_found[8], g_word = 0; static char g_logs[2][LOG], *g_out = g_logs[0], g_words[256][200]; static bool g_model = false; static unsigned long g_random = 1;
static void Say(const char* form, ...) { if (g_log > LOG - 600) { CHECK(!"log too long"); return; } va_list v; va_start(v, form); g_log += std::vsprintf(g_out + g_log, form, v); va_end(v); g_out[g_log++] = '\n'; g_out[g_log] = 0; }
static int Any(int n) { g_random = g_random * 1103515245 + 12345; return (int)((g_random >> 16) % (unsigned)n); }
static long Reply(const char* name);                                                    // the test's answers, the same ones in both tellings
static bool End() { return ++g_ends >= g_end_at; }                                      // IsActiveThreadTerminating: from the wanted question on
static int g_me = 0; static float* g_vector = 0;                                       // for Reply: the thing asked, the place to fill
static int Id(const Thing* t) { return t->Object ? (int)(t->Object->Self - g_bodies) : -1; }
static void __fastcall BodyGone(void* object) { CHECK(object >= g_bodies && object < g_bodies + BODIES); ++g_gone_things; }
static void Make(Thing* to, int id);
static void Drop(const Thing* t) { Info* c = t->Count; if (c) { CHECK(!c->Deleted && c->Refs > 0); if (--c->Refs == 0) { c->Gone(c->Object); c->Deleted = true; } } }
static void DropText(const Text* t) { CHECK(t->Chars != 0); --g_texts; }
static void PutText(Text* to, const char* chars) { if (chars < g_words[0] || chars >= g_words[256]) to->Chars = chars; else { char* w = g_words[g_word++ % 256]; std::strcpy(w, chars); to->Chars = w; } ++g_texts; }
static const char* Join(const char* a, const char* b) { char* w = g_words[g_word++ % 256]; CHECK(std::strlen(a) + std::strlen(b) < 200); std::strcpy(w, a); std::strcat(w, b); return w; }
static void PutThings(Things* to, int n);
static void* const* ThingTable();
static void Make(Thing* to, int id)
{
    to->Table = ThingTable(); to->Object = id < 0 ? 0 : &g_bodies[id]; to->Count = 0; if (id < 0) return; CHECK(g_info < INFOS); Info* c = &g_infos[g_info++ % INFOS]; c->Shared = !g_model && g_info % 3 == 0; c->Refs = 1 + c->Shared; c->Gone = BodyGone; c->Object = to->Object; c->Deleted = false; to->Count = c;
}
struct Game { void* const* Table; }; extern Game g_game;
static void NewScriptFrame() { Say("NewScriptFrame()"); (void)Reply("NewScriptFrame"); }
static void __fastcall sNewScriptFrame(void* self, int) { CHECK(self == &g_game); NewScriptFrame(); }
static long GetTimer(long a0) { Say("GetTimer(%ld)", a0); return Reply("GetTimer"); }
static long __fastcall sGetTimer(void* self, int, long a0) { CHECK(self == &g_game); long r = GetTimer(a0); return r; }
static void __fastcall Wrong(void*, int) { CHECK(!"table entry"); std::exit(1); }
static void* g_thing_table[79];
static void* g_game_table[900];
Game g_game = { g_game_table }; static void* const* ThingTable() { return g_thing_table; }
static Thing* __fastcall EndThing(Thing* self, int, unsigned int flags) { CHECK(flags == 0); Drop(self); self->Object = 0; self->Count = 0; return self; }
static void More();
static void Tables() { int i; for (i = 0; i < 79; ++i) g_thing_table[i] = (void*)Wrong; g_thing_table[0] = (void*)EndThing; for (i = 0; i < 900; ++i) g_game_table[i] = (void*)Wrong; g_game_table[7] = (void*)sNewScriptFrame; g_game_table[90] = (void*)sGetTimer; for (i = 0; i < BODIES; ++i) { g_bodies[i].Table = g_thing_table; g_bodies[i].Self = &g_bodies[i]; g_bodies[i].Pos[0] = (float)i; g_bodies[i].Pos[1] = i * 2.0f; g_bodies[i].Pos[2] = i + 0.5f; } More(); }
static void PutThings(Things* to, int n) { int i; CHECK(to->first == 0 && n <= 8); if (n) { to->first = (Thing*)malloc(n * sizeof(Thing)); to->last = to->end = to->first + n; for (i = 0; i < n; ++i) Make(&to->first[i], g_found[i]); } }
static void Begin(bool model, int end_at, unsigned long seed) { NewHeap(); g_model = model; g_out = g_logs[model]; g_out[0] = 0; g_log = g_ends = g_info = g_gone_things = g_texts = 0; g_end_at = end_at; g_random = seed; }
static void Same() { int i, gone = 0; CHECK(g_texts == 0); CHECK(Live() == 0 && g_wrong == 0); for (i = 0; i < g_info; ++i) { CHECK(g_infos[i].Shared ? g_infos[i].Refs == 1 && !g_infos[i].Deleted : g_infos[i].Refs == 0 && g_infos[i].Deleted); gone += g_infos[i].Deleted; } CHECK(gone == g_gone_things); }   // after the row: nothing is left alive
static void Compare() { CHECK(std::strcmp(g_logs[0], g_logs[1]) == 0); static bool told = false; if (!told && std::strcmp(g_logs[0], g_logs[1])) { told = true; std::printf("--- row\n%.900s\n--- test\n%.900s\n", g_logs[0], g_logs[1]); } }
extern "C" bool __fastcall ThreadEnds(void*, int) { return End(); }
extern "C" Text* __fastcall TextMake(Text* self, int, const char* chars, long length) { CHECK(length == -1); PutText(self, chars); return self; }
extern "C" Text* __fastcall TextEmpty(Text* self, int) { PutText(self, ""); return self; }
extern "C" void __fastcall TextGone(Text* self, int) { DropText(self); }
extern "C" const Text* __fastcall TextSet(Text* self, int, const Text* other) { DropText(self); PutText(self, other->Chars); return self; }
void __cdecl operator delete(void* p) { CHECK(p >= g_infos && p < g_infos + INFOS && ((Info*)p)->Refs == 0 && !((Info*)p)->Deleted); ((Info*)p)->Deleted = true; }
extern "C" Game* DstGame = &g_game;
#pragma comment(linker, "/alternatename:?IsActiveThreadTerminating@CScriptBase@@QAE_NXZ=@ThreadEnds@8")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@TextMake@16")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@TextEmpty@8")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@TextGone@8")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@TextSet@12")
#pragma comment(linker, "/alternatename:?pDSTGame@@3PAVCGameScriptInterfaceBase@@A=_DstGame")
#define IS(s) (std::strcmp(name, s) == 0)
struct Script { unsigned long a[16]; Game* TheGame; unsigned char* Data; unsigned long b[12]; bool Time, Cut; unsigned char c[6]; long Timer; unsigned long After; }; static Script g_script; static unsigned char g_data[0x100]; static bool g_time = false, g_cut = false, g_over = false;
struct Boast { long Number; Text Name; }; struct Boasts { Boast *first, *last, *end; }; static long g_boasts[8];
static int AskBoasts() { Say("MsgOnBoastsMade()"); int i, n = Any(4); for (i = 0; i < n; ++i) g_boasts[i] = 14 + Any(4); return n; }
static bool __fastcall Boasted(void* self, int, Boasts* to) { CHECK(self == &g_game && to->first == 0 && to->last == 0 && to->end == 0); int i, n = AskBoasts(); if (n) { to->first = (Boast*)malloc(n * 8); to->last = to->end = to->first + n; for (i = 0; i < n; ++i) { to->first[i].Number = g_boasts[i]; PutText(&to->first[i].Name, "boast"); } } return n != 0; }
static void More() { g_game_table[34] = (void*)Boasted; }
struct Func { const void* Table; unsigned long a[12]; const void* What; Script* Class; }; static Func g_func;
void* __cdecl operator new(unsigned int n) { CHECK(n == sizeof(Func)); return &g_func; }
extern "C" const void* const FuncTable[]; extern "C" void __fastcall Conditions() { }
extern "C" Func* __fastcall FuncMake(Func* self, int, const Text* name, unsigned long id) { CHECK(self == &g_func && id == 0); Say("new function %s", name->Chars); return self; }
extern "C" void __fastcall AddFunc(Script* self, int, Func* func, const Text* text) { CHECK(self == &g_script && func == &g_func && func->Table == FuncTable && func->What == (const void*)Conditions && func->Class == self && text->Chars[0] == 0); Say("added"); }
#pragma comment(linker, "/alternatename:_FuncTable=??_7?$CSpawnedFunc@VCQ_BountyHuntScript@NScript@@@@6B@")
#pragma comment(linker, "/alternatename:?WatchForQuestInfoDisplayConditions@CQ_BountyHuntScript@NScript@@QAEXXZ=@Conditions@0")
#pragma comment(linker, "/alternatename:??0CSpawnedFuncBase@@QAE@ABVCCharString@@K@Z=@FuncMake@16")
#pragma comment(linker, "/alternatename:?AddSpawnedFunction@CScriptBase@@QAEXPAVCSpawnedFuncBase@@ABVCCharString@@@Z=@AddFunc@16")
extern "C" void __fastcall Row(Script* self, int);
#pragma comment(linker, "/alternatename:@Row@8=?WatchForBoasts@CQ_BountyHuntScript@NScript@@QAEXXZ")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:?OnInterrupted@CSpawnedFuncBase@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?OnPredicateFail@CSpawnedFuncBase@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?Restart@CSuspendableProcessMicrothread@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?SuspendSuspendableProcess@CSuspendableProcessMicrothread@@UAE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?RunSuspendableProcess@CSuspendableProcessMicrothread@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:??1CSpawnedFuncBase@@UAE@XZ=_Never")
static long Reply(const char* name) { if (IS("GetTimer")) return Any(4) - 1; return 0; }
static void Told()
{
    int i; g_time = g_cut = g_over = false; while (!End()) {
        int n = AskBoasts(); for (i = 0; i < n; ++i) {
            if (End()) return; if (g_boasts[i] == 15 && !g_time) { if (End()) return; g_time = true; Say("new function WatchForQuestInfoDisplayConditions"); Say("added"); } if (g_boasts[i] == 16 && !g_cut) { if (End()) return; g_cut = true; }
            if (g_time && GetTimer(77) <= 0 && !g_over) { if (End()) return; g_over = true; }
        }
        if (End()) return; NewScriptFrame();
    }
}
static void Real() { std::memset(&g_script, 0x5A, sizeof(g_script)); std::memset(g_data, 0, sizeof(g_data)); g_script.TheGame = &g_game; g_script.Data = g_data; g_script.Time = g_script.Cut = false; g_script.Timer = 77; Row(&g_script, 0); }
int main()
{
    int end_at; unsigned long seed; Tables(); for (seed = 1; seed <= 80; ++seed) for (end_at = 1; end_at < 40 && g_bad == 0; ++end_at) { Begin(false, end_at, seed); Real(); Same(); Begin(true, end_at, seed); Told(); Compare(); CHECK(g_script.Time == g_time && g_script.Cut == g_cut && (g_data[0xDA] != 0) == g_over && g_script.c[0] == 0x5A && g_script.After == 0x5A5A5A5A); }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00d17a80_TEST PASS\n");
    return 0;
}
