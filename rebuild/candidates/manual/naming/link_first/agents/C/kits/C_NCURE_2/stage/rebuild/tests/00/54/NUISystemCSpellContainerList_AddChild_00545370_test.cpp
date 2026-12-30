// Behaviour test for 0x00545370 CSpellContainerList::AddChild, linked with the row's object: the component takes the child, then the child's pointer goes to the end of the list of spell containers (+0x170);
// a full list moves to memory of twice the size.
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
static char g_list[0x180], g_child[4], g_other[4]; static void* g_small[4]; static void* g_big[16];
extern "C" void __fastcall AddToComponent(void* self, int, void** child) { Word(self == g_list && *child == (void*)g_child ? "component; " : "component?; "); }
#pragma comment(linker, "/alternatename:?AddChild@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCComponent@NUISystem@@@@@Z=@AddToComponent@12")
extern "C" void* __fastcall CopyBytes(const char* first, const char* last, char* to) { size_t n = last - first; memmove(to, first, n); return to + n; }
#pragma comment(linker, "/alternatename:?__copy_trivial@std@@YIPAXPBX0PAX@Z=@CopyBytes@12")
static bool g_testing = false; static char g_pool[65536]; static unsigned int g_poolAt = 0;                                // the runtime library asks for memory too, before the test begins
static void* FromPool(unsigned int n) { void* p = g_pool + g_poolAt; g_poolAt += (n + 15) & ~15; if (g_poolAt > sizeof g_pool) exit(4); return p; }
extern "C" void* __cdecl malloc(unsigned int n) { if (!g_testing) return FromPool(n); Word("memory "); Number(n); Word("; "); return g_big; }
extern "C" void __cdecl free(void* p) { if (g_testing) Word(p == g_small ? "free; " : "free?; "); }                      // records only
extern "C" void __fastcall AddChild(void* list, int, void** child);
#pragma comment(linker, "/alternatename:@AddChild@12=?AddChild@CSpellContainerList@NUISystem@@UAEXAAV?$CCountedPointer@VCComponent@NUISystem@@@@@Z")

int main()
{
    memset(g_list, 0x5a, sizeof g_list); void* child[2] = { g_child, 0 }; g_small[0] = g_other; g_small[1] = g_other + 1;
    Put(g_list, 0x170, (void*)g_small); Put(g_list, 0x174, (void*)(g_small + 2)); Put(g_list, 0x178, (void*)(g_small + 3)); g_testing = true;
    Dirty(); AddChild(g_list, 0, child); CHECK(strcmp(g_words, "component; ") == 0 && g_small[2] == (void*)g_child && !g_small[3] && AT(void**, g_list, 0x174) == g_small + 3 && AT(void**, g_list, 0x170) == g_small);
    g_words[0] = 0; Dirty(); AddChild(g_list, 0, child); g_testing = false;
    CHECK(strcmp(g_words, "component; memory 24; free; ") == 0 && AT(void**, g_list, 0x170) == g_big && AT(void**, g_list, 0x174) == g_big + 4 && AT(void**, g_list, 0x178) == g_big + 6);
    CHECK(g_big[0] == (void*)g_other && g_big[1] == (void*)(g_other + 1) && g_big[2] == (void*)g_child && g_big[3] == (void*)g_child && !g_big[4]);
    for (int at = 0; at < 0x170; ++at) CHECK(g_list[at] == 0x5a);
    CHECK(AT(long, g_list, 0x17c) == 0x5a5a5a5a && child[0] == (void*)g_child);
    puts("00545370_TEST PASS");
    return 0;
}
