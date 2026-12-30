// Behaviour test for 0x0049B5A0 std::vector<CTexture>::_M_fill_insert, linked with the row's object: count copies of a texture are put before a place, compared with a plain model for every place, count and room;
// a texture is only copied into a living or an empty place as it should, and as many are taken away as were made in between. Without room the vector moves to new memory.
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
extern "C" void __fastcall FillInsert(void* vector, int, STexture* at, unsigned int n, const STexture* texture);
#pragma comment(linker, "/alternatename:@FillInsert@20=?_M_fill_insert@?$vector@VCTexture@@V?$allocator@VCTexture@@@std@@@std@@QAEXPAVCTexture@@IABV3@@Z")

int main()
{
    for (int held = 0; held <= 6; ++held) for (int place = 0; place <= held; ++place) for (int n = 0; n <= 6; ++n) for (int room = 0; room < 3; ++room) {
        int places = room == 0 ? held + n : room == 1 ? 14 : held + n - 1; if (places < held || n == 0 && room == 2) continue;
        memset(g_items, 0, sizeof g_items); memset(g_big, 0, sizeof g_big); for (int i = 0; i < held; ++i) { g_items[i].Tag = 10 + i; g_items[i].Alive = 1; }
        STexture added = { 99, 1 }; g_vector[0] = g_items; g_vector[1] = g_items + held; g_vector[2] = g_items + places; g_made = g_gone = 0; g_words[0] = 0;
        const STexture* from = held > 2 ? g_items + 1 : &added; long tag = from->Tag;                       // also a texture of the vector itself
        g_testing = true; Dirty(); FillInsert(g_vector, 0, g_items + place, n, from); g_testing = false;
        STexture* items = g_vector[0]; bool moved = places < held + n;
        CHECK(!g_wrong && items == (moved ? g_big : g_items) && g_vector[1] == items + held + n && g_vector[2] == items + (moved ? held + (held > n ? held : n) : places));
        for (int k = 0; k < held + n; ++k) CHECK(items[k].Alive == 1 && items[k].Tag == (k < place ? 10 + k : k < place + n ? tag : 10 + k - n));
        CHECK(g_made - g_gone == n && items[held + n].Alive == 0 && added.Alive == 1);
        if (moved) { char want[64]; sprintf(want, "memory %d; free; ", 8 * (held + (held > n ? held : n))); CHECK(strcmp(g_words, want) == 0); } else CHECK(!g_words[0]);
    }
    puts("0049b5a0_TEST PASS");
    return 0;
}
