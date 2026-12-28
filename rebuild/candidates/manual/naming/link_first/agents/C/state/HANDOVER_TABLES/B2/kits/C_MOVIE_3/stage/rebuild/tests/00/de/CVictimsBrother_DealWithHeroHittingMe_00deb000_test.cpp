// Behaviour test for 0x00DEB000: CVictimsBrother::DealWithHeroHittingMe() -- the first hit: a line under a paused movie, then both are allies; later hits: a line in a conversation
// Runs the function from the row's object: the count of hits, alive or not, a line of 0 to 3 frames, and the thread ending at each point where it asks.
// Every movie object is constructed and ended once, the pause is taken back before it, and every text and thing handle is given back.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails, g_runs;
static void Fail(int line, const char* what) { if (++g_fails < 20) printf("line %d, run %d: %s\n", line, g_runs, what); }
#define CHECK(c) do { if (!(c)) Fail(__LINE__, #c); } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static char g_log[4096], g_want[4096];
static void Add(char* log, const char* what) { strcat(log, what); strcat(log, " "); }
static void Log(const char* what) { Add(g_log, what); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what no path of the function uses
static void __fastcall Wrong(void*) { printf("unexpected virtual call\n"); exit(1); }

// the world: what the stand-ins answer
static bool g_talked, g_hit, g_ability, g_ability14, g_enflamed; static float g_health; static int g_busy, g_left, g_terminate, g_asked;
static void* g_table[1024]; static void* g_game[2]; static char g_self[0x60], g_parent[0x140]; static void* g_handle; static void* g_hero[3];
static int g_strings, g_things, g_movies, g_paused; static void* g_movie;
extern "C" bool __fastcall Terminating(const void* self) { CHECK(self == g_self); return g_asked++ == g_terminate; }

// strings: a text on the heap; every constructor needs its destructor
struct Text { char* p; };
static Text* Make(Text* t, const char* s) { ++g_strings; t->p = (char*)malloc(strlen(s) + 1); strcpy(t->p, s); return t; }
extern "C" Text* __fastcall TextNew(Text* t, void*, const char* s, long length) { CHECK(length == -1); return Make(t, s); }
extern "C" void __fastcall TextEnd(Text* t) { --g_strings; free(t->p); t->p = 0; }
extern "C" const char* __fastcall TextOf(const Text* t) { return t->p; }
extern "C" Text* __fastcall Number(Text* result, long value) { char b[32]; sprintf(b, "%ld", value); return Make(result, b); }
static Text* Join(Text* result, const char* a, const char* b) { char t[256]; strcpy(t, a); strcat(t, b); return Make(result, t); }
extern "C" Text* __fastcall JoinLiteral(Text* result, const char* a, const Text* b) { return Join(result, a, b->p); }
extern "C" Text* __fastcall JoinTexts(Text* result, const Text* a, const Text* b) { return Join(result, a->p, b->p); }

// the movie object: its base is constructed and ended exactly once, and it is alive while the sequence starts
extern "C" void* __fastcall BaseNew(void* object) { CHECK(!g_movie); g_movie = object; ++g_movies; At<void*>(object, 0) = 0; return object; }
extern "C" void __fastcall BaseEnd(void* object) { CHECK(object == g_movie && !At<void*>(object, 8) && !At<void*>(object, 0xC)); g_movie = 0; Log("end-movie"); }

// the game
static bool IsHero(const void* t) { return t == g_hero; }
static bool IsMe(const void* t) { return t == g_self + 8; }
static void __fastcall NewFrame(void* game) { CHECK(game == g_game && g_paused == 1 && g_left > 0); --g_left; Log("frame"); }
static void* __fastcall Hero(void* game) { CHECK(game == g_game); return g_hero; }
static void __fastcall Start(void* game, void*, const Text* name, void* movie) { CHECK(game == g_game && !name->p[0] && movie == g_movie && g_paused == 0 && !At<void*>(movie, 8) && !At<void*>(movie, 0xC)); Log("movie"); }
static void __fastcall Pause(void* game, void*, bool on) { CHECK(game == g_game && g_movie); g_paused += on ? 1 : -1; Log(on ? "pause" : "go-on"); }
struct Thing { void* table; void* data; void* info; };
static float __fastcall Health(void* game, void*, const void* thing) { CHECK(game == g_game && (IsMe(thing) || At<void*>((void*)thing, 4) == (void*)g_self)); return g_health; }
static void* __fastcall ScriptThing(void* handle, void*, Thing* result) { CHECK(handle == g_handle); ++g_things; result->table = g_table; result->data = g_self; result->info = 0; return result; }
extern "C" void __fastcall ThingEnd(Thing* thing) { CHECK(thing->data == (void*)g_self); --g_things; }
static long g_method;
static void __fastcall Speak(void* handle, void*, const void* listener, const char* text, long method, bool a, bool b, bool c) { CHECK(handle == g_handle && IsHero(listener) && method == g_method && !a && b && !c && g_paused == 1); Log("speak"); Log(text); g_left = g_busy; }
static bool __fastcall Performing(void* handle) { CHECK(handle == g_handle); return g_left > 0; }

// the same steps, told by the test
static int g_modelAsked;
static bool Stop() { return g_modelAsked++ == g_terminate; }
static void Want(const char* what) { Add(g_want, what); }
static bool WantStop() { if (!Stop()) return false; Want("go-on"); Want("end-movie"); return true; }          // a thread that is ending takes the pause back and ends the movie
static bool WantLine(const char* text)                                                                       // false: the thread ends during or after the line
{
    if (!(g_health > 0.0f)) return true;
    Want("speak"); Want(text);
    for (int k = 0; k < g_busy; ++k) { Want("frame"); if (WantStop()) return false; }
    return !WantStop();
}
static void Reset(int busy, int terminate, float health)
{
    ++g_runs; g_log[0] = g_want[0] = 0; g_asked = g_modelAsked = 0; g_busy = busy; g_left = 0; g_terminate = terminate; g_health = health; g_strings = g_things = g_movies = g_paused = 0; g_movie = 0;
}
static void Compare(int wantMovies)
{
    if (strcmp(g_log, g_want)) { Fail(__LINE__, "other steps"); if (g_fails < 20) printf("   ran      %s\n   expected %s\n", g_log, g_want); }
    CHECK(g_asked == g_modelAsked && !g_movie && g_paused == 0 && !g_strings && !g_things && g_movies == wantMovies);
}
static int Movies() { int n = 0; for (const char* p = g_want; (p = strstr(p, "end-movie")) != 0; ++p) ++n; return n; }
static void Tables()
{
    for (int i = 0; i < 1024; ++i) g_table[i] = (void*)Wrong;
    g_game[0] = g_table; At<void*>(g_self, 4) = g_game; At<void*>(g_self, 0x14) = g_parent;
}
#pragma comment(linker, "/alternatename:?IsActiveThreadTerminating@CEntityScriptBase@@QBE_NXZ=@Terminating@4")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@TextNew@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@TextEnd@4")
#pragma comment(linker, "/alternatename:??0CBaseObject@@IAE@XZ=@BaseNew@4")
#pragma comment(linker, "/alternatename:??1CBaseObject@@MAE@XZ=@BaseEnd@4")
#pragma comment(linker, "/alternatename:??1CScriptThing@@UAE@XZ=@ThingEnd@4")
#pragma comment(linker, "/alternatename:?Validate@CBaseObject@@UBEXXZ=_Unused")
#pragma comment(linker, "/alternatename:@Function@4=?DealWithHeroHittingMe@CVictimsBrother@CQ_RansomVictimScript@NScript@@AAEXXZ")

extern "C" void __fastcall Function(void* self);
static void* g_brother_table[64];
static long __fastcall Conversation(void* game, void*, const void* thing, bool a, bool b) { CHECK(game == g_game && IsMe(thing) && !a && !b); Log("conversation"); return 37; }
static void __fastcall Person(void* game, void*, long conversation, const void* thing) { CHECK(game == g_game && conversation == 37 && IsHero(thing)); Log("person"); }
static void __fastcall Line(void* game, void*, long conversation, const Text* text, bool a, const void* from, const void* to) { CHECK(game == g_game && conversation == 37 && !a && IsMe(from) && IsHero(to)); Log(text->p); }
static void __fastcall Ally(void* game, void*, const void* a, const void* b) { CHECK(game == g_game && g_paused == 1); Log(IsMe(a) && IsHero(b) ? "ally-hero" : IsHero(a) && IsMe(b) ? "hero-ally" : "wrong-allies"); }
static void Model(long hits)
{
    if (hits > 1) {
        if (Stop()) return;
        Want("conversation"); Want("person"); Want("TEXT_QST_B06_BROTHER_ON_RUN_AWAY_10");
    } else if (g_health > 0.0f) {
        if (Stop()) return;
        Want("movie"); Want("pause");
        if (!WantLine("TEXT_QST_B06_BROTHER_ON_HIT")) return;
        Want("ally-hero"); Want("hero-ally"); Want("go-on"); Want("end-movie");
    }
}
int main()
{
    Tables();
    for (int i = 0; i < 64; ++i) g_brother_table[i] = (void*)Wrong;
    g_brother_table[12] = (void*)ScriptThing; g_brother_table[13] = (void*)Speak; g_brother_table[26] = (void*)Performing;
    g_table[7] = (void*)NewFrame; g_table[70] = (void*)Hero; g_table[264] = (void*)Health; g_table[364] = (void*)Conversation; g_table[365] = (void*)Person; g_table[366] = (void*)Line; g_table[370] = (void*)Start; g_table[379] = (void*)Pause; g_table[599] = (void*)Ally;
    g_method = 2; g_handle = g_parent + 0x9C;
    static const float healths[] = { -1.0f, 0.0f, 0.5f };
    for (long hits = -1; hits < 4; ++hits) for (int health = 0; health < 3; ++health) for (int busy = 0; busy < 4; ++busy) for (int terminate = -1; terminate < 8; ++terminate) {
        Reset(busy, terminate, healths[health]); memset(g_parent, 0x5A, sizeof g_parent); At<void*>(g_handle, 0) = g_brother_table; At<long>(g_parent, 0x58) = hits;
        Model(hits + 1); Function(g_self); Compare(Movies()); CHECK(At<long>(g_parent, 0x58) == hits + 1);
    }
    printf(g_fails ? "00deb000_TEST FAIL\n" : "00deb000_TEST PASS\n");
    return g_fails ? 1 : 0;
}
