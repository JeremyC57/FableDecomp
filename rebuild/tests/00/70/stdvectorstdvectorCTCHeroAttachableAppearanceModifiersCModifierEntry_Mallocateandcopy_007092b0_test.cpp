// Behaviour test for 0x007092B0: std::vector<vector<CModifierEntry> >::_M_allocate_and_copy
// A block for n lists of 12 bytes and a copy of each list; without elements nothing is allocated.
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

extern "C" Vec* __fastcall Function(void* self, void*, unsigned int n, const Vec* first, const Vec* last);
#pragma comment(linker, "/alternatename:@Function@20=??$_M_allocate_and_copy@PBV?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@@?$vector@V?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@V?$allocator@V?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@@2@@std@@IAEPAV?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@1@IPBV21@0@Z")
static int g_copies; extern "C" Vec* __fastcall CopyList(Vec* self, void*, const Vec* x) { ++g_copies; self->First = x->First + 1; self->Last = x->Last; self->End = x->Last; return self; }
#pragma comment(linker, "/alternatename:??0?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@QAE@ABV01@@Z=@CopyList@12")
int main()
{
    for (int n = 0; n < 5; ++n) for (int more = 0; more < 2; ++more) { Vec a[5]; int i; for (i = 0; i < 5; ++i) { a[i].First = (char*)(100 * i); a[i].Last = (char*)(100 * i + 9); } int room = n + more; g_copies = 0; Fresh(); Poison(); Vec* p = Function(0, 0, room, a, a + n); CHECK(g_mallocs == (room != 0) && g_size == 12u * room && g_copies == n); CHECK(room ? (char*)p == g_heap + 0x4000 : p == 0); for (i = 0; i < n; ++i) CHECK(p[i].First == a[i].First + 1); }
    printf(g_fails ? "007092b0_TEST FAIL\n" : "007092b0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
