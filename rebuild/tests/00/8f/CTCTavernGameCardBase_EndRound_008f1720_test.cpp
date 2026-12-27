// Behaviour test for 0x008F1720, CTCTavernGameCardBase::EndRound. It links the row's object, the search in the thing's component map included.
// Expected: the base EndRound first; the highlighted card's graphic appearance (component 0x5B of its thing) loses the highlight of this game; the list of cards (+0x128) is empty
// and keeps its memory; the selected (+0x308) and highlighted (+0x30C) card are 0; nothing else is written.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@EndRound@8=?EndRound@CTCTavernGameCardBase@@UAEXXZ")
#pragma comment(linker, "/alternatename:?EndRound@CTCTavernGame@@UAEXXZ=@BaseEndRound@8")
#pragma comment(linker, "/alternatename:?SetAsHighlighted@CTCGraphicAppearance@NGraphicAppearance@@QAEXMMABVCRGBColour@@_N1W4EAppearanceMeshEffectPriority@2@PAX@Z=@SetAsHighlighted@36")

extern "C" void __fastcall EndRound(void* game, int);

static void* g_game[0x320 / 4];
static unsigned long g_thing[0x60 / 4];
static void* g_card[2] = { g_thing, 0 };
static void* g_cards[4];
static int g_ends, g_highlights, g_bad;
static int g_appearance, g_other;
struct Entry { long Type; void* Component; };
static Entry g_entries[3] = { { 0x10, &g_other }, { 0x5b, &g_appearance }, { 0x70, &g_other } };

extern "C" void __fastcall BaseEndRound(void* game, int) { if (game != g_game || g_highlights) g_bad = 1; ++g_ends; }
extern "C" void __fastcall SetAsHighlighted(void* appearance, int, float a, float b, const unsigned long* colour, bool c, bool d, long priority, void* owner)
{
    ++g_highlights;
    if (appearance != &g_appearance || a != 0.0f || b != 0.0f || *colour != 0 || c || d || priority != 3 || owner != g_game) g_bad = 1;
}

static bool Run(int cards, bool highlighted)
{
    std::memset(g_game, 0xAB, sizeof g_game);
    g_game[0x128 / 4] = g_cards; g_game[0x12c / 4] = g_cards + cards; g_game[0x130 / 4] = g_cards + 4;
    g_game[0x308 / 4] = g_card; g_game[0x30c / 4] = highlighted ? g_card : 0;
    g_highlights = 0;
    EndRound(g_game, 0);
    if (g_bad || g_highlights != (highlighted ? 1 : 0)) return false;
    for (int i = 0; i < 0x320 / 4; ++i) {
        void* want = i == 0x128 / 4 || i == 0x12c / 4 ? (void*)g_cards : i == 0x130 / 4 ? (void*)(g_cards + 4) : i == 0x308 / 4 || i == 0x30c / 4 ? 0 : (void*)0xABABABAB;
        if (g_game[i] != want) { std::printf("word 0x%x\n", i * 4); return false; }
    }
    return true;
}

int main()
{
    g_thing[0x20 / 4 + (0x5b >> 5)] = 1UL << (0x5b & 31);                      // the thing has the component
    g_thing[0x44 / 4] = (unsigned long)g_entries; g_thing[0x48 / 4] = (unsigned long)(g_entries + 3);
    if (!Run(3, true) || g_ends != 1) { std::printf("008f1720_TEST FAIL highlighted card\n"); return 1; }
    if (!Run(2, false) || g_ends != 2) { std::printf("008f1720_TEST FAIL no highlighted card\n"); return 1; }
    if (!Run(0, true) || g_ends != 3) { std::printf("008f1720_TEST FAIL no cards\n"); return 1; }
    std::printf("008f1720_TEST PASS\n");
    return 0;
}
