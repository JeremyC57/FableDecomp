// Behaviour test for 0x00709090: std::__copy over vector<CModifierEntry>
// Every list is assigned in its place, first to last; the end is the answer.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static int g_sink, g_on; static void Poison() { unsigned char b[1200]; g_on = 1; memset(b, 0x5B, sizeof b); g_sink += b[g_fails & 1023]; }                                  // so that a lost start value on the stack shows
struct Vec { char* First; char* Last; char* End; };
extern "C" Vec* __fastcall Function(const Vec* first, const Vec* last, Vec* result, const void* tag, int* distance);
#pragma comment(linker, "/alternatename:@Function@20=??$__copy@PBV?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@PAV12@H@std@@YIPAV?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@0@PBV10@0PAV10@ABUrandom_access_iterator_tag@0@PAH@Z")
static int g_copies; extern "C" Vec* __fastcall Assign(Vec* self, void*, const Vec* x) { ++g_copies; self->First = x->First + 1; return self; }
#pragma comment(linker, "/alternatename:??4?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@QAEAAV01@ABV01@@Z=@Assign@12")
int main()
{
    for (int n = -1; n < 5; ++n) { Vec a[5], b[5]; int i; for (i = 0; i < 5; ++i) { a[i].First = (char*)(100 * i); b[i].First = (char*)7; } g_copies = 0; Poison(); CHECK(Function(a, a + n, b, 0, 0) == b + (n > 0 ? n : 0)); CHECK(g_copies == (n > 0 ? n : 0)); for (i = 0; i < 5; ++i) CHECK(b[i].First == (i < n ? a[i].First + 1 : (char*)7)); }
    printf(g_fails ? "00709090_TEST FAIL\n" : "00709090_TEST PASS\n");
    return g_fails ? 1 : 0;
}
