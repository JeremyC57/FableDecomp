// Behaviour test for 0x00EB10C0: CMurderTwistSheriff::DoBecomingSuspiciousOfHero() -- the sheriff who hears that the assassin was found and not killed
// Runs the function from the row's object: talked to, hit in each way, alive or not, a line of 0 to 2 frames, and the thread ending at each point where it asks.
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
#pragma comment(linker, "/alternatename:@Function@4=?DoBecomingSuspiciousOfHero@CMurderTwistSheriff@CV_MurderTwistFinalScript@NScript@@AAEXXZ")
#pragma comment(linker, "/alternatename:??BCCharString@@QBEPBDXZ=@TextOf@4")
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@PBDABV0@@Z=@JoinLiteral@12")
#pragma comment(linker, "/alternatename:?GFIntToCharString@@YI?AVCCharString@@J@Z=@Number@8")
#pragma comment(linker, "/alternatename:?WaitForEnflameReactionIfNecessary@CV_MurderTwistFinalScript@NScript@@QAEXABVCScriptThing@@@Z=@Enflame@12")

extern "C" void __fastcall Function(void* self);
// the thing's messages
static bool __fastcall Talked(void* me, void*, const Text* by) { CHECK(IsMe(me) && !strcmp(by->p, "SCRIPT_NAME_HERO")); return g_talked; }
static bool __fastcall Hit(void* me, void*, const Text* by) { CHECK(IsMe(me) && !strcmp(by->p, "SCRIPT_NAME_HERO")); return g_hit; }
static bool __fastcall HitByAbility(void* me, void*, long ability, const Text* by) { CHECK(IsMe(me) && ability == 14 && !strcmp(by->p, "SCRIPT_NAME_HERO")); return g_ability14; }
static bool __fastcall HitByAny(void* me, void*, const Text* by) { CHECK(IsMe(me) && !strcmp(by->p, "SCRIPT_NAME_HERO")); return g_ability; }
extern "C" void __fastcall Enflame(void* parent, void*, const void* thing) { CHECK(parent == g_parent && IsMe(thing) && !g_movie); Log("enflame"); }

static void* g_things_table[79]; static void* g_handle_table[64];
static bool g_flag, g_declined; static long g_nextWant;
struct Expect { long state; bool flag; Expect() : state(0x5A5A5A5A), flag(false) { } };
static Expect g_expect;
static long& Next() { return At<long>(g_self, 0x30); }
static void Flags() { At<bool>(g_self, 0x36) = g_flag; At<bool>(g_self, 0x37) = false; g_expect.flag = g_flag; }
static void After() { CHECK(At<long>(g_parent, 0x48) == g_expect.state); CHECK(At<bool>(g_self, 0x36) == g_expect.flag && !At<bool>(g_self, 0x37)); }
static void Model()
{
    char line[128]; long next = Next();
    if (g_talked) {
        if (Stop()) return;
        Want("movie"); Want("pause");
        if (g_flag) {
            if (WantStop()) return;
            if (next > 2) next = 1;
            g_nextWant = next; sprintf(line, "TEXT_QST_B07_SHERIFF_ASSASSIN_FOUND_NOT_KILLED%ld", next);
            if (!WantLine(line)) return;
            g_nextWant = ++next;
        } else {
            if (WantStop()) return;
            if (!WantLine("TEXT_QST_B07_SHERIFF_ASSASSIN_FOUND_NOT_KILLED")) return;
            g_expect.flag = true;
        }
        Want("go-on"); Want("end-movie");

    }
    if ((g_hit || (g_ability && !g_ability14))) {
        if (Stop()) return;
        Want("enflame");
        Want("movie"); Want("pause");
        if (!WantLine("TEXT_QST_B07_SHERIFF_HERO_SUSSED")) return;
        g_expect.state = 2;
        Want("go-on"); Want("end-movie");

    }
}
int main()
{
    Tables();
    for (int i = 0; i < 79; ++i) g_things_table[i] = (void*)Wrong;
    for (int i = 0; i < 64; ++i) g_handle_table[i] = (void*)Wrong;
    g_things_table[21] = (void*)Hit; g_things_table[27] = (void*)Talked; g_things_table[41] = (void*)HitByAbility; g_things_table[42] = (void*)HitByAny;
    g_handle_table[12] = (void*)ScriptThing; g_handle_table[13] = (void*)Speak; g_handle_table[26] = (void*)Performing;
    g_table[7] = (void*)NewFrame; g_table[70] = (void*)Hero; g_table[264] = (void*)Health; g_table[370] = (void*)Start; g_table[379] = (void*)Pause;
    g_method = 0; g_handle = g_self + 0x1C; g_hero[0] = g_things_table; At<void*>(g_self, 8) = g_things_table; At<void*>(g_handle, 0) = g_handle_table;
    static const float healths[] = { -1.0f, 0.0f, 0.5f };
    for (int kind = 0; kind < 128; ++kind) for (int health = 0; health < 3; ++health) for (int busy = 0; busy < 3; ++busy) for (long first = 0; first < 4; ++first) for (int terminate = -1; terminate < 10; ++terminate) {
        g_talked = kind & 1; g_hit = (kind & 2) != 0; g_ability = (kind & 4) != 0; g_ability14 = (kind & 8) != 0; g_enflamed = (kind & 16) != 0; g_flag = (kind & 32) != 0; g_declined = (kind & 64) != 0;
        if (g_enflamed || g_declined) continue;
        Reset(busy, terminate, healths[health]); memset(g_parent, 0x5A, sizeof g_parent); g_expect = Expect(); Next() = first; Flags(); g_nextWant = first; Model(); Function(g_self); Compare(Movies());
        CHECK(Next() == g_nextWant); After();
    }
    printf(g_fails ? "00eb10c0_TEST FAIL\n" : "00eb10c0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
