// Behaviour test for 0x0049BB60 the constructor of CGameJoystickManager: the base, the class table, the word at +4 and the byte at +8 zero, linked with the row's object.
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
#pragma comment(linker, "/alternatename:??1CBaseClassNonCopyable@@MAE@XZ=_UnusedSlot")
static int g_sink = 0, g_turn = 0;
static void Dirty() { char room[6000]; memset(room, ++g_turn % 3 ? 0xa5 : 0x5a, sizeof room); g_sink += room[g_sink & 7]; }      // the stack below holds a pattern, another one each time, so that a missing start value is seen
static char g_object[0x20];
static bool Untouched(int from, int to) { for (int at = from; at < to; ++at) if (g_object[at] != 0x5a) return false; return true; }
extern "C" void* __fastcall MakeBase(void* self) { Word(self == g_object ? "base; " : "base?; "); Put(self, 0, (void*)0x22222222); return self; }
#pragma comment(linker, "/alternatename:??0CBaseClassNonCopyable@@IAE@XZ=@MakeBase@4")
extern "C" const void* g_class[];
#pragma comment(linker, "/alternatename:_g_class=??_7CGameJoystickManager@@6B@")
extern "C" void* __fastcall Make(void* self);
#pragma comment(linker, "/alternatename:@Make@4=??0CGameJoystickManager@@QAE@XZ")

int main()
{
    memset(g_object, 0x5a, sizeof g_object); Dirty();
    CHECK(Make(g_object) == (void*)g_object && strcmp(g_words, "base; ") == 0);
    CHECK(AT(const void*, g_object, 0) == (const void*)g_class && AT(long, g_object, 4) == 0 && g_object[8] == 0 && Untouched(9, 0x20));
    puts("0049bb60_TEST PASS");
    return 0;
}
