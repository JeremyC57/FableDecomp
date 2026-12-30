// Behaviour test for 0x0049B6B0 std::vector<CTexture>::push_back, linked with the row's object: with room the texture is copied behind the last one, without room the vector moves to memory of twice the size.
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
struct STexture { long Tag; long Alive; };                                                                  // stand-in for the 8 bytes of a CTexture: its picture and whether it lives
static STexture g_items[16]; static STexture* g_vector[3]; static STexture g_big[32]; static int g_made, g_gone, g_set; static bool g_wrong;
extern "C" STexture* __fastcall CopyMake(STexture* self, int, const STexture* from) { if (from->Alive != 1 || self->Alive == 1) g_wrong = true; self->Tag = from->Tag; self->Alive = 1; ++g_made; return self; }
#pragma comment(linker, "/alternatename:??0CTexture@@QAE@ABV0@@Z=@CopyMake@12")
extern "C" STexture* __fastcall CopySet(STexture* self, int, const STexture* from) { if (from->Alive != 1 || self->Alive != 1) g_wrong = true; self->Tag = from->Tag; ++g_set; return self; }
#pragma comment(linker, "/alternatename:??4CTexture@@QAEABV0@ABV0@@Z=@CopySet@12")
extern "C" void __fastcall Unmake(STexture* self) { if (self->Alive != 1) g_wrong = true; self->Alive = 2; ++g_gone; }
#pragma comment(linker, "/alternatename:?Uninitialise@CTexture@@QAEXXZ=@Unmake@4")
static bool g_testing = false; static char g_pool[65536]; static unsigned int g_poolAt = 0;                                // the runtime library asks for memory too, before the test begins
static void* FromPool(unsigned int n) { void* p = g_pool + g_poolAt; g_poolAt += (n + 15) & ~15; if (g_poolAt > sizeof g_pool) exit(4); return p; }
extern "C" void* __cdecl malloc(unsigned int n) { if (!g_testing) return FromPool(n); Word("memory "); Number(n); Word("; "); return g_big; }
extern "C" void __cdecl free(void* p) { if (g_testing) Word(p == g_items ? "free; " : "free?; "); }                      // records only: nothing is given back
void __cdecl operator delete(void*) { Word("delete?; "); }
extern "C" void __fastcall PushBack(void* vector, int, const STexture* texture);
#pragma comment(linker, "/alternatename:@PushBack@12=?push_back@?$vector@VCTexture@@V?$allocator@VCTexture@@@std@@@std@@QAEXABVCTexture@@@Z")

int main()
{
    STexture added = { 77, 1 }; for (int i = 0; i < 4; ++i) { g_items[i].Tag = i; g_items[i].Alive = i < 3; }
    g_vector[0] = g_items; g_vector[1] = g_items + 3; g_vector[2] = g_items + 4; g_testing = true;
    Dirty(); PushBack(g_vector, 0, &added); CHECK(!g_words[0] && g_vector[1] == g_items + 4 && g_items[3].Tag == 77 && g_items[3].Alive == 1 && g_made == 1);
    added.Tag = 78; Dirty(); PushBack(g_vector, 0, &added); g_testing = false;
    CHECK(strcmp(g_words, "memory 64; free; ") == 0 && g_vector[0] == g_big && g_vector[1] == g_big + 5 && g_vector[2] == g_big + 8 && g_made == 6 && g_gone == 4 && !g_set && !g_wrong);
    CHECK(g_big[0].Tag == 0 && g_big[1].Tag == 1 && g_big[2].Tag == 2 && g_big[3].Tag == 77 && g_big[4].Tag == 78 && g_big[5].Alive == 0);
    puts("0049b6b0_TEST PASS");
    return 0;
}
