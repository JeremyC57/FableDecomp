// Behaviour test for 0x0049BB90 CGameJoystickManager::Get, linked with the row's object: the first call makes the manager (12 bytes, the word at +4 and the byte at +8 zero) and puts it into the counted
// pointer of the class with a counter that knows how to delete it; later calls give the same object back; without memory it gives null.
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
static char g_object[0x20]; static long g_counter[8]; static int g_memory;
void* __cdecl operator new(size_t n) { Word("memory "); Number(n); Word("; "); ++g_memory; return g_memory == 1 ? (void*)g_object : g_memory == 2 ? (void*)g_counter : 0; }
extern "C" void* __fastcall MakeBase(void* self) { Word(self == g_object ? "base; " : "base?; "); Put(self, 0, (void*)0x22222222); return self; }
#pragma comment(linker, "/alternatename:??0CBaseClassNonCopyable@@IAE@XZ=@MakeBase@4")
extern "C" { void* g_class[2]; }
#pragma comment(linker, "/alternatename:?PClass@CGameJoystickManager@@0V?$CCountedPointer@VCGameJoystickManager@@@@A=_g_class")
extern "C" const void* g_table[];
#pragma comment(linker, "/alternatename:_g_table=??_7CGameJoystickManager@@6B@")
extern "C" void* __fastcall Get();
#pragma comment(linker, "/alternatename:@Get@0=?Get@CGameJoystickManager@@SIAAV1@XZ")

int main()
{
    g_memory = 2; Dirty(); CHECK(Get() == 0 && strcmp(g_words, "memory 12; ") == 0 && !g_class[0] && !g_class[1]);
    g_memory = 0; g_words[0] = 0; memset(g_object, 0x5a, sizeof g_object); Dirty(); CHECK(Get() == (void*)g_object);
    CHECK(strcmp(g_words, "memory 12; base; memory 12; ") == 0 && g_class[0] == (void*)g_object && g_class[1] == (void*)g_counter);
    CHECK(AT(const void*, g_object, 0) == (const void*)g_table && AT(long, g_object, 4) == 0 && g_object[8] == 0 && g_object[9] == 0x5a && g_object[12] == 0x5a);
    CHECK(g_counter[0] == 1 && g_counter[1] != 0 && g_counter[2] == (long)g_object);
    g_words[0] = 0; CHECK(Get() == (void*)g_object && !g_words[0]);
    puts("0049bb90_TEST PASS");
    return 0;
}
