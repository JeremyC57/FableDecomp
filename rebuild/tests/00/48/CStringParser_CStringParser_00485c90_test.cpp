// Behaviour test for 0x00485C90 the constructor of CStringParser: the base, the class table, two strings (+0x0c, +0x10), the empty comment list with its own node, no text at +4, linked with the row's object.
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
#pragma comment(linker, "/alternatename:??1?$_List_base@VCStringParserCommentBoundaries@@V?$allocator@VCStringParserCommentBoundaries@@@std@@@std@@QAE@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=_UnusedSlot")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_UnusedSlot")
static int g_sink = 0, g_turn = 0;
static void Dirty() { char room[6000]; memset(room, ++g_turn % 3 ? 0xa5 : 0x5a, sizeof room); g_sink += room[g_sink & 7]; }      // the stack below holds a pattern, another one each time, so that a missing start value is seen
static char g_object[0x40];
static bool Untouched(int from, int to) { for (int at = from; at < to; ++at) if (g_object[at] != 0x5a) return false; return true; }
extern "C" void* __fastcall MakeBase(void* self) { Word(self == g_object ? "base; " : "base?; "); Put(self, 0, (void*)0x22222222); return self; }
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=@MakeBase@4")
extern "C" void* __fastcall MakeString(void* self) { Word("string +"); Number((char*)self - g_object); Word("; "); return self; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@MakeString@4")
static void* g_node[8];
static bool g_testing = false; static char g_pool[65536]; static unsigned int g_poolAt = 0;                                // the runtime library asks for memory too, before the test begins
static void* FromPool(unsigned int n) { void* p = g_pool + g_poolAt; g_poolAt += (n + 15) & ~15; if (g_poolAt > sizeof g_pool) exit(4); return p; }
extern "C" void* __cdecl malloc(unsigned int n) { if (!g_testing) return FromPool(n); Word("node "); Number(n); Word("; "); return g_node; }
extern "C" const void* g_class[];
#pragma comment(linker, "/alternatename:_g_class=??_7CStringParser@@6B@")
extern "C" void* __fastcall Make(void* self);
#pragma comment(linker, "/alternatename:@Make@4=??0CStringParser@@QAE@XZ")

int main()
{
    memset(g_object, 0x5a, sizeof g_object); Dirty();
    g_testing = true; CHECK(Make(g_object) == (void*)g_object); g_testing = false;
    CHECK(strcmp(g_words, "base; string +12; string +16; node 16; ") == 0);
    CHECK(AT(const void*, g_object, 0) == (const void*)g_class && AT(long, g_object, 4) == 0 && AT(void**, g_object, 0x14) == g_node);
    CHECK(g_node[0] == (void*)g_node && g_node[1] == (void*)g_node && !g_node[2] && !g_node[3]);
    CHECK(Untouched(8, 0x14) && Untouched(0x18, 0x40));
    puts("00485c90_TEST PASS");
    return 0;
}
