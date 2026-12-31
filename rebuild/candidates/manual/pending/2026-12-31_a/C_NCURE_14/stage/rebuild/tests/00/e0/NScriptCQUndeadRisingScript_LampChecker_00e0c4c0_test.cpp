// Links the row's object: CQ_UndeadRisingScript::LampChecker(). Waits until the graveyard is loaded; then for ever: until it is gone and loaded again, make the light at each of the eight lit lamps; as long as one could not be made, each second try
// those again while the graveyard stays loaded. The game interface, the things, the strings and the
// thread's end question are the test's: every call is written down as text and answered by chance, the thread ends at each question in turn. The same story told by the test (Told) must give the same text, and no string or thing may be
// left over.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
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
static bool IsLevelLoaded(const char* a0) { Say("IsLevelLoaded(%s)", a0); return Reply("IsLevelLoaded") != 0; }
static bool __fastcall sIsLevelLoaded(void* self, int, const Text* a0) { CHECK(self == &g_game); bool r = IsLevelLoaded(a0->Chars); return r; }
static void NewScriptFrame() { Say("NewScriptFrame()"); (void)Reply("NewScriptFrame"); }
static void __fastcall sNewScriptFrame(void* self, int) { CHECK(self == &g_game); NewScriptFrame(); }
static int CreateEffect(const char* a0, const float* a1, const char* a2, float a3, bool a4, bool a5) { Say("CreateEffect(%s, (%g %g %g), %s, %g, %d, %d)", a0, a1[0], a1[1], a1[2], a2, a3, a4, a5); return (int)Reply("CreateEffect"); }
static Thing* __fastcall sCreateEffect(void* self, int, Thing* to, const Text* a0, const float* a1, const Text* a2, float a3, bool a4, bool a5) { CHECK(self == &g_game); Make(to, CreateEffect(a0->Chars, a1, a2->Chars, a3, a4, a5)); return to; }
static void Pause(float a0) { Say("Pause(%g)", a0); (void)Reply("Pause"); }
static void __fastcall sPause(void* self, int, float a0) { CHECK(self == &g_game); Pause(a0); }
static bool IsAlive(int me) { Say("IsAlive(#%d)", me); g_me = me; return Reply("IsAlive") != 0; }
static bool __fastcall sIsAlive(Thing* self, int) { bool r = IsAlive(Id(self)); return r; }
static const float* GetPos(int me) { Say("GetPos(#%d)", me); g_me = me; return (const float*)Reply("GetPos"); }
static const float* __fastcall sGetPos(Thing* self, int) { const float* r = GetPos(Id(self)); return r; }
static void __fastcall Wrong(void*, int) { CHECK(!"table entry"); std::exit(1); }
static void* g_thing_table[79];
static void* g_game_table[900];
Game g_game = { g_game_table }; static void* const* ThingTable() { return g_thing_table; }
static Thing* __fastcall EndThing(Thing* self, int, unsigned int flags) { CHECK(flags == 0); Drop(self); self->Object = 0; self->Count = 0; return self; }
static void Tables() { int i; for (i = 0; i < 79; ++i) g_thing_table[i] = (void*)Wrong; g_thing_table[0] = (void*)EndThing; for (i = 0; i < 900; ++i) g_game_table[i] = (void*)Wrong; g_thing_table[6] = (void*)sGetPos; g_thing_table[75] = (void*)sIsAlive; g_game_table[7] = (void*)sNewScriptFrame; g_game_table[11] = (void*)sIsLevelLoaded; g_game_table[100] = (void*)sCreateEffect; g_game_table[376] = (void*)sPause; for (i = 0; i < BODIES; ++i) { g_bodies[i].Table = g_thing_table; g_bodies[i].Self = &g_bodies[i]; g_bodies[i].Pos[0] = (float)i; g_bodies[i].Pos[1] = i * 2.0f; g_bodies[i].Pos[2] = i + 0.5f; } }
static void PutThings(Things* to, int n) { int i; CHECK(to->first == 0 && n <= 8); if (n) { to->first = (Thing*)malloc(n * sizeof(Thing)); to->last = to->end = to->first + n; for (i = 0; i < n; ++i) Make(&to->first[i], g_found[i]); } }
static void Begin(bool model, int end_at, unsigned long seed) {  g_model = model; g_out = g_logs[model]; g_out[0] = 0; g_log = g_ends = g_info = g_gone_things = g_texts = 0; g_end_at = end_at; g_random = seed; }
static void Same() { int i, gone = 0; CHECK(g_texts == 0); for (i = 0; i < g_info; ++i) { CHECK(g_infos[i].Shared ? g_infos[i].Refs == 1 && !g_infos[i].Deleted : g_infos[i].Refs == 0 && g_infos[i].Deleted); gone += g_infos[i].Deleted; } CHECK(gone == g_gone_things); }   // after the row: nothing is left alive
static void Compare() { CHECK(std::strcmp(g_logs[0], g_logs[1]) == 0); static bool told = false; if (!told && std::strcmp(g_logs[0], g_logs[1])) { told = true; std::printf("--- row\n%.900s\n--- test\n%.900s\n", g_logs[0], g_logs[1]); } }
extern "C" bool __fastcall ThreadEnds(void*, int) { return End(); }
extern "C" Text* __fastcall TextMake(Text* self, int, const char* chars, long length) { CHECK(length == -1); PutText(self, chars); return self; }
extern "C" void __fastcall TextGone(Text* self, int) { DropText(self); }
extern "C" void __fastcall ThingGone(Thing* self, int) { Drop(self); self->Object = 0; self->Count = 0; }
#pragma comment(linker, "/alternatename:?IsActiveThreadTerminating@CScriptBase@@QAE_NXZ=@ThreadEnds@8")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@TextMake@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@TextGone@8")
#pragma comment(linker, "/alternatename:??1CScriptThing@@UAE@XZ=@ThingGone@8")
#define IS(s) (std::strcmp(name, s) == 0)
struct Script { unsigned long a[16]; Game* TheGame; unsigned long b[4]; bool Lit[8]; long Status; Thing *first, *last, *end; }; static Script g_script; static Thing g_points[8]; static bool g_lit[8];
extern "C" void __fastcall Row(Script* self, int);
#pragma comment(linker, "/alternatename:@Row@8=?LampChecker@CQ_UndeadRisingScript@NScript@@QAEXXZ")
static long Reply(const char* name) { if (IS("IsLevelLoaded")) return Any(3) != 0; if (IS("CreateEffect")) return 9 + Any(4); if (IS("IsAlive")) return Any(3) != 0; if (IS("GetPos")) return (long)g_bodies[g_me].Pos; return 0; }
static bool There() { return IsLevelLoaded("GraveYard_2"); } static bool Wait() { NewScriptFrame(); return End(); }
static bool Light(int i) { return IsAlive(CreateEffect("GRAVEYARD_CIRCLE_LIGHT_SMALL", GetPos(16 + i), "", 0.0f, false, false)); }
static void Told()
{
    bool out[8], any; int i; while (!There()) if (Wait()) return; if (End()) return; for (i = 0; i < 8; ++i) { if (End()) return; out[i] = false; } if (End()) return;
    while (!End()) {
        while (There()) if (Wait()) return; if (End()) return; while (!There()) if (Wait()) return; if (End()) return; any = false;
        for (i = 0; i < 8; ++i) { if (End()) return; if (g_lit[i]) { if (End()) return; if (!Light(i)) { if (End()) return; out[i] = any = true; } } } if (End()) return;
        while (any && There()) { if (Wait()) return; Pause(1.0f); any = false; for (i = 0; i < 8; ++i) { if (End()) return; if (out[i]) { if (End()) return; bool made = Light(i); if (End()) return; if (made) out[i] = false; else any = true; } } if (End()) return; }
        if (End()) return; NewScriptFrame();
    }
}
static void Real() { int i; std::memset(&g_script, 0x5A, sizeof(g_script)); g_script.TheGame = &g_game; for (i = 0; i < 8; ++i) { g_script.Lit[i] = g_lit[i]; g_points[i].Table = g_thing_table; g_points[i].Object = &g_bodies[16 + i]; g_points[i].Count = 0; } g_script.first = g_points; g_script.last = g_script.end = g_points + 8; Row(&g_script, 0); }
int main()
{
    int end_at; unsigned long seed; Tables(); for (seed = 1; seed <= 60; ++seed) for (end_at = 1; end_at < 110 && g_bad == 0; ++end_at) { { int i; for (i = 0; i < 8; ++i) g_lit[i] = (seed * 37 >> i & 1) != 0; } Begin(false, end_at, seed); Real(); Same(); Begin(true, end_at, seed); Told(); Compare(); }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00e0c4c0_TEST PASS\n");
    return 0;
}
