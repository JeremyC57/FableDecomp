// Behaviour test for 0x007093C0: std::vector<vector<CModifierEntry> >::vector(size_type)
// n empty lists in one block; none for zero.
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

extern "C" Vec* __fastcall Function(Vec* self, void*, unsigned int n);
#pragma comment(linker, "/alternatename:@Function@12=??0?$vector@V?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@V?$allocator@V?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@@2@@std@@QAE@I@Z")
int main()
{
    for (unsigned int n = 0; n < 6; ++n) { Vec v = { (char*)1, (char*)2, (char*)3 }; Fresh(); Poison(); CHECK(Function(&v, 0, n) == &v); CHECK(g_mallocs == (n != 0) && g_size == 12 * n && g_frees == 0); CHECK(v.First == (n ? g_heap + 0x4000 : 0) && v.Last == v.First + 12 * n && v.End == v.Last); for (unsigned int i = 0; i < 3 * n; ++i) CHECK(((long*)v.First)[i] == 0); }
    printf(g_fails ? "007093c0_TEST FAIL\n" : "007093c0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
