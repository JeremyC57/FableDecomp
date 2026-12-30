// Behaviour test for 0x004854DF the constructor of the action parameter that holds a counted pointer to a component: kind 9 at +4, a copy of the pointer at +8, linked with the row's object.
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
static char g_object[0x20]; static char g_thing[4];
static bool Untouched(int from, int to) { for (int at = from; at < to; ++at) if (g_object[at] != 0x5a) return false; return true; }
extern "C" const void* g_class[];
#pragma comment(linker, "/alternatename:_g_class=??_7?$CActionParamCCountedPointer@VCComponent@NUISystem@@@NUISystem@@6B@")
extern "C" void* __fastcall Make(void* self, int, void* thing);
#pragma comment(linker, "/alternatename:@Make@12=??0?$CActionParamCCountedPointer@VCComponent@NUISystem@@@NUISystem@@QAE@AAV?$CCountedPointer@VCComponent@NUISystem@@@@@Z")

int main()
{
    memset(g_object, 0x5a, sizeof g_object); Dirty();
    struct { void* Item; long* Count; } pointer; long count = 4; pointer.Item = g_thing; pointer.Count = &count;
    CHECK(Make(g_object, 0, &pointer) == (void*)g_object);
    CHECK(AT(const void*, g_object, 0) == (const void*)g_class && AT(long, g_object, 4) == 9 && AT(void*, g_object, 8) == (void*)g_thing && AT(long*, g_object, 0xc) == &count);
    CHECK(count == 5 && pointer.Item == (void*)g_thing && pointer.Count == &count && Untouched(0x10, 0x20));
    pointer.Item = 0; pointer.Count = 0; CHECK(Make(g_object, 0, &pointer) == (void*)g_object && AT(long, g_object, 8) == 0 && AT(long, g_object, 0xc) == 0 && count == 5);
    puts("004854df_TEST PASS");
    return 0;
}
