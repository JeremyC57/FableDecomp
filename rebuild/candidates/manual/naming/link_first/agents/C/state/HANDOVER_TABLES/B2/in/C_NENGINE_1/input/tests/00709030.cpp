// Behaviour test for 0x00709030: std::__uninitialized_copy over vector<CModifierEntry>
// Every list is copy-constructed in its place, in order; the end is the answer.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static int g_sink, g_on; static void Poison() { unsigned char b[1200]; g_on = 1; memset(b, 0x5B, sizeof b); g_sink += b[g_fails & 1023]; }                                  // so that a lost start value on the stack shows
struct Vec { char* First; char* Last; char* End; };
extern "C" Vec* __fastcall Function(const Vec* first, const Vec* last, Vec* result, const void* tag);
#pragma comment(linker, "/alternatename:@Function@16=??$__uninitialized_copy@PBV?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@PAV12@@std@@YIPAV?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@0@PBV10@0PAV10@ABU__false_type@0@@Z")
static int g_copies; extern "C" Vec* __fastcall CopyList(Vec* self, void*, const Vec* x) { ++g_copies; self->First = x->First + 1; self->Last = x->Last; self->End = x->Last; return self; }
#pragma comment(linker, "/alternatename:??0?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@QAE@ABV01@@Z=@CopyList@12")
int main()
{
    for (int n = 0; n < 5; ++n) { Vec a[5], b[5]; int i; for (i = 0; i < 5; ++i) { a[i].First = (char*)(100 * i); a[i].Last = (char*)(100 * i + 9); b[i].First = (char*)7; } g_copies = 0; Poison(); CHECK(Function(a, a + n, b, 0) == b + n); CHECK(g_copies == n); for (i = 0; i < 5; ++i) CHECK(b[i].First == (i < n ? a[i].First + 1 : (char*)7)); }
    printf(g_fails ? "00709030_TEST FAIL\n" : "00709030_TEST PASS\n");
    return g_fails ? 1 : 0;
}
