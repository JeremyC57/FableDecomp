// Behaviour test for 0x00709510: std::vector<vector<CModifierEntry> >::_M_clear()
// Up to four lists with and without a block: every block is freed once, in order, the own block last; an empty vector frees nothing.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static int g_sink, g_on; static void Poison() { unsigned char b[1200]; g_on = 1; memset(b, 0x5B, sizeof b); g_sink += b[g_fails & 1023]; }                                  // so that a lost start value on the stack shows
static void* g_freed[64]; static int g_frees, g_mallocs; static unsigned int g_size;
static char g_heap[0x20000]; static unsigned int g_used;
extern "C" void* __cdecl malloc(unsigned int size) { if (g_on) { ++g_mallocs; g_size = size; } char* p = g_heap + g_used; g_used += (size + 23) & ~7u; CHECK(g_used < sizeof g_heap); memset(p, 0x5B, size); return p; }      // never given out twice, filled with 5Bh
extern "C" void __cdecl free(void* p) { if (g_on && g_frees < 64) g_freed[g_frees++] = p; }
static void Fresh() { g_used = 0x4000; g_frees = g_mallocs = 0; g_size = 0; }
struct Vec { char* First; char* Last; char* End; };

extern "C" void __fastcall Function(Vec* self);
#pragma comment(linker, "/alternatename:@Function@4=?_M_clear@?$vector@V?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@V?$allocator@V?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@@2@@std@@IAEXXZ")
int main()
{
    static char blocks[5][8];
    for (int n = 0; n < 5; ++n) for (int mask = 0; mask < 32; ++mask) { Vec a[5]; int i, count = 0; char* want[8]; for (i = 0; i < 5; ++i) { a[i].First = mask >> i & 1 ? blocks[i] : 0; a[i].Last = a[i].End = (char*)3; if (i < n && a[i].First) want[count++] = a[i].First; } want[count++] = (char*)a; Vec v = { (char*)a, (char*)(a + n), (char*)(a + 5) }; Fresh(); Poison(); Function(&v); CHECK(g_frees == count); for (i = 0; i < count; ++i) CHECK(g_freed[i] == want[i]); }
    Vec e = { 0, 0, 0 }; Fresh(); Poison(); Function(&e); CHECK(g_frees == 0);
    printf(g_fails ? "00709510_TEST FAIL\n" : "00709510_TEST PASS\n");
    return g_fails ? 1 : 0;
}
