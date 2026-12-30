// Behaviour test for 0x00708600: std::vector<CModifierEntry>::erase(iterator)
// Every place in lists of one to five entries: the entries behind move down, the end goes back by one, the place is the answer.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static int g_sink, g_on; static void Poison() { unsigned char b[1200]; g_on = 1; memset(b, 0x5B, sizeof b); g_sink += b[g_fails & 1023]; }                                  // so that a lost start value on the stack shows
struct Entry { long DefIndex; long Flag; }; struct Vec { Entry* First; Entry* Last; Entry* End; };
extern "C" Entry* __fastcall Function(Vec* self, void*, Entry* position);
#pragma comment(linker, "/alternatename:@Function@12=?erase@?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@QAEPAVCModifierEntry@CTCHeroAttachableAppearanceModifiers@@PAV34@@Z")
int main()
{
    for (int n = 1; n < 6; ++n) for (int at = 0; at < n; ++at) {
        Entry e[6]; int i; for (i = 0; i < 6; ++i) { e[i].DefIndex = i; e[i].Flag = 50 + i; } Vec v = { e, e + n, e + 6 }; Poison(); CHECK(Function(&v, 0, e + at) == e + at); CHECK(v.First == e && v.Last == e + n - 1 && v.End == e + 6);
        for (i = 0; i < 6; ++i) if (i != n - 1) { int w = i >= at && i < n - 1 ? i + 1 : i; CHECK(e[i].DefIndex == w && e[i].Flag == 50 + w); }
    }
    printf(g_fails ? "00708600_TEST FAIL\n" : "00708600_TEST PASS\n");
    return g_fails ? 1 : 0;
}
