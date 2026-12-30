// Behaviour test for 0x00EDA8C0 CV_TalentlessBardScript::ProcessSongsAge, linked with the row's object: the verse for an old, a middle-aged or a young hero, by the two ages of the script definition (+0x7d8, +0x7dc), goes to the
// end of the song (+0x68), also when its memory is full. Every string that is made for it is destroyed.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static char g_words[2048];                                              // what the function did, in its order
static void Word(const char* s) { if (strlen(g_words) + strlen(s) < 2040) strcat(g_words, s); }
static void Number(long n) { char b[16]; sprintf(b, "%ld", n); Word(b); }
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (%s)\n", __LINE__, #c, g_words); return 1; } } while (0)
template <class T> static void Put(void* object, int at, T value) { memcpy((char*)object + at, &value, sizeof value); }
template <class T> static T At(const void* object, int at, T*) { T value; memcpy(&value, (const char*)object + at, sizeof value); return value; }
#define AT(type, object, at) At((object), (at), (type*)0)
extern "C" void UnusedSlot() { printf("FAIL: a slot was called that the function does not use\n"); exit(3); }   // the other entries of the class tables

static int g_sink = 0, g_turn = 0;
static void Dirty() { char room[6000]; memset(room, ++g_turn % 3 ? 0xa5 : 0x5a, sizeof room); g_sink += room[g_sink & 7]; }      // the stack below holds a pattern, another one each time, so that a missing start value is seen
static bool g_testing = false; static char g_heap[1 << 19]; static unsigned int g_heapAt = 0; static int g_blocks = 0;            // memory without reuse: each block is given back once, and what is given back is spoiled
extern "C" void* __cdecl malloc(unsigned int n) { char* p = g_heap + g_heapAt + 16; g_heapAt += (n + 31) & ~15; if (g_heapAt > sizeof g_heap) exit(4); Put(p, -4, (long)n + 1); if (g_testing) { memset(p, 0x5a, n); ++g_blocks; } return p; }
extern "C" void __cdecl free(void* block) { char* p = (char*)block; if (!p || !g_testing) return; if (p < g_heap || p >= g_heap + g_heapAt || !AT(long, p, -4)) { Word("free?; "); return; } memset(p, 0x5b, AT(long, p, -4) - 1); Put(p, -4, 0L); --g_blocks; }
static int g_alive; static float g_age;
extern "C" { char* g_def; }
#pragma comment(linker, "/alternatename:?pGlobalScriptDef@@3V?$CDefPointer@$$CBVCScriptDef@@@@A=_g_def")
extern "C" void* __fastcall MakeText(const char** self, int, const char* text, long n) { if (n != -1) Word("text?; "); *self = text; ++g_alive; return self; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeText@16")
extern "C" void __fastcall DropText(const char** self) { *self = "gone"; --g_alive; }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@DropText@4")
extern "C" void* __fastcall CopyText(const char** self, int, const char* const* from) { *self = *from; ++g_alive; return self; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopyText@12")
static char g_script[0x80], g_game[4], g_defBody[0x7f0];
static float __fastcall Age(void* game) { Word(game == g_game ? "" : "game?; "); return g_age; }
extern "C" void __fastcall Process(void* script);
#pragma comment(linker, "/alternatename:@Process@4=?ProcessSongsAge@CV_TalentlessBardScript@NScript@@QAEXXZ")

int main()
{
    static void* table[0x100]; for (int t = 0; t < 0x100; ++t) table[t] = (void*)UnusedSlot; table[0x2ac / 4] = (void*)Age; Put(g_game, 0, (void*)table); g_testing = true;
    static const struct { float Age; const char* Verse; } cases[6] = { { 60.5f, "TEXT_QST_163_AGE_OLD" }, { 60.0f, "TEXT_QST_163_AGE_MEDIUM" }, { 30.25f, "TEXT_QST_163_AGE_MEDIUM" }, { 30.0f, "TEXT_QST_163_AGE_YOUNG" }, { 12.0f, "TEXT_QST_163_AGE_YOUNG" }, { 99.0f, "TEXT_QST_163_AGE_OLD" } };
    g_def = g_defBody; memset(g_def, 0x5a, sizeof g_defBody); Put(g_def, 0x7d8, 60L); Put(g_def, 0x7dc, 30L);
    for (int i = 0; i < 6; ++i) for (int room = 0; room < 2; ++room) {
        memset(g_script, 0x5a, sizeof g_script); Put(g_script, 0x40, (void*)g_game); const char** song = (const char**)malloc(16); song[0] = "first"; song[1] = "second"; g_alive = 2; g_blocks = 1;
        Put(g_script, 0x68, (void*)song); Put(g_script, 0x6c, (void*)(song + 2)); Put(g_script, 0x70, (void*)(song + (room ? 4 : 2))); g_age = cases[i].Age; Dirty(); Process(g_script);
        const char** now = AT(const char**, g_script, 0x68); CHECK((now == song) == (room == 1) && AT(const char**, g_script, 0x6c) == now + 3 && AT(const char**, g_script, 0x70) == now + 4);
        CHECK(!strcmp(now[0], "first") && !strcmp(now[1], "second") && !strcmp(now[2], cases[i].Verse) && g_alive == 3 && g_blocks == 1 && !g_words[0]);
    }
    puts("00eda8c0_TEST PASS");
    return 0;
}
