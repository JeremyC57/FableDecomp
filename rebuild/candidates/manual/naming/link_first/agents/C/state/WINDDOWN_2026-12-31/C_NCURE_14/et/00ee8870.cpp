// Links the row's object: CCS_OakValeRevisitedScript::OakValeFire(). Waits for the flag "fire"; then a fire is made at every fire point and kept; when the flag is gone all fires are removed. The game interface, the things, the strings and the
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
static long GetAllThingsWithScriptName(const char* a0, int* a1) { Say("GetAllThingsWithScriptName(%s)", a0); return Reply("GetAllThingsWithScriptName"); }
static long __fastcall sGetAllThingsWithScriptName(void* self, int, const Text* a0, Things* a1) { CHECK(self == &g_game); long r = GetAllThingsWithScriptName(a0->Chars, g_found); PutThings(a1, r); return r; }
static int CreateEffect(const char* a0, const float* a1, const char* a2, float a3, bool a4, bool a5) { Say("CreateEffect(%s, (%g %g %g), %s, %g, %d, %d)", a0, a1[0], a1[1], a1[2], a2, a3, a4, a5); return (int)Reply("CreateEffect"); }
static Thing* __fastcall sCreateEffect(void* self, int, Thing* to, const Text* a0, const float* a1, const Text* a2, float a3, bool a4, bool a5) { CHECK(self == &g_game); Make(to, CreateEffect(a0->Chars, a1, a2->Chars, a3, a4, a5)); return to; }
static void RemoveThing(int a0, bool a1, bool a2) { Say("RemoveThing(#%d, %d, %d)", a0, a1, a2); (void)Reply("RemoveThing"); }
static void __fastcall sRemoveThing(void* self, int, const Thing* a0, bool a1, bool a2) { CHECK(self == &g_game); RemoveThing(Id(a0), a1, a2); }
static const float* GetPos(int me) { Say("GetPos(#%d)", me); g_me = me; return (const float*)Reply("GetPos"); }
static const float* __fastcall sGetPos(Thing* self, int) { const float* r = GetPos(Id(self)); return r; }
static void __fastcall Wrong(void*, int) { CHECK(!"table entry"); std::exit(1); }
static void* g_thing_table[79];
static void* g_game_table[900];
Game g_game = { g_game_table }; static void* const* ThingTable() { return g_thing_table; }
static Thing* __fastcall EndThing(Thing* self, int, unsigned int flags) { CHECK(flags == 0); Drop(self); self->Object = 0; self->Count = 0; return self; }
static void Tables() { int i; for (i = 0; i < 79; ++i) g_thing_table[i] = (void*)Wrong; g_thing_table[0] = (void*)EndThing; for (i = 0; i < 900; ++i) g_game_table[i] = (void*)Wrong; g_thing_table[6] = (void*)sGetPos; g_game_table[7] = (void*)sNewScriptFrame; g_game_table[75] = (void*)sGetAllThingsWithScriptName; g_game_table[100] = (void*)sCreateEffect; g_game_table[108] = (void*)sRemoveThing; for (i = 0; i < BODIES; ++i) { g_bodies[i].Table = g_thing_table; g_bodies[i].Self = &g_bodies[i]; g_bodies[i].Pos[0] = (float)i; g_bodies[i].Pos[1] = i * 2.0f; g_bodies[i].Pos[2] = i + 0.5f; } }
static void PutThings(Things* to, int n) { int i; CHECK(to->first == 0 && n <= 8); if (n) { to->first = (Thing*)malloc(n * sizeof(Thing)); to->last = to->end = to->first + n; for (i = 0; i < n; ++i) Make(&to->first[i], g_found[i]); } }
static void Begin(bool model, int end_at, unsigned long seed) {  g_model = model; g_out = g_logs[model]; g_out[0] = 0; g_log = g_ends = g_info = g_gone_things = g_texts = 0; g_end_at = end_at; g_random = seed; }
static void Same() { int i, gone = 0; CHECK(g_texts == 0); for (i = 0; i < g_info; ++i) { CHECK(g_infos[i].Shared ? g_infos[i].Refs == 1 && !g_infos[i].Deleted : g_infos[i].Refs == 0 && g_infos[i].Deleted); gone += g_infos[i].Deleted; } CHECK(gone == g_gone_things); }   // after the row: nothing is left alive
static void Compare() { CHECK(std::strcmp(g_logs[0], g_logs[1]) == 0); static bool told = false; if (!told && std::strcmp(g_logs[0], g_logs[1])) { told = true; std::printf("--- row\n%.900s\n--- test\n%.900s\n", g_logs[0], g_logs[1]); } }
extern "C" bool __fastcall ThreadEnds(void*, int) { return End(); }
extern "C" Text* __fastcall TextMake(Text* self, int, const char* chars, long length) { CHECK(length == -1); PutText(self, chars); return self; }
extern "C" void __fastcall TextGone(Text* self, int) { DropText(self); }
extern "C" void __fastcall ThingGone(Thing* self, int) { Drop(self); self->Object = 0; self->Count = 0; }
extern "C" Thing* __fastcall ThingEmpty(Thing* self, int) { Make(self, -1); return self; }
void __cdecl operator delete(void* p) { CHECK(p >= g_infos && p < g_infos + INFOS && ((Info*)p)->Refs == 0 && !((Info*)p)->Deleted); ((Info*)p)->Deleted = true; }
#pragma comment(linker, "/alternatename:?IsActiveThreadTerminating@CScriptBase@@QAE_NXZ=@ThreadEnds@8")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@TextMake@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@TextGone@8")
#pragma comment(linker, "/alternatename:??1CScriptThing@@UAE@XZ=@ThingGone@8")
#pragma comment(linker, "/alternatename:??0CScriptThing@@QAE@XZ=@ThingEmpty@8")
#define IS(s) (std::strcmp(name, s) == 0)
struct Script { unsigned long a[16]; Game* TheGame; unsigned long b; Things Points, Fires; bool Flags; unsigned char c[3]; unsigned long After; }; static Script g_script; static bool g_fire = false;
static bool Fire() { Say("flag"); if (Any(4) == 0) g_fire = !g_fire; return g_fire; }
extern "C" bool* __fastcall Flag(bool* self, int, const Text* name) { CHECK(self == &g_script.Flags && std::strcmp(name->Chars, "fire") == 0); *self = Fire(); return self; }
extern "C" void __fastcall Insert(Things* self, int, Thing* at, unsigned int n, const Thing* value) { unsigned int i, m = self->last - self->first; CHECK(at == self->last && value->Object == 0); if (n == 0) return; Thing* p = (Thing*)malloc((m + n) * sizeof(Thing)); for (i = 0; i < m; ++i) p[i] = self->first[i]; for (; i < m + n; ++i) p[i] = *value; free(self->first); self->first = p; self->last = self->end = p + m + n; }
#pragma comment(linker, "/alternatename:??A?$map@VCCharString@@_NU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@_N@std@@@3@@std@@QAEAA_NABVCCharString@@@Z=@Flag@12")
#pragma comment(linker, "/alternatename:?_M_fill_insert@?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@QAEXPAVCScriptThing@@IABV3@@Z=@Insert@20")
extern "C" void __fastcall Row(Script* self, int);
#pragma comment(linker, "/alternatename:@Row@8=?OakValeFire@CCS_OakValeRevisitedScript@NScript@@QAEXXZ")
static long Reply(const char* name) { int i, n; if (IS("GetAllThingsWithScriptName")) { n = Any(6); for (i = 0; i < n; ++i) g_found[i] = Any(BODIES); return n; } if (IS("CreateEffect")) return Any(5) ? Any(BODIES) : -1; if (IS("GetPos")) return (long)g_bodies[g_me].Pos; return 0; }
static void Told()
{
    int i, fires[8], points[8]; g_fire = false; while (!Fire()) { NewScriptFrame(); if (End()) return; } if (End()) return; int n = GetAllThingsWithScriptName("Q_REVISITED_FIREPOINT", g_found); for (i = 0; i < n; ++i) points[i] = g_found[i];
    for (i = 0; i < n; ++i) { if (End()) return; fires[i] = CreateEffect("OAKVALE_BURNING_PATCH", GetPos(points[i]), "FirePoints", 0.0f, false, false); } if (End()) return; while (Fire()) { NewScriptFrame(); if (End()) return; } if (End()) return; for (i = 0; i < n; ++i) { if (End()) return; RemoveThing(fires[i], false, true); } End();
}
static void Clear(Things* v) { Thing* t; for (t = v->first; t != v->last; ++t) Drop(t); free(v->first); }
static void Real() { int i; NewHeap(); std::memset(&g_script, 0x5A, sizeof(g_script)); g_script.TheGame = &g_game; std::memset(&g_script.Points, 0, 24); int old = (int)(g_random % 4); if (old) { g_script.Fires.first = (Thing*)malloc(old * sizeof(Thing)); g_script.Fires.last = g_script.Fires.end = g_script.Fires.first + old; for (i = 0; i < old; ++i) Make(&g_script.Fires.first[i], 20); } g_fire = false; Row(&g_script, 0); Clear(&g_script.Points); Clear(&g_script.Fires); CHECK(Live() == 0 && g_wrong == 0 && g_script.After == 0x5A5A5A5A); }
int main()
{
    int end_at; unsigned long seed; Tables(); for (seed = 1; seed <= 200; ++seed) for (end_at = 1; end_at < 40 && g_bad == 0; ++end_at) { Begin(false, end_at, seed); Real(); Same(); Begin(true, end_at, seed); Told(); Compare(); }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00ee8870_TEST PASS\n");
    return 0;
}
