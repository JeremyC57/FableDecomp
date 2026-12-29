// Behaviour test for 0x0059485B: std::vector<CFadeInFadeOutBase>::erase(first, last): the rest moves down over the range, the end follows
// linked with the row's own object.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct SFade { bool Active; float FadeInTime; float FadeOutTime; bool Closing; bool Opening; float OpenTimer; float CloseTimer; unsigned long ToColour; };   // 28 bytes
struct SVector { SFade* Start; SFade* Finish; SFade* EndOfStorage; };
extern "C" SFade* __fastcall Function(SVector* self, int, SFade* first, SFade* last);
#pragma comment(linker, "/alternatename:@Function@16=?erase@?$vector@VCFadeInFadeOutBase@@V?$allocator@VCFadeInFadeOutBase@@@std@@@std@@QAEPAVCFadeInFadeOutBase@@PAV3@0@Z")
static SFade g_f[8];
static void Set(SFade& f, int i) { f.Active = (i & 1) != 0; f.FadeInTime = i + 0.25f; f.FadeOutTime = i + 0.5f; f.Closing = (i & 2) != 0; f.Opening = (i & 4) != 0; f.OpenTimer = -1.0f * i; f.CloseTimer = 10.0f * i; f.ToColour = 0xFF000000 + i; }
static bool Is(const SFade& f, int i) { SFade e; Set(e, i); return f.Active == e.Active && f.FadeInTime == e.FadeInTime && f.FadeOutTime == e.FadeOutTime && f.Closing == e.Closing && f.Opening == e.Opening && f.OpenTimer == e.OpenTimer && f.CloseTimer == e.CloseTimer && f.ToColour == e.ToColour; }
static void Erase(int count, int first, int last)                              // the vector is g_f[1] .. g_f[count]
{
    int i; for (i = 0; i < 8; ++i) Set(g_f[i], i);
    SVector v = { g_f + 1, g_f + 1 + count, g_f + 7 };
    CHECK(Function(&v, 0, g_f + 1 + first, g_f + 1 + last) == g_f + 1 + first);
    int gone = last - first;
    CHECK(v.Start == g_f + 1 && v.Finish == g_f + 1 + count - gone && v.EndOfStorage == g_f + 7);
    for (i = 0; i < 8; ++i) CHECK(Is(g_f[i], i > first && i <= count - gone ? i + gone : i));
}
int main()
{
    CHECK(sizeof(SFade) == 28);
    Erase(5, 0, 1); Erase(5, 1, 3); Erase(5, 0, 5); Erase(5, 3, 5); Erase(5, 2, 2); Erase(1, 0, 1);                   // one, two in the middle, all, the tail, an empty range
    printf(g_fails ? "0059485b_TEST FAIL\n" : "0059485b_TEST PASS\n");
    return g_fails ? 1 : 0;
}
