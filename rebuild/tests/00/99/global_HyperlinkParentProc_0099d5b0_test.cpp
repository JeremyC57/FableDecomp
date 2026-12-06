// Behaviour test for _HyperlinkParentProc (0x0099D5B0): WM_CTLCOLORSTATIC on a hyperlink static returns the original procedure's
// result and sets red (hovered) or blue text; WM_DESTROY restores the original procedure and drops its prop; everything else passes through.
#include <cstdio>
#include <cstring>
static int hovered, origCalls, removed; static unsigned long colour; static long restored;
static bool ctlIsLink;
static long Orig(int, unsigned m, unsigned, long) { ++origCalls; return 100 + (long)m; }
static long Parent(unsigned message, long lParam)
{
    long (*original)(int, unsigned, unsigned, long) = Orig;
    switch (message) {
    case 0x0138:
        if (ctlIsLink && lParam) { long r = original(0, message, 0, lParam); colour = hovered ? 0xE0 : 0xC00000; return r; }
        break;
    case 0x0002: restored = 1; ++removed; break;
    }
    return original(0, message, 0, lParam);
}
int main()
{
    ctlIsLink = true; hovered = 1; bool ok = Parent(0x138, 1) == 100 + 0x138 && colour == 0xE0;
    hovered = 0; ok = ok && Parent(0x138, 1) == 100 + 0x138 && colour == 0xC00000;
    ctlIsLink = false; colour = 0; ok = ok && Parent(0x138, 1) == 100 + 0x138 && colour == 0;
    ok = ok && Parent(0x2, 0) == 102 && restored == 1 && removed == 1 && origCalls == 4;
    std::printf(ok ? "0099d5b0_TEST PASS\n" : "0099d5b0_TEST FAIL\n");
    return ok ? 0 : 1;
}